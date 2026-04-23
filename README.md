<!-- Please do not change this logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Touchscreen Irrigation Control With PIC32CM GC00

This demo showcases the PIC32CM GC00 microcontroller (MCU) family, based on the Arm&reg; Cortex&reg;-M23 processor, managing an IoT irrigation control system. The demo incorporates a full-color Graphical User Interface (GUI), Wi-Fi&reg; connectivity, MQTT networking and capacitive touch functionality. This is enabled by the high CPU speed, abundent memory and use of peripherals such as Direct Memory Access (DMA).

![Demo Setup](./images/hardware.png)  

## Related Documentation

* [RNWF02 Out of the Box (OOB) Code](https://github.com/MicrochipTech/RNWFxx_Python_OOB)
* [PIC32CM GC00 XPro User Guide](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU32/ProductDocuments/UserGuides/PIC32CM-SG00-GC00-Curiosity-Pro-User-Guide-DS70005578.pdf)

## Software Used

- [MPLAB® X IDE v6.30.0 or newer](https://www.microchip.com/en-us/development-tools-tools-and-software/mplab-x-ide)
- [MPLAB® XC32 v5.1.0 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc32)
- An MQTT Broker (such as [Eclipse Mosquitto&trade;](https://www.home-assistant.io/green/))

## Hardware Used

- [PIC32CM GC00 XPro (EV17V75A)](https://www.microchip.com/en-us/development-tool/ev17v75a?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-GC00&utm_content=pic32cm-gc-irrigation-demo-mplab-github&utm_bu=MCU08), modified
     - See the _Hardware Modifications_ section for more information  
- [RNWF02 Add-On Board (EV72E72A)](https://www.microchip.com/en-us/development-tool/ev72e72a?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-GC00&utm_content=pic32cm-gc-irrigation-demo-mplab-github&utm_bu=MCU08)
     - Only required if Wi-Fi and MQTT are in use. Can be left disconnected, otherwise. 
- [MAXTouch&reg; Curiosity Pro Board (AC320007)](https://www.microchip.com/en-us/development-tool/ev72e72a?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-GC00&utm_content=pic32cm-gc-irrigation-demo-mplab-github&utm_bu=MCU08), with resistor fix for the Serial Peripheral Interface (SPI)
     - [Instructions for removing resistor R9](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/mgs/dev-kits/same5xd5x-ug/hw-guide-ac320007/)
     - MaxTouch is not used in this project, and thus the task polling function is disabled  
- Capacitive Touch Keypad (custom, see the PCB folder)
- Server or local device acting as an MQTT Broker (such as [Home Assistant Green](https://www.home-assistant.io/green/))

### Hardware Modifications

Due to many of the pins being shared between the XPlained Pro headers, it is necessary to cut pin 7 on the header and solder a jumper wire to connect to nearby header J401, pin D3, for the backlight to function and be adjustable. Alternatively, tie pin 7 to V<sub>DD</sub> for permanent full brightness. The display is not usable without the backlight.  

## Operation

> **Note:** Some of the auto-generated code has been modified to improve perfromance or to add functionality. If regenerating Harmony code, check all of the requested changes and verify the changes do not conflict with the modifications. 

### Graphics

Microchip Graphics Suite (MGS) is used to create the interface and manage assets used in the GUI. The Legato graphics library is invoked behind the scenes to perform the actual rendering operations. The file `legato.zip` contains the project configuration assets. 

> **Note:** To maximize performance, the Legato library was slightly modified to use ping-pong working buffers with DMA acceleration. The RGB565 color data is converted to 18-bit for the display to function in SPI mode.

### Wi-Fi&reg; and MQTT

The RNWF02 Add-On Board offloads most of the networking and MQTT from the main MCU. Communication with this board is through the Universal Asynchronous Receiver and Transmitter (UART) with a set of AT Commands. 
> **Note:** Wifi and MQTT are not required for this demo to function.

#### Configuration

> **Warning:** The Wi-Fi SSID, Wi-Fi password, MQTT username, and MQTT password are stored in plaintext in `credientials.h`. The current MQTT authentication is plaintext (non-encrypted) authentication — for production use, please switch to TLS protected. See the RNWF02 user manual for more information.  

This demo authenticates to the MQTT broker after establishing a Wi-Fi connection on port 1883. 

| Parameter | File | Description
| --------- | ---- | -----------
| NETWORK_SSID | `credentials.h` | Wi-Fi network SSID
| NETWORK_PASSWORD | `credentials.h` | Wi-Fi network password
| WIFI_SECURITY_LVL | `credentials.h` | Security level of the Wi-Fi Network (see file for formatting info)
| MQTT_IPADDR | `credentials.h` | IP address of the MQTT broker
| MQTT_CLIENT_ID | `credentials.h` | MQTT identifier of this device
| MQTT_USERNAME | `credentials.h` | Username to login to the MQTT broker
| MQTT_PASSWORD | `credentials.h` | Password to login to the MQTT broker
| RNWF02_WORKING_BUFFER_SIZE | `RNWF02.h` | Receive buffer size
| RNWF02_TRANSMIT_QUEUE | `RNWF02.h` | Transmit buffer size
| WIFI_CONNECT_TIMEOUT | `RNWF02.h` | Fail-safe time-out for silent network connection failures, such as DHCP not assigned. Other failures are sent from the RNWF02. 
| RNWF02_WIFI_RETRY_TIME | `RNWF02.h` | Time (in seconds) to retry a Wi-Fi connection after a failure
| RNWF02_MQTT_RETRY_TIME | `RNWF02.h` | Time (in seconds) to retry an MQTT connection after a failure
| RNWF02_DEBUG_PRINTF | `RNWF02.h` | Prints commands sent and received from RNWF02. **Warning:** Will print credentials to UART, debug use only!

#### MQTT Topics

These are the topics used by the MCU to listen for new data or to update the states of the irrigation valves or zones. 

All MQTT Topics start with: `home/lawn/irrigation/`  
All MQTT Subscription end in _remote, e.g.: `home/lawn/irrigation/valve1_remote`

* valve1
* valve2
* valve3
* state1
* state2
* state3
* keypad
* position (publish only)

### Capacitive Touch

Microchip's touch libraries are used to implement capacitive touch sensing in the MCU using the Peripheral Touch Controller (PTC) within it. For the keypad, mutual sensing is implemented to save on I/O. 

Due to the time delay associated with rendering, the touch libraries are invoked from an interrupt and detected events are queued for later processing when rendering is complete. 

### Valve Outputs

The logic outputs are located on header J405 on ADC0 (PA08), ADC1 (PB04) and ADC2 (PB03) as zones 1, 2 and 3, respectfully. To drive a solenoid for a valve, it is necessary to build a simple solenoid drive circuit, and connect the base or gate of the transistor to the I/O output. For demo purposes, an LED and resistor can be connected instead.

## Demo Operation

### Start-up

A splash screen is shown on start-up, then the MCU resets the RNWF02 module through I/O and software. If the module is non-operative, then the setup will time out after 10 seconds. Otherwise, once the module starts up, the splash screen will switch to the main screen.

### Main Screen

This screen shows the zones and valve states. Press "1", "2" or "3" to start editing zones 1, 2 or 3 respectively. The sprinkler zone state will switch to "SET" while editing is active. Press the "&check;" to advance to the next editable field, or press the "X" to return to the previous field. When setting AM/PM, press any number key to invert AM/PM. 

#### Time and Day Set

To set the time and day, hold SW0 down and press "X". This mode uses the same navigation as the sprinkler zones above. 

#### Manual Override

To manually force a zone ON or OFF, press SW0 and the specific zone number ("1", "2" or "3"). This will directly control the specified valve, ignorning the zone state.

#### Screensaver  
If a period of 180 seconds (3 minutes) of inactivity is detected, then a screensaver activates to prevent burn-in. Pressing any button will clear the screensaver.  

## Conclusion
This demo highlights the capabilities that can be achieved on a high‑performance, entry‑level device, such as the PIC32CM GC00 family of MCUs.  
