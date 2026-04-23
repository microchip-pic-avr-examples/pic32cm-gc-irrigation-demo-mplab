#ifndef CREDENTIALS_H
#define	CREDENTIALS_H

#ifdef	__cplusplus
extern "C"
{
#endif

#warning "UNENCRYPTED MQTT CONNECTION: NOT FOR PRODUCTION USE" 
    
/* Important! These are the network credientials the demo will use!
 * Do NOT share this file with other people. 
 * 
 * This demo uses UNENCRYPTED communication 
 * to the MQTT broker! Do not use in a production setting!
 * Please see the RNWF02 User Manual for TLS setup.
 */
    
#define NETWORK_SSID        "<SSID>"
#define NETWORK_PASSWORD    "<PASSWORD>"
    
/* Copied from AT Command Specification v3.1.0
 * https://ww1.microchip.com/downloads/aemDocuments/documents/WSG/ProductDocuments/SupportingCollateral/AT-Command-Specification-v3.1.0.pdf
 * 
 * 0 - Open
 * 1 - <UNUSED>
 * 2 - WPA2 Personal Mixed Mode
 * 3 - WPA2 Personal
 * 4 - WPA3 Personal Transition Mode
 * 5 - WPA3 Personal
 */
#define WIFI_SECURITY_LVL   "3"
        
#define MQTT_IPADDR         "<IP>"
#define MQTT_PORT           1883u
    
#define MQTT_CLIENT_ID      "<MQTT CLIENT ID>"
    
#define MQTT_USERNAME       "<MQTT USER>"
#define MQTT_PASSWORD       "<MQTT PASS>"

#ifdef	__cplusplus
}
#endif

#endif	/* CREDENTIALS_H */

