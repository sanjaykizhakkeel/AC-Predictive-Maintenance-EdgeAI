/******************************************************************************
* File Name: network_credentials.h
*
* Description: This file is the public interface for Wi-Fi/Soft-AP credentials
*              and TCP server address settings.
*
*******************************************************************************/

#ifndef NETWORK_CREDENTIALS_H_
#define NETWORK_CREDENTIALS_H_

#include "cy_wcm.h"

/*******************************************************************************
* Macros
********************************************************************************/
#define INITIALISER_IPV4_ADDRESS(addr_var, addr_val)   addr_var = { CY_WCM_IP_VER_V4, \
                                                       { .v4 = (uint32_t)(addr_val) } }

#define MAKE_IPV4_ADDRESS(a, b, c, d)                  ((((uint32_t) d) << 24) | \
                                                       (((uint32_t) c) << 16) | \
                                                       (((uint32_t) b) << 8) | \
                                                       ((uint32_t) a))

/* To use the Wi-Fi device in AP interface mode, set this macro as '1' */
#define USE_AP_INTERFACE                               (0)

/* ============================================================
 * TCP SERVER IP - STM32 ESP-01 static IP
 * Must match AT+CIPSTA setting in STM32 main.c
 * ============================================================ */
#define TCP_SERVER_IP_ADDRESS                          MAKE_IPV4_ADDRESS(192, 168, 65, 200)

#if(USE_AP_INTERFACE)
    #define WIFI_INTERFACE_TYPE                        CY_WCM_INTERFACE_TYPE_AP
    #define SOFTAP_SSID                                "MY_SOFT_AP"
    #define SOFTAP_PASSWORD                            "psoc1234"
    #define SOFTAP_SECURITY_TYPE                       CY_WCM_SECURITY_WPA2_AES_PSK
    #define SOFTAP_IP_ADDRESS_COUNT                    (2u)
    #define SOFTAP_IP_ADDRESS                          MAKE_IPV4_ADDRESS(192, 168, 10, 1)
    #define SOFTAP_NETMASK                             MAKE_IPV4_ADDRESS(255, 255, 255, 0)
    #define SOFTAP_GATEWAY                             MAKE_IPV4_ADDRESS(192, 168, 10, 1)
    #define SOFTAP_RADIO_CHANNEL                       (1u)
#else
    #define WIFI_INTERFACE_TYPE                        CY_WCM_INTERFACE_TYPE_STA

    /* ============================================================
     * WiFi Credentials - must match hotspot name/password
     * ============================================================ */
    #define WIFI_SSID                                  "test"
    #define WIFI_PASSWORD                              "123456789"
    #define WIFI_SECURITY_TYPE                         CY_WCM_SECURITY_WPA2_AES_PSK

    #define MAX_WIFI_CONN_RETRIES                      (10u)
    #define WIFI_CONN_RETRY_INTERVAL_MSEC              (1000u)
#endif

/* TCP port - must match STM32 server port */
#define TCP_SERVER_PORT                                (80)

/* TLS certificates kept for build compatibility (not used in plain TCP mode) */
#define keyCLIENT_CERTIFICATE_PEM \
"-----BEGIN CERTIFICATE-----\n"\
"MIICAzCCAakCFD3ZEPLPA3JQLvR7Yvx/KGXlYleHMAoGCCqGSM49BAMCMIGBMQsw\n"\
"CQYDVQQGEwJJTjEMMAoGA1UECAwDXEtBMREwDwYDVQQHDAhCYW5nbG9yZTERMA8G\n"\
"A1UECgwISW5maW5lb24xCzAJBgNVBAsMAkNZMQ0wCwYDVQQDDARteUNBMSIwIAYJ\n"\
"KoZIhvcNAQkBFhNwcmF2aW5AaW5maW5lb24uY29tMB4XDTI0MDQwODA3MjExNloX\n"\
"DTI3MDEwMzA3MjExNlowgYUxCzAJBgNVBAYTAklOMQwwCgYDVQQIDANcS0ExETAP\n"\
"BgNVBAcMCEJhbmdsb3JlMREwDwYDVQQKDAhJbmZpbmVvbjELMAkGA1UECwwCQ1kx\n"\
"ETAPBgNVBAMMCG15Q2xpZW50MSIwIAYJKoZIhvcNAQkBFhNwcmF2aW5AaW5maW5l\n"\
"b24uY29tMFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEOGe9cWOlv9i2k1xDcfhE\n"\
"X2KrdmxZdLntsA9uHJA48k09oSUwt/bUPYojm027Kn+OBnFAiRWtNg1LMm2MYXb6\n"\
"rzAKBggqhkjOPQQDAgNIADBFAiBVUyJ3KvqiFtULixi5W2SZTAeFHnKIGiT/jhLz\n"\
"AL+2bAIhAMz157JwkPlFdbKxMcXOwWZJJ276aGDSoiJdfoTVUv7E\n"\
"-----END CERTIFICATE-----\n"

#define keyCLIENT_PRIVATE_KEY_PEM \
"-----BEGIN EC PRIVATE KEY-----\n"\
"MHcCAQEEIBLzz4YaqTjcO/cA8dDCrzCJNku0XJBNqTOayRecnsz5oAoGCCqGSM49\n"\
"AwEHoUQDQgAEOGe9cWOlv9i2k1xDcfhEX2KrdmxZdLntsA9uHJA48k09oSUwt/bU\n"\
"PYojm027Kn+OBnFAiRWtNg1LMm2MYXb6rw==\n"\
"-----END EC PRIVATE KEY-----\n"

#define keySERVER_ROOTCA_PEM \
"-----BEGIN CERTIFICATE-----\n"\
"MIICWjCCAf+gAwIBAgIUei4kFRyPg1tqQgC453IS1rLS7QwwCgYIKoZIzj0EAwIw\n"\
"gYExCzAJBgNVBAYTAklOMQwwCgYDVQQIDANcS0ExETAPBgNVBAcMCEJhbmdsb3Jl\n"\
"MREwDwYDVQQKDAhJbmZpbmVvbjELMAkGA1UECwwCQ1kxDTALBgNVBAMMBG15Q0Ex\n"\
"IjAgBgkqhkiG9w0BCQEWE3ByYXZpbkBpbmZpbmVvbi5jb20wHhcNMjQwNDA4MDcy\n"\
"MDAwWhcNMjcwMTAzMDcyMDAwWjCBgTELMAkGA1UEBhMCSU4xDDAKBgNVBAgMA1xL\n"\
"QTERMA8GA1UEBwwIQmFuZ2xvcmUxETAPBgNVBAoMCEluZmluZW9uMQswCQYDVQQL\n"\
"DAJDWTENMAsGA1UEAwwEbXlDQTEiMCAGCSqGSIb3DQEJARYTcHJhdmluQGluZmlu\n"\
"ZW9uLmNvbTBZMBMGByqGSM49AgEGCCqGSM49AwEHA0IABNtlZx0E4yb+2yXy2FKQ\n"\
"T2JOgCLHH126FKFYfm/AuByMvgQBZHSIAgp80rz3ttgrOY9x4r3YdC1tKBILctlH\n"\
"16ijUzBRMB0GA1UdDgQWBBReKAfVraHJbLK8ek775mpchP18ajAfBgNVHSMEGDAW\n"\
"gBReKAfVraHJbLK8ek775mpchP18ajAPBgNVHRMBAf8EBTADAQH/MAoGCCqGSM49\n"\
"BAMCA0kAMEYCIQDAFkUC4CU3q4bpTY4UX3xCfJsPIjOjhHMv09DG2+SomwIhAIQ1\n"\
"wojOQQd/7c2v4mSi7wbmRLEJXi5mGzC7OdvXPcUC\n"\
"-----END CERTIFICATE-----\n"

#endif /* NETWORK_CREDENTIALS_H_ */