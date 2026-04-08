/******************************************************************************
* File Name:   secure_tcp_client.c  [NODE1]
*
* Description: TCP client NODE1 - MPU6050 (Accel+Gyro) + DS18B20 (Temp only)
*
* Board: CY8CPROTO-062S3-4343W
*
* Wiring:
*   DS18B20 DATA  -> P5[6]  (1-Wire, + 4.7k resistor between DATA and 3.3V)
*   DS18B20 VCC   -> 3.3V
*   DS18B20 GND   -> GND
*
*   MPU6050 SDA   -> P6[5]  (I2C SDA)
*   MPU6050 SCL   -> P6[4]  (I2C SCL)
*   MPU6050 VCC   -> 3.3V
*   MPU6050 AD0   -> GND    (I2C addr = 0x68)
*
* NODE1 IP  : 192.168.65.150
* STM32 IP  : 192.168.65.200  Port: 8080
*
* DS18B20 driver: PDL Cy_GPIO functions (confirmed working)
*   pinLow()    = Cy_GPIO_SetDrivemode(STRONG) + Cy_GPIO_Clr()
*   pinRelease()= Cy_GPIO_SetDrivemode(HIGHZ)
*   pinRead()   = Cy_GPIO_Read()
*
* Message format:
*   NODE1:Ax=-98 Ay=12 Az=981 Gx=3 Gy=-2 Gz=1 Temp=2506 #1
*   MPU6050 = float*100 integers   DS18B20 = float*100 integer
*******************************************************************************/
#include "cyhal.h"
#include "cybsp.h"
#include "cy_gpio.h"

#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>

#include <string.h>
#include <stdio.h>
#include <math.h>

#include "cy_secure_sockets.h"
#include "cy_wcm.h"
#include "cy_wcm_error.h"
#include "secure_tcp_client.h"
#include "ip_addr.h"
#include "network_credentials.h"
#include <inttypes.h>
#include "cy_retarget_io.h"
/******************************************************************************
* Macros
******************************************************************************/
#define NODE_ID                     "NODE1"
#define MESSAGE_SEND_INTERVAL_MS    5000

/* ── DS18B20 pin P5[6] ── */
#define DS18B20_PIN                 P5_6
#define OW_PORT_PDL                 GPIO_PRT5
#define OW_PIN_NUM                  6u

/* 1-Wire timing (microseconds) */
#define OW_RESET_PULSE_US           480
#define OW_RESET_WAIT_US            70
#define OW_PRESENCE_WINDOW_US       410
#define OW_WRITE1_LOW_US            6
#define OW_WRITE1_HIGH_US           64
#define OW_WRITE0_LOW_US            60
#define OW_WRITE0_HIGH_US           10
#define OW_READ_INIT_US             6
#define OW_READ_SAMPLE_US           9
#define OW_READ_RECOVERY_US         55
#define DS18B20_CONVERSION_MS       750

/* DS18B20 commands */
#define CMD_SKIP_ROM                0xCC
#define CMD_CONVERT_T               0x44
#define CMD_READ_SCRATCHPAD         0xBE

/* ── MPU6050 ── */
#define MPU6050_SDA_PIN             P6_5
#define MPU6050_SCL_PIN             P6_4
#define MPU6050_I2C_FREQ            400000
#define MPU6050_ADDR                0x68
#define MPU6050_REG_PWR_MGMT_1      0x6B
#define MPU6050_REG_SMPLRT_DIV      0x19
#define MPU6050_REG_CONFIG          0x1A
#define MPU6050_REG_GYRO_CONFIG     0x1B
#define MPU6050_REG_ACCEL_CONFIG    0x1C
#define MPU6050_REG_ACCEL_XOUT_H    0x3B
#define MPU6050_REG_WHO_AM_I        0x75
#define ACCEL_SCALE                 16384.0f
#define GYRO_SCALE                  131.0f

/******************************************************************************
* Function Prototypes
******************************************************************************/
cy_rslt_t connect_to_tcp_server(cy_socket_sockaddr_t address);
cy_rslt_t create_tcp_client_socket(void);
cy_rslt_t tcp_disconnection_handler(cy_socket_t socket_handle, void *arg);
void      read_uart_input(uint8_t* input_buffer_ptr);

void      OW_Init(void);
static bool    OW_Reset(void);
static void    OW_WriteByte(uint8_t byte);
static uint8_t OW_ReadByte(void);
bool           DS18B20_Read(float* temperature);

cy_rslt_t MPU6050_Init(void);
bool      MPU6050_Read(float* ax, float* ay, float* az,
                       float* gx, float* gy, float* gz);

#if(!USE_AP_INTERFACE)
static cy_rslt_t connect_to_wifi_ap(void);
#endif

/******************************************************************************
* Global Variables
******************************************************************************/
cy_socket_t         client_handle;
SemaphoreHandle_t   connect_to_server;
static uint32_t     message_counter = 0;
cy_wcm_ip_address_t softap_ip_address;

cyhal_i2c_t         mpu_i2c;
static bool         mpu6050_ready   = false;
static bool         i2c_initialised = false;

/******************************************************************************
* DS18B20 1-Wire Driver — PDL based (confirmed working on CY8CPROTO-062S3)
******************************************************************************/
static inline void pinLow(void)
{
    Cy_GPIO_SetDrivemode(OW_PORT_PDL, OW_PIN_NUM, CY_GPIO_DM_STRONG_IN_OFF);
    Cy_GPIO_Clr(OW_PORT_PDL, OW_PIN_NUM);
}

static inline void pinRelease(void)
{
    Cy_GPIO_SetDrivemode(OW_PORT_PDL, OW_PIN_NUM, CY_GPIO_DM_HIGHZ);
}

static inline uint8_t pinRead(void)
{
    return (uint8_t)Cy_GPIO_Read(OW_PORT_PDL, OW_PIN_NUM);
}

void OW_Init(void)
{
    cyhal_gpio_init(DS18B20_PIN, CYHAL_GPIO_DIR_INPUT,
                    CYHAL_GPIO_DRIVE_NONE, 0);
    cyhal_system_delay_ms(50);
    Cy_GPIO_SetDrivemode(OW_PORT_PDL, OW_PIN_NUM, CY_GPIO_DM_HIGHZ);
    cyhal_system_delay_ms(50);
    printf("[INIT] DS18B20 on P5[6] ready (PDL driver)\n");
}

static bool OW_Reset(void)
{
    pinLow();     cyhal_system_delay_us(OW_RESET_PULSE_US);
    pinRelease(); cyhal_system_delay_us(OW_RESET_WAIT_US);
    uint8_t p = (pinRead() == 0) ? 1u : 0u;
    cyhal_system_delay_us(OW_PRESENCE_WINDOW_US);
    return (p == 1u);
}

static void OW_WriteByte(uint8_t byte)
{
    for(int i = 0; i < 8; i++)
    {
        if(byte & 0x01u){
            pinLow(); cyhal_system_delay_us(OW_WRITE1_LOW_US);
            pinRelease(); cyhal_system_delay_us(OW_WRITE1_HIGH_US);
        } else {
            pinLow(); cyhal_system_delay_us(OW_WRITE0_LOW_US);
            pinRelease(); cyhal_system_delay_us(OW_WRITE0_HIGH_US);
        }
        byte >>= 1;
    }
}

static uint8_t OW_ReadByte(void)
{
    uint8_t byte = 0;
    for(int i = 0; i < 8; i++)
    {
        pinLow();     cyhal_system_delay_us(OW_READ_INIT_US);
        pinRelease(); cyhal_system_delay_us(OW_READ_SAMPLE_US);
        if(pinRead()) byte |= (uint8_t)(1u << i);
        cyhal_system_delay_us(OW_READ_RECOVERY_US);
    }
    return byte;
}

bool DS18B20_Read(float* temperature)
{
    /* Trigger conversion */
    taskENTER_CRITICAL();
    if(!OW_Reset())
    {
        taskEXIT_CRITICAL();
        printf("   DS18B20: No presence pulse!\n");
        return false;
    }
    OW_WriteByte(CMD_SKIP_ROM);
    OW_WriteByte(CMD_CONVERT_T);
    taskEXIT_CRITICAL();

    /* Wait outside critical section */
    vTaskDelay(pdMS_TO_TICKS(DS18B20_CONVERSION_MS));

    /* Read scratchpad */
    taskENTER_CRITICAL();
    if(!OW_Reset())
    {
        taskEXIT_CRITICAL();
        printf("   DS18B20: No presence on second reset!\n");
        return false;
    }
    OW_WriteByte(CMD_SKIP_ROM);
    OW_WriteByte(CMD_READ_SCRATCHPAD);

    uint8_t sp[9];
    for(int i = 0; i < 9; i++) sp[i] = OW_ReadByte();
    taskEXIT_CRITICAL();

    /* CRC-8 */
    uint8_t crc = 0;
    for(int i = 0; i < 8; i++){
        uint8_t b = sp[i];
        for(int bit = 0; bit < 8; bit++){
            uint8_t mix = (crc ^ b) & 0x01u;
            crc >>= 1; if(mix) crc ^= 0x8Cu; b >>= 1;
        }
    }
    if(crc != sp[8])
    {
        printf("   DS18B20: CRC fail calc=0x%02X read=0x%02X\n", crc, sp[8]);
        return false;
    }

    int16_t raw = (int16_t)((sp[1] << 8) | sp[0]);
    *temperature = (float)raw / 16.0f;
    return true;
}

/******************************************************************************
* MPU6050 Driver
******************************************************************************/
cy_rslt_t MPU6050_Init(void)
{
    cy_rslt_t result;
    uint8_t   tx[2], rx[1];

    cyhal_i2c_cfg_t cfg = {
        .is_slave = false, .address = 0,
        .frequencyhal_hz = MPU6050_I2C_FREQ
    };

    result = cyhal_i2c_init(&mpu_i2c, MPU6050_SDA_PIN, MPU6050_SCL_PIN, NULL);
    if(result != CY_RSLT_SUCCESS)
    {
        printf("[MPU6050] I2C init failed! 0x%08"PRIx32"\n", (uint32_t)result);
        i2c_initialised = false;
        return result;
    }
    i2c_initialised = true;
    cyhal_i2c_configure(&mpu_i2c, &cfg);
    cyhal_system_delay_ms(200);

    tx[0] = MPU6050_REG_WHO_AM_I;
    cyhal_i2c_master_write(&mpu_i2c, MPU6050_ADDR, tx, 1, 100, true);
    cyhal_i2c_master_read (&mpu_i2c, MPU6050_ADDR, rx, 1, 100, true);
    if(rx[0] != 0x68)
    {
        printf("[MPU6050] WHO_AM_I wrong: 0x%02X\n", rx[0]);
        return CY_RSLT_TYPE_ERROR;
    }

    tx[0] = MPU6050_REG_PWR_MGMT_1; tx[1] = 0x00;
    cyhal_system_delay_ms(200);
    cyhal_i2c_master_write(&mpu_i2c, MPU6050_ADDR, tx, 2, 100, true);
    cyhal_system_delay_ms(100);
    cyhal_i2c_master_write(&mpu_i2c, MPU6050_ADDR, tx, 2, 100, true);
    cyhal_system_delay_ms(150);

    tx[0] = MPU6050_REG_SMPLRT_DIV;  tx[1] = 0x07;
    cyhal_i2c_master_write(&mpu_i2c, MPU6050_ADDR, tx, 2, 100, true);
    tx[0] = MPU6050_REG_CONFIG;       tx[1] = 0x06;
    cyhal_i2c_master_write(&mpu_i2c, MPU6050_ADDR, tx, 2, 100, true);
    tx[0] = MPU6050_REG_GYRO_CONFIG;  tx[1] = 0x00;
    cyhal_i2c_master_write(&mpu_i2c, MPU6050_ADDR, tx, 2, 100, true);
    tx[0] = MPU6050_REG_ACCEL_CONFIG; tx[1] = 0x00;
    cyhal_i2c_master_write(&mpu_i2c, MPU6050_ADDR, tx, 2, 100, true);

    printf("[MPU6050] Init OK\n");
    return CY_RSLT_SUCCESS;
}

bool MPU6050_Read(float* ax, float* ay, float* az,
                  float* gx, float* gy, float* gz)
{
    uint8_t   reg = MPU6050_REG_ACCEL_XOUT_H;
    uint8_t   raw[14];
    cy_rslt_t result;

    result = cyhal_i2c_master_write(&mpu_i2c, MPU6050_ADDR, &reg, 1, 100, true);
    if(result != CY_RSLT_SUCCESS) return false;
    result = cyhal_i2c_master_read(&mpu_i2c, MPU6050_ADDR, raw, 14, 100, true);
    if(result != CY_RSLT_SUCCESS) return false;

    *ax = (float)(int16_t)((raw[0]  << 8)|raw[1])  / ACCEL_SCALE;
    *ay = (float)(int16_t)((raw[2]  << 8)|raw[3])  / ACCEL_SCALE;
    *az = (float)(int16_t)((raw[4]  << 8)|raw[5])  / ACCEL_SCALE;
    *gx = (float)(int16_t)((raw[8]  << 8)|raw[9])  / GYRO_SCALE;
    *gy = (float)(int16_t)((raw[10] << 8)|raw[11]) / GYRO_SCALE;
    *gz = (float)(int16_t)((raw[12] << 8)|raw[13]) / GYRO_SCALE;
    return true;
}

/******************************************************************************
* tcp_secure_client_task  [NODE1]
******************************************************************************/
void tcp_secure_client_task(void *arg)
{
    cy_rslt_t result;
    char      message_buffer[MAX_TCP_DATA_PACKET_LENGTH];
    uint32_t  bytes_sent = 0;
    float     temperature = 0.0f;
    float     ax=0, ay=0, az=0, gx=0, gy=0, gz=0;

    cy_wcm_config_t wifi_config = { .interface = WIFI_INTERFACE_TYPE };

    cy_socket_sockaddr_t tcp_server_address = {
        .ip_address.ip.v4   = TCP_SERVER_IP_ADDRESS,
        .ip_address.version = CY_SOCKET_IP_VER_V4,
        .port               = TCP_SERVER_PORT
    };

    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║  NODE1 — MPU6050 (Accel+Gyro) + DS18B20 (Temp only)    ║\n");
    printf("║  DS18B20 : P5[6]     (1-Wire, 4.7k pull-up to 3.3V)    ║\n");
    printf("║  MPU6050 : P6[4]/P6[5] (I2C)                           ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");

    result = cy_wcm_init(&wifi_config);
    if(result != CY_RSLT_SUCCESS)
    { printf("WCM init failed!\n"); CY_ASSERT(0); }
    printf("Wi-Fi Connection Manager initialized.\n");

    if(connect_to_wifi_ap() != CY_RSLT_SUCCESS)
    { printf("Failed to connect to Wi-Fi AP.\n"); CY_ASSERT(0); }

    connect_to_server = xSemaphoreCreateBinary();
    xSemaphoreGive(connect_to_server);

    result = cy_socket_init();
    if(result != CY_RSLT_SUCCESS)
    { printf("Socket init failed!\n"); CY_ASSERT(0); }
    printf("Socket library initialized\n\n");

    /* Init MPU6050 */
    printf("[INIT] MPU6050 on P6[4]/P6[5]...\n");
    if(MPU6050_Init() == CY_RSLT_SUCCESS)
        mpu6050_ready = true;
    else
        printf("[INIT] MPU6050 not found\n");

    /* Init DS18B20 */
    OW_Init();

    for(;;)
    {
        xSemaphoreTake(connect_to_server, portMAX_DELAY);
        printf("Connecting to STM32 TCP Server...\n\n");

        result = connect_to_tcp_server(tcp_server_address);
        if(result != CY_RSLT_SUCCESS)
        {
            printf("Failed to connect.\n");
            xSemaphoreGive(connect_to_server);
            continue;
        }

        printf("\n╔═══════════════════════════════════════════════════╗\n");
        printf("║  Connected to STM32 - Sending MPU6050 + DS18B20  ║\n");
        printf("╚═══════════════════════════════════════════════════╝\n\n");

        message_counter = 0;

        while(1)
        {
            message_counter++;
            printf("[#%lu] Reading sensors...\n", (unsigned long)message_counter);

            /* DS18B20 */
            bool ds_ok = DS18B20_Read(&temperature);
            if(ds_ok)
                printf("   DS18B20: Temp=%.2f C\n", temperature);
            else
                printf("   DS18B20: read failed!\n");

            /* MPU6050 */
            bool mpu_ok = false;
            if(mpu6050_ready)
            {
                mpu_ok = MPU6050_Read(&ax, &ay, &az, &gx, &gy, &gz);
                if(!mpu_ok)
                {
                    if(i2c_initialised)
                    { cyhal_i2c_free(&mpu_i2c); i2c_initialised=false; cyhal_system_delay_ms(100); }
                    if(MPU6050_Init() == CY_RSLT_SUCCESS)
                    { mpu6050_ready=true; mpu_ok=MPU6050_Read(&ax,&ay,&az,&gx,&gy,&gz); }
                }
            }

            if(mpu_ok)
                printf("   MPU6050: Ax=%.2f Ay=%.2f Az=%.2f Gx=%.2f Gy=%.2f Gz=%.2f\n",
                       ax,ay,az,gx,gy,gz);
            else
                printf("   MPU6050: ERROR\n");

            /* Build message
             * Both sensors encoded as float*100 integer
             * e.g. 25.06C -> 2506   9.81g -> 981
             */
            int iax=(int)(ax*100), iay=(int)(ay*100), iaz=(int)(az*100);
            int igx=(int)(gx*100), igy=(int)(gy*100), igz=(int)(gz*100);
            int itemp=(int)(temperature*100);

            if(mpu_ok && ds_ok)
                snprintf(message_buffer, sizeof(message_buffer),
                         "NODE1:Ax=%d Ay=%d Az=%d Gx=%d Gy=%d Gz=%d Temp=%d #%lu",
                         iax,iay,iaz,igx,igy,igz,itemp,(unsigned long)message_counter);
            else if(mpu_ok && !ds_ok)
                snprintf(message_buffer, sizeof(message_buffer),
                         "NODE1:Ax=%d Ay=%d Az=%d Gx=%d Gy=%d Gz=%d Temp=ERR #%lu",
                         iax,iay,iaz,igx,igy,igz,(unsigned long)message_counter);
            else if(!mpu_ok && ds_ok)
                snprintf(message_buffer, sizeof(message_buffer),
                         "NODE1:Ax=ERR Temp=%d #%lu",
                         itemp,(unsigned long)message_counter);
            else
                snprintf(message_buffer, sizeof(message_buffer),
                         "NODE1:SENSOR_ERROR #%lu",(unsigned long)message_counter);

            printf("   Sending: %s\n", message_buffer);

            bytes_sent = 0;
            result = cy_socket_send(client_handle, message_buffer,
                                    strlen(message_buffer),
                                    CY_SOCKET_FLAGS_NONE, &bytes_sent);
            if(result == CY_RSLT_SUCCESS)
            {
                printf("   Sent %lu bytes OK\n\n", (unsigned long)bytes_sent);
                cyhal_gpio_write(CYBSP_USER_LED, CYBSP_LED_STATE_ON);
                vTaskDelay(pdMS_TO_TICKS(50));
                cyhal_gpio_write(CYBSP_USER_LED, CYBSP_LED_STATE_OFF);
            }
            else
            {
                printf("   Send failed! 0x%08"PRIx32"\n\n",(uint32_t)result);
                break;
            }

            vTaskDelay(pdMS_TO_TICKS(MESSAGE_SEND_INTERVAL_MS));
        }

        printf("\nConnection lost. Reconnecting...\n\n");
        cy_socket_disconnect(client_handle, 0);
        cy_socket_delete(client_handle);
        vTaskDelay(pdMS_TO_TICKS(5000));
        xSemaphoreGive(connect_to_server);
    }
}

/******************************************************************************
* WiFi — Static IP 192.168.65.150 (NODE1)
******************************************************************************/
cy_rslt_t connect_to_wifi_ap(void)
{
    cy_rslt_t result;
    cy_wcm_connect_params_t wifi_conn_param;
    cy_wcm_ip_address_t     ip_address;
    cy_wcm_ip_setting_t     static_ip_settings;

    memset(&wifi_conn_param, 0, sizeof(cy_wcm_connect_params_t));
    memcpy(wifi_conn_param.ap_credentials.SSID,     WIFI_SSID,     sizeof(WIFI_SSID));
    memcpy(wifi_conn_param.ap_credentials.password, WIFI_PASSWORD, sizeof(WIFI_PASSWORD));
    wifi_conn_param.ap_credentials.security = WIFI_SECURITY_TYPE;

    printf("\n╔════════════════════════════════════════════════════╗\n");
    printf("║  Configuring Static IP Address (NODE1)...         ║\n");
    printf("╚════════════════════════════════════════════════════╝\n");

    static_ip_settings.ip_address.version = CY_WCM_IP_VER_V4;
    static_ip_settings.ip_address.ip.v4   = MAKE_IPV4_ADDRESS(192,168,65,150);
    static_ip_settings.gateway.version    = CY_WCM_IP_VER_V4;
    static_ip_settings.gateway.ip.v4      = MAKE_IPV4_ADDRESS(192,168,65,1);
    static_ip_settings.netmask.version    = CY_WCM_IP_VER_V4;
    static_ip_settings.netmask.ip.v4      = MAKE_IPV4_ADDRESS(255,255,255,0);
    wifi_conn_param.static_ip_settings     = &static_ip_settings;

    printf("  PSoC IP:  192.168.65.150\n");
    printf("  STM32 IP: 192.168.65.200\n\n");
    printf("Connecting to Wi-Fi '%s'...\n", WIFI_SSID);

    for(uint32_t i = 0; i < MAX_WIFI_CONN_RETRIES; i++)
    {
        result = cy_wcm_connect_ap(&wifi_conn_param, &ip_address);
        if(result == CY_RSLT_SUCCESS)
        {
            printf("Connected! IPv4: %s\n\n",
                   ip4addr_ntoa((const ip4_addr_t*)&ip_address.ip.v4));
            return CY_RSLT_SUCCESS;
        }
        printf("Retry %"PRIu32"...\n", i+1);
        vTaskDelay(pdMS_TO_TICKS(WIFI_CONN_RETRY_INTERVAL_MSEC));
    }
    return result;
}

/******************************************************************************
* TCP helpers
******************************************************************************/
cy_rslt_t create_tcp_client_socket(void)
{
    cy_rslt_t result;
    cy_socket_opt_callback_t cb;
    result = cy_socket_create(CY_SOCKET_DOMAIN_AF_INET, CY_SOCKET_TYPE_STREAM,
                              CY_SOCKET_IPPROTO_TCP, &client_handle);
    if(result != CY_RSLT_SUCCESS) return result;
    cb.callback = tcp_disconnection_handler; cb.arg = NULL;
    return cy_socket_setsockopt(client_handle, CY_SOCKET_SOL_SOCKET,
                                CY_SOCKET_SO_DISCONNECT_CALLBACK,
                                &cb, sizeof(cy_socket_opt_callback_t));
}

cy_rslt_t connect_to_tcp_server(cy_socket_sockaddr_t address)
{
    cy_rslt_t result = CY_RSLT_MODULE_SECURE_SOCKETS_TIMEOUT;
    for(uint32_t i = 0; i < MAX_TCP_SERVER_CONN_RETRIES; i++)
    {
        if(create_tcp_client_socket() != CY_RSLT_SUCCESS) CY_ASSERT(0);
        result = cy_socket_connect(client_handle, &address,
                                   sizeof(cy_socket_sockaddr_t));
        if(result == CY_RSLT_SUCCESS)
        { printf("TCP connection established!\n"); return result; }
        printf("Attempt %lu failed. Retrying...\n",(unsigned long)(i+1));
        cy_socket_delete(client_handle);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
    return result;
}

cy_rslt_t tcp_disconnection_handler(cy_socket_t socket_handle, void *arg)
{
    cy_socket_disconnect(socket_handle, 0);
    cy_socket_delete(socket_handle);
    printf("Disconnected from TCP server!\n");
    xSemaphoreGive(connect_to_server);
    return CY_RSLT_SUCCESS;
}

void read_uart_input(uint8_t* input_buffer_ptr)
{
    cy_rslt_t result = CY_RSLT_SUCCESS;
    uint8_t  *ptr    = input_buffer_ptr;
    uint32_t  numBytes;
    do {
        numBytes = cyhal_uart_readable(&cy_retarget_io_uart_obj);
        if(numBytes > 0)
        {
            result = cyhal_uart_getc(&cy_retarget_io_uart_obj, ptr, UART_INPUT_TIMEOUT_MS);
            if(result == CY_RSLT_SUCCESS)
            {
                if((*ptr=='\r')||(*ptr=='\n')) printf("\n");
                else { cyhal_uart_putc(&cy_retarget_io_uart_obj,*ptr);
                       if(*ptr!='\b') ptr++; else if(ptr!=input_buffer_ptr) ptr--; }
            }
        }
        vTaskDelay(RTOS_TICK_TO_WAIT);
    } while((*ptr!='\r')&&(*ptr!='\n'));
    *ptr='\0';
}

/* [] END OF FILE */