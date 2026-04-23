#include "RNWF02.h"
#include "pic32cm5112gc00100.h"
#include "peripheral/dmac/plib_dmac.h"
#include "peripheral/sercom/usart/plib_sercom3_usart.h"
#include "app_time.h"
#include "peripheral/port/plib_port.h"
#include "peripheral/systick/plib_systick.h"
#include "credentials.h"
#include "rxQueue.h"
#include "sprinkler_control.h"
#include "screensaver.h"
#include "analog.h"

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

// String to setup WIFI Security Level
#define WIFI_SECURITY_STR(lvl) "AT+WSTAC=2," WIFI_SECURITY_LVL

// IPV4 Address
// abc.abc.abc.abc
#define IPV4_ADDR_LEN 16u
static char ipv4_addr[IPV4_ADDR_LEN];

// IPV6 Address
// ABCD::ABCD:ABCD:ABCD:ABCD
#define IPV6_ADDR_LEN 26u
static char ipv6_addr[IPV6_ADDR_LEN];

#define ANALOG_STR_LEN  64u

// Network state
static RNWF02_STATUS networkState = RNWF02_STATUS_INVALID;

// Transmit Queue - Do not access directly
static char transmitQueue[RNWF02_TRANSMIT_QUEUE];

// Working buffer
static char workingBuffer[RNWF02_WORKING_BUFFER_SIZE];

// Receive Queue RX
static volatile uint8_t pendingMsgs = 0;

// Last attempted connection (WIFI or MQTT)
static uint32_t lastWifiConnect = 0;
static uint32_t lastMQTTConnect = 0;

static MQTT_TOPIC subscribeTopic = MQTT_TOPIC_VALVE1;
static bool shouldSubscribe = false;

// Flags to send messages
static volatile TOUCH_BUTTON lastState_button = TOUCH_BUTTON_INVALID;
static volatile bool wasButton_released = true;
static volatile SPRINKLER_SYSTEM_STATE lastState_zone1 = SPRINKLER_SYSTEM_STATE_UNKNOWN;
static volatile SPRINKLER_SYSTEM_STATE lastState_zone2 = SPRINKLER_SYSTEM_STATE_UNKNOWN;
static volatile SPRINKLER_SYSTEM_STATE lastState_zone3 = SPRINKLER_SYSTEM_STATE_UNKNOWN;
static volatile SPRINKLER_VALVE_STATE lastState_valve1 = SPRINKLER_VALVE_STATE_UNKNOWN;
static volatile SPRINKLER_VALVE_STATE lastState_valve2 = SPRINKLER_VALVE_STATE_UNKNOWN;
static volatile SPRINKLER_VALVE_STATE lastState_valve3 = SPRINKLER_VALVE_STATE_UNKNOWN;

// Function Prototypes
bool RNWF02_IsSending(void);
bool RNWF02_ReceiveWait(uint32_t timeout);
bool RNWF02_IPAssignCheck(void);
void RNWF02_SendData(const char* string);
void RNWF02_FlagNetworkDown(void);
void RNWF02_FlagMQTTDown(void);
RNWF02_CMD_RESP RNWF02_TransmitCommand(const char* string, uint32_t timeout);
RNWF02_CMD_RESP RNWF02_ConnectToNetwork(void);
RNWF02_CMD_RESP RNWF02_ConnectToMQTTBroker(void);
RNWF02_CMD_RESP RNWF02_WasCommandSuccess(void);
void RNWF02_LoadDataChunk(void);
void RNWF02_RunMQTTUpdates(void);
void RNWF02_ProcessMessages(void);
void RNWF02_ProcessReceivedMQTT(void);

// Function Implementations

// Returns true if DMAC is sending data
bool RNWF02_IsSending(void)
{
    return DMAC_ChannelIsBusy(DMAC_CHANNEL_2);
}

// Returns true if a message was received
bool RNWF02_ReceiveWait(uint32_t timeout)
{
    uint32_t start = AppTime_runtimeGet();
    while (!AppTime_hasTimeElapsed(start, timeout))
    {
        if (pendingMsgs > 0)
        {
            return true;
        }
    }
    
    return false;
}

bool RNWF02_IPAssignCheck(void)
{
    if ((ipv4_addr[0] != '\0') && (ipv6_addr[0] != '\0'))
    {
        return true;
    }
    return false;
}

// Send data to the module
void RNWF02_SendData(const char* string)
{
    // Wait for Transmit, if active
    while (RNWF02_IsSending());
    
    // Copy string into buffer
    uint16_t txQueueSize = sprintf(&transmitQueue[0], "%s\r\n", string);
    
    // Run DMAC 
    DMAC_ChannelTransfer(DMAC_CHANNEL_2, &transmitQueue[0], (uint32_t*) &SERCOM3_REGS->USART.SERCOM_DATA, txQueueSize);
}

void RNWF02_FlagNetworkDown(void)
{
    // Clear IPv4 and IPv6 addresses
    for (uint8_t i = 0; i < IPV4_ADDR_LEN; i++)
    {
        ipv4_addr[i] = '\0';
    }
    
    for (uint8_t i = 0; i < IPV6_ADDR_LEN; i++)
    {
        ipv6_addr[i] = '\0';
    }
    
    // Update last attempt time
    lastWifiConnect = AppTime_runtimeGet();
}

void RNWF02_FlagMQTTDown(void)
{    
    // Un-subscribe from MQTT Topics
//    RNWF02_TransmitCommand("AT+MQTTUNSUB=\"home/irrigation/#\"", 1);
    RNWF02_TransmitCommand("AT+MQTTUNSUB=\"home/irrigation/valve1\"", 1);
    RNWF02_TransmitCommand("AT+MQTTUNSUB=\"home/irrigation/valve2\"", 1);
    RNWF02_TransmitCommand("AT+MQTTUNSUB=\"home/irrigation/valve3\"", 1);
    RNWF02_TransmitCommand("AT+MQTTUNSUB=\"home/irrigation/state1\"", 1);
    RNWF02_TransmitCommand("AT+MQTTUNSUB=\"home/irrigation/state2\"", 1);
    RNWF02_TransmitCommand("AT+MQTTUNSUB=\"home/irrigation/state3\"", 1);
    RNWF02_TransmitCommand("AT+MQTTUNSUB=\"home/irrigation/keypad\"", 1);
    
    // Update last attempt time
    lastMQTTConnect = AppTime_runtimeGet();
    
    subscribeTopic = MQTT_TOPIC_VALVE1;
    shouldSubscribe = false;
}


// Blocking transmit for commands; only works with OK or ERROR responses
RNWF02_CMD_RESP RNWF02_TransmitCommand(const char* string, uint32_t timeout)
{
#ifdef RNWF02_DEBUG_PRINTF
    printf("CMD: %s\r\n", string);
#endif
    
    // Send CMD
    RNWF02_SendData(string);
    
    // Wait for Transmit
    while (RNWF02_IsSending());
    
    // Wait for Response
    if (!RNWF02_ReceiveWait(timeout))
    {
        // No response received
        return RNWF02_CMD_RESP_NONE;
    }
    
    // Process Response
    return (RNWF02_WasCommandSuccess());
}

RNWF02_CMD_RESP RNWF02_ConnectToNetwork(void)
{
    // Update last attempt time
    lastWifiConnect = AppTime_runtimeGet();
    
    if (networkState >= RNWF02_STATUS_MQTT_CONNECTING)
    {
        printf("Warning: Out of Sequence RNWF02_ConnectToNetwork\r\n");
        return RNWF02_CMD_RESP_ERR;
    }
    
    // Clear IPv4 and IPv6 addresses
    for (uint8_t i = 0; i < IPV4_ADDR_LEN; i++)
    {
        ipv4_addr[i] = '\0';
    }
    
    for (uint8_t i = 0; i < IPV6_ADDR_LEN; i++)
    {
        ipv6_addr[i] = '\0';
    }
    
    printf("Attempting network connection\r\n");
    
    // Set state
    networkState = RNWF02_STATUS_WIFI_CONNECTING;
    
    // Run command
    return RNWF02_TransmitCommand("AT+WSTA=1", 1);
}

RNWF02_CMD_RESP RNWF02_ConnectToMQTTBroker(void)
{
    // Update last attempt time
    lastMQTTConnect = AppTime_runtimeGet();
    
    if ((networkState != RNWF02_STATUS_WIFI_CONNECTED) && (networkState != RNWF02_STATUS_MQTT_ERR))
    {
        printf("Warning: Out of Sequence RNWF02_ConnectToMQTTBroker\r\n");
        return RNWF02_CMD_RESP_ERR;
    }
    
    // Set state
    networkState = RNWF02_STATUS_MQTT_CONNECTING;
    
    // Set all previous states to invalid to force new MQTT data to be sent
    lastState_button = TOUCH_BUTTON_INVALID;
    lastState_zone1 = SPRINKLER_SYSTEM_STATE_UNKNOWN;
    lastState_zone2 = SPRINKLER_SYSTEM_STATE_UNKNOWN;
    lastState_zone3 = SPRINKLER_SYSTEM_STATE_UNKNOWN;
    lastState_valve1 = SPRINKLER_VALVE_STATE_UNKNOWN;
    lastState_valve2 = SPRINKLER_VALVE_STATE_UNKNOWN;
    lastState_valve3 = SPRINKLER_VALVE_STATE_UNKNOWN;
    wasButton_released = true;

    // Attempt connection
    return RNWF02_TransmitCommand("AT+MQTTCONN=1", 1);
}

RNWF02_CMD_RESP RNWF02_WasCommandSuccess(void)
{
    if (pendingMsgs == 0)
    {
        return RNWF02_CMD_RESP_NONE;
    }
    
    while (pendingMsgs > 0)
    {
        // Load the next chunk of received data
        RNWF02_LoadDataChunk();
        
#ifdef RNWF02_DEBUG_PRINTF
        printf("> %s\r\n", &workingBuffer[0]);
#endif
        
        if (workingBuffer[0] == '+')
        {
            // Not a response message
        }
        else if (workingBuffer[0] == 'E')
        {
//            printf("CMD ERR\r\n");
            return RNWF02_CMD_RESP_ERR;
        }
        else if (workingBuffer[0] == 'O')
        {
//            printf("CMD OK\r\n");
            return RNWF02_CMD_RESP_OK;
        }
    }
    
//    printf("CMD ERR by OOD\r\n");
    return RNWF02_CMD_RESP_ERR;
}

void RNWF02_LoadDataChunk(void)
{
    uint16_t pos = 0;
    while (RX_QUEUE_CanRead())
    {
        workingBuffer[pos] = RX_QUEUE_PopChar();
        
        // End of string
        if (workingBuffer[pos] == '\0')
        {
            pendingMsgs--;
            return;
        }
        
        pos++;
    }
    
    workingBuffer[pos] = '\0';
    
    if (pos != 0)
    {
        pendingMsgs--;
    }
}

void RNWF02_RunMQTTUpdates(void)
{
    // Priority Order
    // System State, Valve states, released button, pressed button, potentiometer position

    if (lastState_zone1 != Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_1))
    {
        // Sprinkler states
        lastState_zone1 = Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_1);
        switch (lastState_zone1)
        {
        case SPRINKLER_SYSTEM_STATE_OFF:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state1\",\"SYSTEM_OFF\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_RUNNING:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state1\",\"SYSTEM_ON\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_TEST_ON:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state1\",\"SYSTEM_MANUAL\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT:
        case SPRINKLER_SYSTEM_STATE_SCHEDULED:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state1\",\"SYSTEM_STANDBY\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_FAULT:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state1\",\"SYSTEM_FAULT\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_EDIT:
        {
            break;
        }
        default:
        {
            
        }
        }
    }
    else if (lastState_zone2 != Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_2))
    {
        // Sprinkler states
        lastState_zone2 = Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_2);
        switch (lastState_zone2)
        {
        case SPRINKLER_SYSTEM_STATE_OFF:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state2\",\"SYSTEM_OFF\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_RUNNING:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state2\",\"SYSTEM_ON\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_TEST_ON:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state2\",\"SYSTEM_MANUAL\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT:
        case SPRINKLER_SYSTEM_STATE_SCHEDULED:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state2\",\"SYSTEM_STANDBY\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_FAULT:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state2\",\"SYSTEM_FAULT\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_EDIT:
        {
            break;
        }
        default:
        {
            
        }
        }
    }
    else if (lastState_zone3 != Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_3))
    {
        // Sprinkler states
        lastState_zone3 = Sprinkler_Control_ZoneStateGet(SPRINKLER_VALVE_3);
        switch (lastState_zone3)
        {
        case SPRINKLER_SYSTEM_STATE_OFF:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state3\",\"SYSTEM_OFF\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_RUNNING:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state3\",\"SYSTEM_ON\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_TEST_ON:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state3\",\"SYSTEM_MANUAL\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_SCHEDULED_WAIT:
        case SPRINKLER_SYSTEM_STATE_SCHEDULED:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state3\",\"SYSTEM_STANDBY\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_FAULT:
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/state3\",\"SYSTEM_FAULT\"", 1);
            break;
        }
        case SPRINKLER_SYSTEM_STATE_EDIT:
        {
            break;
        }
        default:
        {
            
        }
        }
    }
    else if (lastState_valve1 != Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_1))
    {
        lastState_valve1 = Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_1);
        if (lastState_valve1 == SPRINKLER_VALVE_STATE_OPEN)
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/valve1\",\"open\"", 1);
        }
        else if (lastState_valve1 == SPRINKLER_VALVE_STATE_CLOSED)
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/valve1\",\"closed\"", 1);
        }
    }
    else if (lastState_valve2 != Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_2))
    {
        lastState_valve2 = Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_2);
        if (lastState_valve2 == SPRINKLER_VALVE_STATE_OPEN)
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/valve2\",\"open\"", 1);
        }
        else if (lastState_valve2 == SPRINKLER_VALVE_STATE_CLOSED)
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/valve2\",\"closed\"", 1);
        }
    }
    else if (lastState_valve3 != Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_3))
    {
        lastState_valve3 = Sprinkler_Control_ValveStateGet(SPRINKLER_VALVE_3);
        if (lastState_valve3 == SPRINKLER_VALVE_STATE_OPEN)
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/valve3\",\"open\"", 1);
        }
        else if (lastState_valve3 == SPRINKLER_VALVE_STATE_CLOSED)
        {
            RNWF02_TransmitCommand("AT+MQTTPUB=0,0,1,\"home/lawn/irrigation/valve3\",\"closed\"", 1);
        }
    }
    else if (wasButton_released)
    {
        RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_NONE\"", 1);
        wasButton_released = false;
    }
    else if (lastState_button != TOUCH_BUTTON_INVALID)
    {
        switch (lastState_button)
        {
            case TOUCH_BUTTON_YES:
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_OK\"", 1);
                break;
            case TOUCH_BUTTON_NO:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_X\"", 1);
                break;
            }
            case TOUCH_BUTTON_0:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_0\"", 1);
                break;
            }
            case TOUCH_BUTTON_1:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_1\"", 1);
                break;
            }
            case TOUCH_BUTTON_2:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_2\"", 1);
                break;
            }
            case TOUCH_BUTTON_3:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_3\"", 1);
                break;
            }
            case TOUCH_BUTTON_4:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_4\"", 1);
                break;
            }
            case TOUCH_BUTTON_5:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_5\"", 1);
                break;
            }
            case TOUCH_BUTTON_6:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_6\"", 1);
                break;
            }
            case TOUCH_BUTTON_7:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_7\"", 1);
                break;
            }
            case TOUCH_BUTTON_8:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_8\"", 1);
                break;
            }
            case TOUCH_BUTTON_9:
            {
                RNWF02_TransmitCommand("AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/keypad\",\"BUTTON_9\"", 1);
                break;
            }
            default:
            {
                // How did we get here?
                return;
            }
        }    
            
        // Clear the flag
        lastState_button = TOUCH_BUTTON_INVALID;
    }
    else if (Analog_NewDataReady())
    {
        char positionCmd[ANALOG_STR_LEN];
        float position = Analog_GetPotValue() / 40.95f;
        sprintf(positionCmd, "AT+MQTTPUB=0,0,0,\"home/lawn/irrigation/position\",\"%f\"", position);
        RNWF02_TransmitCommand(positionCmd, 1);
    }
}

void RNWF02_ProcessMessages(void)
{
    // Process any messages pending
    while (pendingMsgs > 0)
    {
        RNWF02_LoadDataChunk();
        
#ifdef RNWF02_DEBUG_PRINTF
        printf("%s\r\n", &workingBuffer[0]);
#endif
        
        if (workingBuffer[0] == '+')
        {
            // Information from server
            
            if (strncmp(&workingBuffer[1], "WSTALU", 6u) == 0)
            {
                // Association Confirmation
                printf("Wifi Connected, Waiting for DHCP...\r\n");
            }
            else if (strncmp(&workingBuffer[1], "WSTAAIP", 7u) == 0)
            {
                // These are IP Addresses
                uint8_t firstIPChar = 0;
                
                bool isIPV6 = false;
                
                // Start at position 9, as everything before is formatting
                uint8_t index = 9;
                while (workingBuffer[index] != '\0')
                {
                    if ((workingBuffer[index] == '\"'))
                    {
                        if (firstIPChar == 0)
                        {
                            // Opening Quote
                            firstIPChar = index;
                        }
                        else
                        {
                            // Closing Quote
                            workingBuffer[index] = '\0';
                        }
                    }
                    else if (workingBuffer[index] == ':')
                    {
                        isIPV6 = true;
                    }
                    
                    index++;
                }
                
                if (isIPV6)
                {
                    // IPv6 Address
                    strcpy(&ipv6_addr[0], &workingBuffer[firstIPChar]);
                    printf("Received IPv6 Address\r\n");
                }
                else
                {
                    // IPv4 Address
                    strcpy(&ipv4_addr[0], &workingBuffer[firstIPChar]);
                    printf("Received IPv4 Address\r\n");
                }
                
            }
            else if (strncmp(&workingBuffer[1], "WSTALD", 6u) == 0)
            {
                // Link Down
                networkState = RNWF02_STATUS_WIFI_ERR;
                printf("Wifi Connection Down\r\n");
                RNWF02_FlagNetworkDown();
            }
            else if (strncmp(&workingBuffer[1], "WSTAERR", 7u) == 0)
            {
                // Connection error
                networkState = RNWF02_STATUS_WIFI_ERR;
                printf("Wifi Connection Error\r\n");
                RNWF02_FlagNetworkDown();
            }
            else if (strncmp(&workingBuffer[1], "MQTTCONNACK", 11u) == 0)
            {
                // Connect ACK
            }
            else if (strncmp(&workingBuffer[1], "MQTTCONN", 8u) == 0)
            {
                // MQTT Connection Response
                if (workingBuffer[10] == '1')
                {
                    // OK
                    networkState = RNWF02_STATUS_MQTT_SUBSCRIBE;
                    subscribeTopic = MQTT_TOPIC_VALVE1;
                    shouldSubscribe = true;
                    printf("MQTT Broker Connected\r\n");
                }
                else
                {
                    // Failed or Error
                    networkState = RNWF02_STATUS_MQTT_ERR;
                }
                    
            }
            else if (strncmp(&workingBuffer[1], "MQTTSUBRX", 9u) == 0)
            {
                // Subscription Info
                RNWF02_ProcessReceivedMQTT();
            }
            else if (strncmp(&workingBuffer[1], "MQTTSUB", 7u) == 0)
            {
                // Subscription completed
                shouldSubscribe = true;
                subscribeTopic++;
            }
        }
    }
}

void RNWF02_ProcessReceivedMQTT(void)
{
    // Process received MQTT messages from the server
    // First, let's find the start of the topic in the working buffer
    
    uint8_t index = 1;
    while ((workingBuffer[index] != '\0') && (workingBuffer[index] != '"'))
    {
        index++;
    }
    
    if (workingBuffer[index] == '\0')
    {
        printf("Unable to decode MQTT response\r\n");
        return;
    }
    
    // Increment by 1 to start on the string
    index++;
    
    MQTT_TOPIC topic = MQTT_TOPIC_DONE;
    
    if (strncmp(&workingBuffer[index], "home/lawn/irrigation/valve1", 27u) == 0)
    {
        // Valve 1
        topic = MQTT_TOPIC_VALVE1;
    }
    else if (strncmp(&workingBuffer[index], "home/lawn/irrigation/valve2", 27u) == 0)
    {
        // Valve 2
        topic = MQTT_TOPIC_VALVE2;
    }
    else if (strncmp(&workingBuffer[index], "home/lawn/irrigation/valve3", 27u) == 0)
    {
        // Valve 3
        topic = MQTT_TOPIC_VALVE3;
    }
    else if (strncmp(&workingBuffer[index], "home/lawn/irrigation/keypad", 27u) == 0)
    {
        // Keypad
        topic = MQTT_TOPIC_KEYPAD;
    }
    else if (strncmp(&workingBuffer[index], "home/lawn/irrigation/state1", 27u) == 0)
    {
        // Status
        topic = MQTT_TOPIC_STATE1;
    }
    else if (strncmp(&workingBuffer[index], "home/lawn/irrigation/state2", 27u) == 0)
    {
        // Status
        topic = MQTT_TOPIC_STATE2;
    }
    else if (strncmp(&workingBuffer[index], "home/lawn/irrigation/state3", 27u) == 0)
    {
        // Status
        topic = MQTT_TOPIC_STATE3;
    }
    else
    {
        printf("Unable to detemine MQTT Topic\r\n");
        return;
    }
    
    // Now, advance to the start of the payload...
    
    while ((workingBuffer[index] != '\0') && (workingBuffer[index] != '"'))
    {
        index++;
    }
    
    if (workingBuffer[index] == '\0')
    {
        printf("Unable to decode MQTT payload\r\n");
        return;
    }
    
    // Advance to the actual string
    index += 3;
    
    // Clear screensaver timer
    Screensaver_resetTimer();
    
    switch (topic)
    {
    case MQTT_TOPIC_VALVE1:
    case MQTT_TOPIC_VALVE2:
    case MQTT_TOPIC_VALVE3:
    {
        SPRINKLER_VALVE_ID valveID = (SPRINKLER_VALVE_ID) topic - MQTT_TOPIC_VALVE1;
        
        if (strncmp(&workingBuffer[index], "CLOSE", 5u) == 0)
        {
            // Close valve
            Sprinkler_Control_ValveStateSetIO(valveID, SPRINKLER_VALVE_STATE_CLOSED);
        }
        else if (strncmp(&workingBuffer[index], "OPEN", 4u) == 0)
        {
            // Open Valve
            Sprinkler_Control_ValveStateSetIO(valveID, SPRINKLER_VALVE_STATE_OPEN);
        }
        break;
    }
    case MQTT_TOPIC_KEYPAD:
    {
        if (strncmp(&workingBuffer[index], "BUTTON_RECAL", 12u) == 0)
        {
            // RECAL
        }
        else if (strncmp(&workingBuffer[index], "BUTTON_", 7u) == 0)
        {
            // Probably a button
            index += 7u;
            
            TOUCH_BUTTON button = TOUCH_BUTTON_INVALID;
            
            switch (workingBuffer[index])
            {
            case '9':
            case '8':
            case '7':
            case '6':
            case '5':
            case '4':
            case '3':
            case '2':
            case '1':
            {
                // These #s are in order
                button = (TOUCH_BUTTON) workingBuffer[index] - '1';
                break;
            }
            case '0':
            {
                // Zero is not in order
                button = TOUCH_BUTTON_0;
                break;
            }
            case 'O':
            {
                // OK
                button = TOUCH_BUTTON_YES;
                break;
            }
            case 'X':
            {
                // X
                button = TOUCH_BUTTON_NO;
                break;
            }
            }
            
            // Register a new event
            Touch_Manager_QueueEvent(button, TOUCH_EVENT_ACTIVE);
        }
        break;
    }
    case MQTT_TOPIC_STATE1:
    case MQTT_TOPIC_STATE2:
    case MQTT_TOPIC_STATE3:
    {
        int valveID = topic - MQTT_TOPIC_STATE1;
        
        if (Sprinkler_Control_ZoneStateGet(valveID) == SPRINKLER_SYSTEM_STATE_EDIT)
        {
            // Edit in progress 
            return;
        }
        
        SPRINKLER_SYSTEM_STATE nState = Sprinkler_Control_ZoneStateGet(valveID);
        
        if (strncmp(&workingBuffer[index], "SYSTEM_STANDBY", 14u) == 0)
        {
            nState = SPRINKLER_SYSTEM_STATE_SCHEDULED;
            Sprinkler_Control_SetScheduling(valveID, true);
        }
        else if (strncmp(&workingBuffer[index], "SYSTEM_OFF", 10u) == 0)
        {
            nState = SPRINKLER_SYSTEM_STATE_OFF;
            Sprinkler_Control_SetScheduling(valveID, false);
        }
        else if (strncmp(&workingBuffer[index], "SYSTEM_ON", 9u) == 0)
        {
            nState = SPRINKLER_SYSTEM_STATE_RUNNING;
        }
        else if (strncmp(&workingBuffer[index], "SYSTEM_FAULT", 12u) == 0)
        {
            nState = SPRINKLER_SYSTEM_STATE_FAULT;
            Sprinkler_Control_SetScheduling(valveID, false);
        }
        else if (strncmp(&workingBuffer[index], "SYSTEM_MANUAL", 13u) == 0)
        {
            nState = SPRINKLER_SYSTEM_STATE_TEST_ON;
            Sprinkler_Control_SetScheduling(valveID, false);
        }
        else
        {
            printf("Unable to match state\r\n");
            return;
        }
        
        Sprinkler_Control_ZoneStateSet(valveID, nState);
        
        break;
    }
    }
}

// Init the RNWF02 Networking Interface
void RNWF02_Init(void)
{
    bool initOk = false;
    
    // Flag IP Addresses as Invalid
    ipv4_addr[0] = '\0';
    ipv6_addr[0] = '\0';
    
    // Enable Receive Interrupt
    SERCOM3_REGS->USART.SERCOM_INTENSET = (uint8_t)(SERCOM_USART_INTENSET_RXC_Msk);
    
    // Clear nMCLR
    WIFI_nRST_Set();
    
    printf("Releasing RNWF02 module from HW Reset...\r\n");
    
    SYSTICK_DelayMs(1000);
    
    // Clear any reset messages
    RNWF02_FlushRecieveBuffer();
    
    // Initialize State
    networkState = RNWF02_STATUS_INIT;
    
    printf("Sending SW reset command...\r\n");
    
    // First reset the device
    initOk = ((RNWF02_TransmitCommand("AT+RST", 10) == RNWF02_CMD_RESP_NONE) ? false : true);
    
    // Device failed to respond
    if (!initOk)
    {
        networkState = RNWF02_STATUS_INIT_FAILED;
        printf("No response from RNWF02\r\n");
        return;
    }
    
    // Clear any boot messages
    RNWF02_FlushRecieveBuffer();
    
    // Disable flow control
    RNWF02_TransmitCommand("AT&K0", 1);
    
    // Set Verbosity to Level 2 (OK / ERROR)
    RNWF02_TransmitCommand("ATV2", 1);
    
    // Disable character echo
    RNWF02_TransmitCommand("ATE0", 1);
    
    // Start Wifi Setup
    
    // Set SSID
    sprintf(&workingBuffer[0], "AT+WSTAC=1,\"%s\"", NETWORK_SSID);
    RNWF02_TransmitCommand(&workingBuffer[0], 1);
    
    // Set Security Mode
    RNWF02_TransmitCommand(WIFI_SECURITY_STR(WIFI_SECURITY_LVL), 1);
    
    // Set Password
    sprintf(&workingBuffer[0], "AT+WSTAC=3,\"%s\"", NETWORK_PASSWORD);
    RNWF02_TransmitCommand(&workingBuffer[0], 1);
    
    // Erase credentials from SRAM
    for (uint16_t i = 0; i < RNWF02_WORKING_BUFFER_SIZE; i++)
    {
        workingBuffer[i] = '\0';
    }
    
    // Select Channel 0 [auto]
    RNWF02_TransmitCommand("AT+WSTAC=4,0", 1);
    
    // Disable NTP Functions
    RNWF02_TransmitCommand("AT+SNTPC=2,0", 1);
    RNWF02_TransmitCommand("AT+SNTPC=1,0", 1);
    
    // Load Credentials for MQTT Broker
    // MQTT Connection will be a later step
    
    // Select MQTT Version 5
    RNWF02_TransmitCommand("AT+MQTTC=8,5", 1);
    
    // Set IP Address of Broker
    sprintf(&workingBuffer[0], "AT+MQTTC=1,\"%s\"", MQTT_IPADDR);
    RNWF02_TransmitCommand(&workingBuffer[0], 1);
    
    // Set MQTT Port
    sprintf(&workingBuffer[0], "AT+MQTTC=2,%u", MQTT_PORT);
    RNWF02_TransmitCommand(&workingBuffer[0], 1);
    
    // Set Keep Alive Time of 45s
    RNWF02_TransmitCommand("AT+MQTTC=6,45", 1);
    
    // Set MQTT ID
    sprintf(&workingBuffer[0], "AT+MQTTC=3,\"%s\"", MQTT_CLIENT_ID);
    RNWF02_TransmitCommand(&workingBuffer[0], 1);
    
    // Set MQTT Username
    sprintf(&workingBuffer[0], "AT+MQTTC=4,\"%s\"", MQTT_USERNAME);
    RNWF02_TransmitCommand(&workingBuffer[0], 1);
    
    // Set MQTT Password
    sprintf(&workingBuffer[0], "AT+MQTTC=5,\"%s\"", MQTT_PASSWORD);
    RNWF02_TransmitCommand(&workingBuffer[0], 1);
    
    // Erase credentials from SRAM
    for (uint16_t i = 0; i < RNWF02_WORKING_BUFFER_SIZE; i++)
    {
        workingBuffer[i] = '\0';
    }
    
    // Start network connection process
    if (RNWF02_ConnectToNetwork() == RNWF02_CMD_RESP_OK)
    {
        networkState = RNWF02_STATUS_WIFI_CONNECTING;
    }
    else
    {
        networkState = RNWF02_STATUS_WIFI_ERR;
    }
}

// Clears the receive buffer
void RNWF02_FlushRecieveBuffer(void)
{
    pendingMsgs = 0;
    RX_QUEUE_Flush();
}

// Run any pending networking tasks
void RNWF02_Tasks(void)
{
    // Process any messages received
    RNWF02_ProcessMessages();
    
    switch (networkState)
    {
    case RNWF02_STATUS_WIFI_CONNECTING:
    {
        if (RNWF02_IPAssignCheck())
        {
            // If IP Addresses are assigned, transition to the connected state
            networkState = RNWF02_STATUS_WIFI_CONNECTED;
            printf("DHCP Complete\r\n");
        }

        if (AppTime_hasTimeElapsed(lastWifiConnect, WIFI_CONNECT_TIMEOUT))
        {
            networkState = RNWF02_STATUS_WIFI_ERR;
            printf("Unknown Error: Wifi Connection Timeout (DHCP Failed?)\r\n");

            // Stop the Wifi Station
            RNWF02_TransmitCommand("AT+WSTA=0", 1);

            // Mark the network as down
            RNWF02_FlagNetworkDown();
        }

        break;
    }
    case RNWF02_STATUS_WIFI_CONNECTED:
    {
        // Attempt MQTT Connection
        if (RNWF02_TransmitCommand("AT+MQTTCONN=1", 1) == RNWF02_CMD_RESP_OK)
        {
            networkState = RNWF02_STATUS_MQTT_CONNECTING;
        }
        else
        {
            networkState = RNWF02_STATUS_MQTT_ERR;
        }

        break;
    }
    case RNWF02_STATUS_WIFI_ERR:
    {
        if (AppTime_hasTimeElapsed(lastWifiConnect, RNWF02_WIFI_RETRY_TIME))
        {
            RNWF02_ConnectToNetwork();
        }
        break;
    }
    case RNWF02_STATUS_MQTT_CONNECTING:
    {
        // Do nothing, wait for response... 
        break;
    }
    case RNWF02_STATUS_MQTT_ERR:
    {
        if (AppTime_hasTimeElapsed(lastMQTTConnect, RNWF02_MQTT_RETRY_TIME))
        {
            RNWF02_ConnectToMQTTBroker();
        }
        break;
    }
    case RNWF02_STATUS_MQTT_SUBSCRIBE:
    {
        // Subscribe to topics
        if (shouldSubscribe)
        {
            shouldSubscribe = false;
            switch (subscribeTopic)
            {
            case MQTT_TOPIC_VALVE1:
            {
                RNWF02_TransmitCommand("AT+MQTTSUB=\"home/lawn/irrigation/valve1_remote\",0", 1);
                break;
            }
            case MQTT_TOPIC_VALVE2:
            {
                RNWF02_TransmitCommand("AT+MQTTSUB=\"home/lawn/irrigation/valve2_remote\",0", 1);
                break;
            }
            case MQTT_TOPIC_VALVE3:
            {
                RNWF02_TransmitCommand("AT+MQTTSUB=\"home/lawn/irrigation/valve3_remote\",0", 1);
                break;
            }
            case MQTT_TOPIC_STATE1:
            {
                RNWF02_TransmitCommand("AT+MQTTSUB=\"home/lawn/irrigation/state1_remote\",0", 1);
                break;
            }
            case MQTT_TOPIC_STATE2:
            {
                RNWF02_TransmitCommand("AT+MQTTSUB=\"home/lawn/irrigation/state2_remote\",0", 1);
                break;
            }
            case MQTT_TOPIC_STATE3:
            {
                RNWF02_TransmitCommand("AT+MQTTSUB=\"home/lawn/irrigation/state3_remote\",0", 1);
                break;
            }
            case MQTT_TOPIC_KEYPAD:
            {
                RNWF02_TransmitCommand("AT+MQTTSUB=\"home/lawn/irrigation/keypad_remote\",0", 1);
                break;
            }
            case MQTT_TOPIC_DONE:
            default:
            {
                networkState = RNWF02_STATUS_MQTT_READY;
                break;
            }
                
            
            }
        }        
        
        break;
    }
    case RNWF02_STATUS_MQTT_READY:
    {
        // Can we send data?
        if (!RNWF02_IsSending())
        {
            RNWF02_RunMQTTUpdates();
        }
        break;
    }
    case RNWF02_STATUS_INIT_FAILED:
    {
        // Failed early init, don't do anything
        break;
    }
    default:
    {
        // For now, do nothing
    }
    }
}

// Request to send a button press event
void RNWF02_QueueButtonPress(TOUCH_BUTTON button)
{
    lastState_button = button;
}

// Request to send a button release event
void RNWF02_QueueButtonRelease(void)
{
    wasButton_released = true;
}

// Return the current state of the RNWF02 Module
RNWF02_STATUS RNWF02_StatusGet(void)
{
    return networkState;
}

void __attribute__((used)) SERCOM3_CharacterReceived( void )
{
    char temp;
    temp = (uint8_t)SERCOM3_REGS->USART.SERCOM_DATA;
    
    if (temp == '\n')
    {
        RX_QUEUE_LoadChar('\0');
        pendingMsgs++;
        return;
    }
    
    if ((temp != '>') && (temp != '\r'))
    {
        RX_QUEUE_LoadChar(temp);
    }
}
