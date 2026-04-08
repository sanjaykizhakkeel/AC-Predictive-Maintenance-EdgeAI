/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : STM32 HVAC Monitor + ML Fault Detection + Telegram Alerts
  *
  *  Fault Detection: Random Forest (50 trees, emlearn, rf_model.h)
  *    Classes: 0=Normal 1=FilterClog 2=CompressorFail
  *             3=RefrigerantLeak 4=FanFailure
  *
  *  Single server on ESP-01:
  *    Port 80 — PSoC nodes send sensor data
  *    Every 5 paired readings — Telegram bot sends ML classification result
  *
  *  Telegram:
  *    Normal  → "HVAC ML OK: Temp1=XX Temp2=XX  Confidence=XX%"
  *    Fault   → "HVAC ML FAULT: <FaultName>  Action: <...>  Confidence=XX%"
  *
  *  UART Pins:
  *    PB3, PB4  -> USART2  (ESP-01)
  *    PA2       -> LPUART1 (PuTTY debug)
  *
  *  LED blink codes:
  *    1 blink  = Node1 data received
  *    2 blinks = Node2 data received
  *    3 blinks = Fault detected by ML
  *    5 blinks = Telegram message sent
  *
  *  Files required in project:
  *    rf_model.h          — emlearn Random Forest (50 trees)
  *    fault_detector.h/.c — ML wrapper (replaces old rule-based version)
  ******************************************************************************
  */
/* USER CODE END Header */

#include "main.h"

/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "fault_detector.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PD */
#define LED_PIN              GPIO_PIN_5
#define LED_PORT             GPIOA
#define ESP_RX_BUFFER_SIZE   1024
#define DEBUG_MSG_SIZE       256
#define WIFI_SSID            "test"
#define WIFI_PASSWORD        "123456789"
#define ESP_CHUNK_SIZE       1400

/* ── FILL THESE IN ─────────────────────────────────────────────────────── */
#define TELEGRAM_BOT_TOKEN   "7848326907:AAEIQRt0SHiQ-yY17PBY_EAt89PRbDmxqTo"
#define TELEGRAM_CHAT_ID     "874641797"
/* ────────────────────────────────────────────────────────────────────────── */

/* Send Telegram update every N paired readings */
#define TELEGRAM_REPORT_EVERY  5
/* USER CODE END PD */

UART_HandleTypeDef hlpuart1;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
uint8_t  esp_rx_buffer[ESP_RX_BUFFER_SIZE];
uint8_t  esp_rx_byte;
volatile uint16_t esp_rx_index = 0;

char     debug_msg[DEBUG_MSG_SIZE];
uint32_t total_message_count = 0;
uint32_t node1_message_count = 0;
uint32_t node2_message_count = 0;
bool     server_running  = false;
bool     wifi_connected  = false;
uint32_t last_message_time = 0;

/* NODE1 */
float node1_ax = 0.0f, node1_ay = 0.0f, node1_az = 0.0f;
float node1_gx = 0.0f, node1_gy = 0.0f, node1_gz = 0.0f;
float node1_temperature = 0.0f;

/* NODE2 */
float node2_temperature = 0.0f;
float node2_ax = 0.0f, node2_ay = 0.0f, node2_az = 0.0f;
float node2_gx = 0.0f, node2_gy = 0.0f, node2_gz = 0.0f;

/* ML Fault detection state */
static bool     node1_data_ready    = false;
static bool     node2_data_ready    = false;
static uint8_t  last_fault_class    = 0;
static char     last_fault_name[32] = "Initializing...";
static bool     last_is_fault       = false;
static uint8_t  last_confidence_pct = 0;   /* RF majority vote % */
static uint32_t last_fault_time     = 0;
static uint32_t paired_count        = 0;   /* counts paired readings */

/* Fault action strings — indexed by fault_class */
static const char* const fault_actions_url[5] = {
    "System+OK",
    "Check+and+replace+air+filters",
    "Inspect+compressor+immediately",
    "Check+refrigerant+lines+and+levels",
    "Inspect+fan+motor+and+bearings"
};

/* Calibration struct — kept for API compatibility, ignored by ML model */
static FaultCalibration_t fault_cal;
/* USER CODE END PV */

/* ── Forward declarations ───────────────────────────────────────────────── */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_LPUART1_UART_Init(void);
static void MX_USART2_UART_Init(void);

void Debug_Print(const char* msg);
void ESP_Send(const char* cmd);
void ESP_WaitForResponse(const char* expected, uint32_t timeout_ms);
void ESP_ConfigureWiFi(void);
void ESP_StartTCPServer(void);
void ProcessESPData(void);
void LED_Blink(uint8_t times, uint16_t delay_ms);
void PrintSystemStatus(void);
static void float_to_str(char* buf, float val);
static void HandleNode1(const char* payload, int conn_id);
static void HandleNode2(const char* payload, int conn_id);
static void TryRunDetection(void);
static void RunFaultDetection(void);
static void SendTelegramMessage(const char* text);
static void SendTelegramStatus(void);

/* USER CODE BEGIN 0 */

void Debug_Print(const char* msg)
{
    HAL_UART_Transmit(&hlpuart1, (uint8_t*)msg, strlen(msg), 1000);
}

void ESP_Send(const char* cmd)
{
    HAL_UART_Transmit(&huart2, (uint8_t*)cmd, strlen(cmd), 1000);
    HAL_UART_Transmit(&huart2, (uint8_t*)"\r\n", 2, 1000);
}

void ESP_WaitForResponse(const char* expected, uint32_t timeout_ms)
{
    uint32_t start = HAL_GetTick();
    while((HAL_GetTick() - start) < timeout_ms)
    {
        if(strstr((char*)esp_rx_buffer, expected) != NULL) return;
        HAL_Delay(10);
    }
}

/* ─── Float → string ────────────────────────────────────────────────────── */
static void float_to_str(char* buf, float val)
{
    int sign = (val < 0.0f) ? -1 : 1;
    if(val < 0.0f) val = -val;
    int whole = (int)val;
    int frac  = (int)((val - (float)whole) * 100.0f + 0.5f);
    if(frac >= 100) { whole++; frac -= 100; }
    if(sign < 0) sprintf(buf, "-%d.%02d", whole, frac);
    else         sprintf(buf, "%d.%02d",  whole, frac);
}

/* ─────────────────────────────────────────────────────────────────────────
 * SendTelegramMessage  (plain TCP, port 80 — same as original)
 * Uses ConnID=4 so it never clashes with node connections (0-3).
 * ─────────────────────────────────────────────────────────────────────────
 */
static void SendTelegramMessage(const char* text)
{
    char http_req[700];
    char cmd[64];

    snprintf(http_req, sizeof(http_req),
        "GET /bot%s/sendMessage?chat_id=%s&text=%s HTTP/1.1\r\n"
        "Host: api.telegram.org\r\n"
        "Connection: close\r\n"
        "\r\n",
        TELEGRAM_BOT_TOKEN, TELEGRAM_CHAT_ID, text);

    uint16_t req_len = (uint16_t)strlen(http_req);

    Debug_Print("[TG] Connecting (plain TCP port 80)...\r\n");

    esp_rx_index = 0;
    memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    ESP_Send("AT+CIPSTART=4,\"TCP\",\"149.154.167.198\",80");
    HAL_Delay(3000);

    if(!strstr((char*)esp_rx_buffer, "OK") &&
       !strstr((char*)esp_rx_buffer, "CONNECT"))
    {
        Debug_Print("[TG] TCP connection FAILED\r\n");
        Debug_Print("[TG] ESP response: ");
        Debug_Print((char*)esp_rx_buffer);
        Debug_Print("\r\n");
        return;
    }

    Debug_Print("[TG] TCP connected. Sending HTTP request...\r\n");

    sprintf(cmd, "AT+CIPSEND=4,%d", req_len);
    esp_rx_index = 0;
    memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    ESP_Send(cmd);
    HAL_Delay(500);

    ESP_WaitForResponse(">", 3000);

    HAL_UART_Transmit(&huart2, (uint8_t*)http_req, req_len, 5000);
    HAL_Delay(4000);

    if(strstr((char*)esp_rx_buffer, "\"ok\":true"))
    {
        Debug_Print("[TG] Message sent OK\r\n");
        LED_Blink(5, 80);   /* 5 blinks = Telegram sent */
    }
    else
    {
        Debug_Print("[TG] Send may have failed. Response:\r\n");
        Debug_Print((char*)esp_rx_buffer);
        Debug_Print("\r\n");
    }

    ESP_Send("AT+CIPCLOSE=4");
    HAL_Delay(500);

    sprintf(debug_msg, "[TG] Done: %s\r\n", text);
    Debug_Print(debug_msg);
}

/* ─────────────────────────────────────────────────────────────────────────
 * SendTelegramStatus
 * Formats and sends ML classification result to Telegram.
 * Called every TELEGRAM_REPORT_EVERY paired readings.
 * Includes fault class name and RF confidence percentage.
 * ─────────────────────────────────────────────────────────────────────────
 */
static void SendTelegramStatus(void)
{
    char t1[12], t2[12];
    float_to_str(t1, node1_temperature);
    float_to_str(t2, node2_temperature);

    char text[350];

    if(last_is_fault)
    {
        /* Fault message — class name and action from ML result */
        snprintf(text, sizeof(text),
            "HVAC+ML+FAULT+DETECTED%0A"
            "Fault:+%s%0A"
            "Action:+%s%0A"
            "Confidence:+%d%%%0A"
            "Temp1:+%sC%0A"
            "Temp2:+%sC%0A"
            "Reading:+%lu",
            last_fault_name,
            fault_actions_url[last_fault_class < 5 ? last_fault_class : 0],
            last_confidence_pct,
            t1, t2,
            (unsigned long)paired_count);
    }
    else
    {
        /* Normal status */
        snprintf(text, sizeof(text),
            "HVAC+ML+OK+-+Normal+Operation%0A"
            "Confidence:+%d%%%0A"
            "Temp1:+%sC%0A"
            "Temp2:+%sC%0A"
            "Reading:+%lu",
            last_confidence_pct,
            t1, t2,
            (unsigned long)paired_count);
    }

    SendTelegramMessage(text);
}

/* ─────────────────────────────────────────────────────────────────────────
 * RunFaultDetection
 * Calls the ML Random Forest classifier via FAULT_Classify().
 * Stores result in global state variables.
 * ─────────────────────────────────────────────────────────────────────────
 */
static void RunFaultDetection(void)
{
    FaultResult_t fault = FAULT_Classify(
        &fault_cal,              /* ignored by ML model, kept for API compat */
        node1_temperature,
        node1_ax, node1_ay, node1_az,
        node1_gx, node1_gy, node1_gz,
        node2_temperature,
        node2_ax, node2_ay, node2_az,
        node2_gx, node2_gy, node2_gz
    );

    last_fault_class    = fault.fault_class;
    last_is_fault       = fault.is_fault;
    last_confidence_pct = fault.confidence_pct;   /* ML confidence 0-100% */
    last_fault_time     = HAL_GetTick();

    strncpy(last_fault_name, fault.fault_name, sizeof(last_fault_name) - 1);
    last_fault_name[sizeof(last_fault_name) - 1] = '\0';

    /* Extra LED alert when ML detects a fault */
    if(fault.is_fault)
        LED_Blink(3, 150);   /* 3 blinks = fault detected */

    FAULT_Print(&fault);
}

/* ─────────────────────────────────────────────────────────────────────────
 * TryRunDetection
 * Runs when EITHER node has new data.
 * Every TELEGRAM_REPORT_EVERY paired readings sends a Telegram update.
 * If ML detects a fault, also sends an IMMEDIATE Telegram alert.
 * ─────────────────────────────────────────────────────────────────────────
 */
static void TryRunDetection(void)
{
	if(!node1_data_ready || !node2_data_ready) return;

    bool both_ready = node1_data_ready && node2_data_ready;

    if(both_ready)
    {
        paired_count++;
        sprintf(debug_msg, "[ML] Paired reading #%lu — running RF classifier...\r\n",
                (unsigned long)paired_count);
        Debug_Print(debug_msg);
    }

    /* Run ML fault detection */
    RunFaultDetection();

    /* ── Telegram logic ──────────────────────────────────────────────────
     *  1. Immediate alert on EVERY fault detection (don't wait for interval)
     *  2. Periodic normal-status report every TELEGRAM_REPORT_EVERY readings
     * ─────────────────────────────────────────────────────────────────── */
    if(both_ready)
    {
        if(last_is_fault)
        {
            /* Immediate Telegram on fault */
            Debug_Print("[TG] FAULT detected — sending immediate Telegram alert!\r\n");
            SendTelegramStatus();
        }
        else if(paired_count % TELEGRAM_REPORT_EVERY == 0)
        {
            /* Periodic normal status */
            Debug_Print("[TG] Scheduled status update...\r\n");
            SendTelegramStatus();
        }
    }

    node1_data_ready = false;
    node2_data_ready = false;
}

/* ─── NODE1 handler ─────────────────────────────────────────────────────── */
static void HandleNode1(const char* payload, int conn_id)
{
    total_message_count++;
    node1_message_count++;
    last_message_time = HAL_GetTick();

    if(strstr(payload, "SENSOR_ERROR"))
    {
        Debug_Print("\r\n[NODE1] Sensor error!\r\n");
        LED_Blink(1, 100);
        char close_cmd[32];
        sprintf(close_cmd, "AT+CIPCLOSE=%d", conn_id);
        ESP_Send(close_cmd);
        HAL_Delay(100);
        return;
    }

    char* ptr;
    bool has_mpu = (strstr(payload,"Ax=") && !strstr(payload,"Ax=ERR"));
    if(has_mpu)
    {
        ptr=strstr(payload,"Ax="); if(ptr) node1_ax=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Ay="); if(ptr) node1_ay=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Az="); if(ptr) node1_az=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Gx="); if(ptr) node1_gx=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Gy="); if(ptr) node1_gy=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Gz="); if(ptr) node1_gz=(float)atoi(ptr+3)/100.0f;
    }
    bool has_temp = (strstr(payload,"Temp=") && !strstr(payload,"Temp=ERR"));
    if(has_temp)
    { ptr=strstr(payload,"Temp="); if(ptr) node1_temperature=(float)atoi(ptr+5)/100.0f; }

    char ax_s[12],ay_s[12],az_s[12],gx_s[12],gy_s[12],gz_s[12],t1_s[12];
    float_to_str(ax_s,node1_ax); float_to_str(ay_s,node1_ay);
    float_to_str(az_s,node1_az); float_to_str(gx_s,node1_gx);
    float_to_str(gy_s,node1_gy); float_to_str(gz_s,node1_gz);
    float_to_str(t1_s,node1_temperature);

    Debug_Print("\r\n╔════════════════════════════════════════════════╗\r\n");
    Debug_Print("║     NODE1 - MPU6050 + DS18B20 SENSOR DATA      ║\r\n");
    Debug_Print("╠════════════════════════════════════════════════╣\r\n");
    if(has_mpu)
    {
        Debug_Print("║  [ MPU6050 - ACCELEROMETER ]                   ║\r\n");
        sprintf(debug_msg,"║  Ax : %-8s g                            ║\r\n",ax_s); Debug_Print(debug_msg);
        sprintf(debug_msg,"║  Ay : %-8s g                            ║\r\n",ay_s); Debug_Print(debug_msg);
        sprintf(debug_msg,"║  Az : %-8s g                            ║\r\n",az_s); Debug_Print(debug_msg);
        Debug_Print("║  [ MPU6050 - GYROSCOPE ]                       ║\r\n");
        sprintf(debug_msg,"║  Gx : %-8s deg/s                        ║\r\n",gx_s); Debug_Print(debug_msg);
        sprintf(debug_msg,"║  Gy : %-8s deg/s                        ║\r\n",gy_s); Debug_Print(debug_msg);
        sprintf(debug_msg,"║  Gz : %-8s deg/s                        ║\r\n",gz_s); Debug_Print(debug_msg);
    }
    else Debug_Print("║  MPU6050 : ERROR                               ║\r\n");
    Debug_Print("║  [ DS18B20 - TEMPERATURE ]                     ║\r\n");
    if(has_temp)
    { sprintf(debug_msg,"║  Temperature : %-8s C                   ║\r\n",t1_s); Debug_Print(debug_msg); }
    else Debug_Print("║  DS18B20 : ERROR                               ║\r\n");
    Debug_Print("╠════════════════════════════════════════════════╣\r\n");
    sprintf(debug_msg,"║  NODE1 Msg # : %-5lu                           ║\r\n",node1_message_count);
    Debug_Print(debug_msg);
    Debug_Print("╚════════════════════════════════════════════════╝\r\n");

    LED_Blink(1, 100);
    node1_data_ready = true;
    TryRunDetection();

    char close_cmd[32];
    sprintf(close_cmd, "AT+CIPCLOSE=%d", conn_id);
    ESP_Send(close_cmd);
    HAL_Delay(100);
}

/* ─── NODE2 handler ─────────────────────────────────────────────────────── */
static void HandleNode2(const char* payload, int conn_id)
{
    total_message_count++;
    node2_message_count++;
    last_message_time = HAL_GetTick();

    if(strstr(payload, "SENSOR_ERROR"))
    {
        Debug_Print("\r\n[NODE2] Sensor error!\r\n");
        LED_Blink(2, 100);
        char close_cmd[32];
        sprintf(close_cmd, "AT+CIPCLOSE=%d", conn_id);
        ESP_Send(close_cmd);
        HAL_Delay(100);
        return;
    }

    char* ptr;
    bool has_temp = (strstr(payload,"Temp=") && !strstr(payload,"Temp=ERR"));
    if(has_temp)
    { ptr=strstr(payload,"Temp="); if(ptr) node2_temperature=(float)atoi(ptr+5)/100.0f; }

    bool has_mpu = (strstr(payload,"Ax=") && !strstr(payload,"Ax=ERR"));
    if(has_mpu)
    {
        ptr=strstr(payload,"Ax="); if(ptr) node2_ax=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Ay="); if(ptr) node2_ay=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Az="); if(ptr) node2_az=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Gx="); if(ptr) node2_gx=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Gy="); if(ptr) node2_gy=(float)atoi(ptr+3)/100.0f;
        ptr=strstr(payload,"Gz="); if(ptr) node2_gz=(float)atoi(ptr+3)/100.0f;
    }

    char ax_s[12],ay_s[12],az_s[12],gx_s[12],gy_s[12],gz_s[12],t2_s[12];
    float_to_str(ax_s,node2_ax); float_to_str(ay_s,node2_ay);
    float_to_str(az_s,node2_az); float_to_str(gx_s,node2_gx);
    float_to_str(gy_s,node2_gy); float_to_str(gz_s,node2_gz);
    float_to_str(t2_s,node2_temperature);

    Debug_Print("\r\n╔════════════════════════════════════════════════╗\r\n");
    Debug_Print("║     NODE2 - DS18B20 + MPU6050 SENSOR DATA      ║\r\n");
    Debug_Print("╠════════════════════════════════════════════════╣\r\n");
    Debug_Print("║  [ DS18B20 - TEMPERATURE ]                     ║\r\n");
    if(has_temp)
    { sprintf(debug_msg,"║  Temperature : %-8s C                   ║\r\n",t2_s); Debug_Print(debug_msg); }
    else Debug_Print("║  DS18B20 : ERROR                               ║\r\n");
    if(has_mpu)
    {
        Debug_Print("║  [ MPU6050 - ACCELEROMETER ]                   ║\r\n");
        sprintf(debug_msg,"║  Ax : %-8s g                            ║\r\n",ax_s); Debug_Print(debug_msg);
        sprintf(debug_msg,"║  Ay : %-8s g                            ║\r\n",ay_s); Debug_Print(debug_msg);
        sprintf(debug_msg,"║  Az : %-8s g                            ║\r\n",az_s); Debug_Print(debug_msg);
        Debug_Print("║  [ MPU6050 - GYROSCOPE ]                       ║\r\n");
        sprintf(debug_msg,"║  Gx : %-8s deg/s                        ║\r\n",gx_s); Debug_Print(debug_msg);
        sprintf(debug_msg,"║  Gy : %-8s deg/s                        ║\r\n",gy_s); Debug_Print(debug_msg);
        sprintf(debug_msg,"║  Gz : %-8s deg/s                        ║\r\n",gz_s); Debug_Print(debug_msg);
    }
    else Debug_Print("║  MPU6050 : ERROR                               ║\r\n");
    Debug_Print("╠════════════════════════════════════════════════╣\r\n");
    sprintf(debug_msg,"║  NODE2 Msg # : %-5lu                           ║\r\n",node2_message_count);
    Debug_Print(debug_msg);
    Debug_Print("╚════════════════════════════════════════════════╝\r\n");

    LED_Blink(2, 100);
    node2_data_ready = true;
    TryRunDetection();

    char close_cmd[32];
    sprintf(close_cmd, "AT+CIPCLOSE=%d", conn_id);
    ESP_Send(close_cmd);
    HAL_Delay(100);
}

/* ─── ProcessESPData ────────────────────────────────────────────────────── */
void ProcessESPData(void)
{
    char* buf = (char*)esp_rx_buffer;

    if(strstr(buf,"CONNECT")) { Debug_Print("\r\n[INFO] Client connected\r\n"); LED_Blink(2,50); }
    if(strstr(buf,"CLOSED"))    Debug_Print("\r\n[INFO] Client disconnected\r\n");

    char* search_pos = buf;

    while(1)
    {
        char* ipd = strstr(search_pos, "+IPD,");
        if(!ipd) break;

        int conn_id=-1, data_len=0, header_consumed=0;
        int parsed = sscanf(ipd, "+IPD,%d,%d:%n", &conn_id, &data_len, &header_consumed);
        if(parsed < 2 || header_consumed == 0) { search_pos = ipd+5; continue; }

        char* payload_start = ipd + header_consumed;
        int bytes_avail = (int)(esp_rx_index) - (int)(payload_start - buf);
        if(bytes_avail < data_len) break;

        char payload[512] = {0};
        int copy_len = (data_len < (int)(sizeof(payload)-1)) ? data_len : (int)(sizeof(payload)-1);
        memcpy(payload, payload_start, copy_len);
        payload[copy_len] = '\0';

        sprintf(debug_msg, "[RX] ConnID=%d Len=%d\r\n", conn_id, data_len);
        Debug_Print(debug_msg);

        char* eol = strpbrk(payload, "\r\n");
        if(eol) *eol = '\0';

        if(strncmp(payload, "NODE1:", 6) == 0)
            HandleNode1(payload + 6, conn_id);
        else if(strncmp(payload, "NODE2:", 6) == 0)
            HandleNode2(payload + 6, conn_id);
        else
        {
            Debug_Print("[WARN] Unknown payload: ");
            Debug_Print(payload);
            Debug_Print("\r\n");
            char close_cmd[32];
            sprintf(close_cmd, "AT+CIPCLOSE=%d", conn_id);
            ESP_Send(close_cmd);
            HAL_Delay(100);
        }

        search_pos = payload_start + data_len;
    }

    esp_rx_index = 0;
    memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
}

/* ─── WiFi configuration ────────────────────────────────────────────────── */
void ESP_ConfigureWiFi(void)
{
    char wifi_cmd[128];
    Debug_Print("      Configuring WiFi credentials...\r\n");

    esp_rx_index = 0; memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    ESP_Send("AT+CWMODE=1"); HAL_Delay(1000);

    esp_rx_index = 0; memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    ESP_Send("AT+CIPSTA=\"192.168.65.200\",\"192.168.65.1\",\"255.255.255.0\"");
    HAL_Delay(1000);
    Debug_Print("      Static IP set: 192.168.65.200\r\n");

    esp_rx_index = 0; memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    sprintf(wifi_cmd, "AT+CWJAP=\"%s\",\"%s\"", WIFI_SSID, WIFI_PASSWORD);
    ESP_Send(wifi_cmd);
    Debug_Print("      Connecting to WiFi...\r\n");
    HAL_Delay(15000);

    if(strstr((char*)esp_rx_buffer, "WIFI CONNECTED") ||
       strstr((char*)esp_rx_buffer, "WIFI GOT IP")    ||
       strstr((char*)esp_rx_buffer, "OK"))
    {
        wifi_connected = true;
        sprintf(debug_msg, "      Connected to WiFi: %s\r\n\r\n", WIFI_SSID);
        Debug_Print(debug_msg);
    }
    else
    {
        Debug_Print("      WiFi connection failed!\r\n\r\n");
        LED_Blink(10, 100);
    }
}

/* ─── TCP server init ───────────────────────────────────────────────────── */
void ESP_StartTCPServer(void)
{
    Debug_Print("\r\n╔════════════════════════════════════════╗\r\n");
    Debug_Print("║   ESP-01 Single-Port Server Init      ║\r\n");
    Debug_Print("╚════════════════════════════════════════╝\r\n\r\n");

    Debug_Print("[1/7] Testing ESP-01...\r\n");
    esp_rx_index = 0; memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    ESP_Send("AT"); HAL_Delay(1000);
    if(strstr((char*)esp_rx_buffer, "OK"))
        Debug_Print("      ESP-01 responding\r\n\r\n");
    else
    {
        Debug_Print("      ESP-01 not responding!\r\n\r\n");
        LED_Blink(10, 100); return;
    }

    Debug_Print("[2/7] Checking WiFi...\r\n");
    esp_rx_index = 0; memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    ESP_Send("AT+CWJAP?"); HAL_Delay(2000);
    if(strstr((char*)esp_rx_buffer, "+CWJAP:"))
    {
        wifi_connected = true;
        Debug_Print("      WiFi already connected\r\n\r\n");
    }
    else
    {
        Debug_Print("      Configuring WiFi...\r\n");
        ESP_ConfigureWiFi();
        if(!wifi_connected)
        {
            Debug_Print("[ERROR] WiFi failed!\r\n");
            LED_Blink(5, 200); return;
        }
    }

    Debug_Print("[3/7] Getting IP...\r\n");
    char found_ip[32] = {0};
    int  ip_valid = 0;
    for(int a = 0; a < 20; a++)
    {
        esp_rx_index = 0; memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
        ESP_Send("AT+CIFSR"); HAL_Delay(3000);
        char* ip_start = strstr((char*)esp_rx_buffer, "STAIP,\"");
        if(ip_start)
        {
            ip_start += 7;
            char* ip_end = strchr(ip_start, '\"');
            if(ip_end && ip_end > ip_start)
            {
                int len = ip_end - ip_start;
                strncpy(found_ip, ip_start, len);
                found_ip[len] = '\0';
                if(strcmp(found_ip, "0.0.0.0") != 0) { ip_valid = 1; break; }
            }
        }
        HAL_Delay(2000);
    }
    if(ip_valid)
    { sprintf(debug_msg, "      IP: %s\r\n\r\n", found_ip); Debug_Print(debug_msg); }

    Debug_Print("[4/7] Closing old servers...\r\n");
    ESP_Send("AT+CIPSERVER=0,80"); HAL_Delay(500);
    ESP_Send("AT+CIPSERVER=0");    HAL_Delay(1000);
    Debug_Print("      Done\r\n\r\n");

    Debug_Print("[5/7] Enabling CIPMUX=1...\r\n");
    esp_rx_index = 0; memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    ESP_Send("AT+CIPMUX=1"); HAL_Delay(1000);
    Debug_Print("      OK\r\n\r\n");

    Debug_Print("[6/7] Starting TCP server on port 80...\r\n");
    esp_rx_index = 0; memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
    ESP_Send("AT+CIPSERVER=1,80"); HAL_Delay(1500);
    Debug_Print("      Port 80 ready\r\n\r\n");

    Debug_Print("[7/7] Setting timeout...\r\n");
    ESP_Send("AT+CIPSTO=30"); HAL_Delay(500);
    Debug_Print("      30s timeout set\r\n\r\n");

    server_running = true;

    Debug_Print("╔════════════════════════════════════════════════╗\r\n");
    Debug_Print("║  Server Ready — Port 80                       ║\r\n");
    Debug_Print("║  PSoC nodes  : connect to port 80             ║\r\n");
    Debug_Print("║  Telegram    : plain TCP port 80 (no SSL)     ║\r\n");
    Debug_Print("╚════════════════════════════════════════════════╝\r\n\r\n");

    LED_Blink(3, 200);
}

/* ─── LED helper ────────────────────────────────────────────────────────── */
void LED_Blink(uint8_t times, uint16_t delay_ms)
{
    for(uint8_t i = 0; i < times; i++)
    {
        HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
        HAL_Delay(delay_ms);
        HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_RESET);
        if(i < times-1) HAL_Delay(delay_ms);
    }
}

/* ─── Status print ──────────────────────────────────────────────────────── */
void PrintSystemStatus(void)
{
	 if(paired_count == 0)
	    {
	        Debug_Print("[STATUS] No paired readings yet.\r\n");
	        Debug_Print(node1_message_count > 0 ?
	            "[STATUS] Node1 : CONNECTED\r\n" :
	            "[STATUS] Node1 : NO DATA - check PSoC firmware/IP\r\n");
	        Debug_Print(node2_message_count > 0 ?
	            "[STATUS] Node2 : CONNECTED\r\n" :
	            "[STATUS] Node2 : NO DATA\r\n");
	        return;
	    }
    char t1s[12], t2s[12];
    float_to_str(t1s, node1_temperature);
    float_to_str(t2s, node2_temperature);
    Debug_Print("╭────────────────────────────────────────╮\r\n");
    Debug_Print("│      ML SYSTEM STATUS (RF Model)       │\r\n");
    Debug_Print("├────────────────────────────────────────┤\r\n");
    sprintf(debug_msg,"│ WiFi       : %-12s           │\r\n",
            wifi_connected?"Connected":"Disconnected"); Debug_Print(debug_msg);
    sprintf(debug_msg,"│ ML Result  : %-20s   │\r\n", last_fault_name); Debug_Print(debug_msg);
    sprintf(debug_msg,"│ Confidence : %3d%%                      │\r\n", last_confidence_pct); Debug_Print(debug_msg);
    sprintf(debug_msg,"│ Fault?     : %-5s                     │\r\n", last_is_fault ? "YES" : "NO"); Debug_Print(debug_msg);
    sprintf(debug_msg,"│ Temp1      : %-8s C              │\r\n",t1s); Debug_Print(debug_msg);
    sprintf(debug_msg,"│ Temp2      : %-8s C              │\r\n",t2s); Debug_Print(debug_msg);
    sprintf(debug_msg,"│ Paired     : %-5lu readings           │\r\n",paired_count); Debug_Print(debug_msg);
    sprintf(debug_msg,"│ Total msgs : %-5lu                    │\r\n",total_message_count); Debug_Print(debug_msg);
    Debug_Print("╰────────────────────────────────────────╯\r\n\r\n");
}

/* USER CODE END 0 */

/* ─── main ──────────────────────────────────────────────────────────────── */
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_LPUART1_UART_Init();
    MX_USART2_UART_Init();

    Debug_Print("\r\n\r\n");
    Debug_Print("╔════════════════════════════════════════════════╗\r\n");
    Debug_Print("║  STM32 HVAC Monitor — ML Fault Detection  v3  ║\r\n");
    Debug_Print("║  Model : Random Forest (50 trees, emlearn)    ║\r\n");
    Debug_Print("║  Classes: Normal / FilterClog / Compressor    ║\r\n");
    Debug_Print("║           RefrigerantLeak / FanFailure        ║\r\n");
    Debug_Print("║  Alerts : Telegram (immediate on fault)       ║\r\n");
    Debug_Print("╚════════════════════════════════════════════════╝\r\n\r\n");

    /* ── ML model needs no calibration baseline ───────────────────────── *
     * FAULT_Init() just zeroes the struct. The RF model is fully trained  *
     * and embedded in rf_model.h — no runtime baseline needed.            *
     * ─────────────────────────────────────────────────────────────────── */
    FAULT_Init(&fault_cal);
    strncpy(last_fault_name, "Normal", sizeof(last_fault_name));

    Debug_Print("[ML] Random Forest model loaded.\r\n");
    Debug_Print("[ML] 50 trees x 14 features x 5 classes — ACTIVE.\r\n\r\n");

    LED_Blink(3, 100);
    HAL_Delay(2000);

    HAL_UART_Receive_IT(&huart2, &esp_rx_byte, 1);
    ESP_StartTCPServer();

    /* Boot notification via Telegram */
    Debug_Print("[TG] Sending boot notification...\r\n");
    SendTelegramMessage(
        "HVAC+ML+Monitor+Started%0A"
        "Model:+Random+Forest+(50+trees)%0A"
        "Classes:+Normal,FilterClog,CompressorFail,%0A"
        "RefrigerantLeak,FanFailure%0A"
        "Status:+Waiting+for+sensor+data..."
    );

    Debug_Print("Ready. Waiting for sensor data...\r\n\r\n");

    uint32_t last_status = HAL_GetTick();

    while(1)
    {
        if(esp_rx_index > 10)
            ProcessESPData();

        /* Print system status to PuTTY every 60 seconds */
        if((HAL_GetTick() - last_status) > 10000)
        {
            PrintSystemStatus();
            last_status = HAL_GetTick();
        }

        HAL_Delay(10);
    }
}

/* ─── Peripheral init ───────────────────────────────────────────────────── */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);
    RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM            = RCC_PLLM_DIV4;
    RCC_OscInitStruct.PLL.PLLN            = 85;
    RCC_OscInitStruct.PLL.PLLP            = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ            = RCC_PLLQ_DIV2;
    RCC_OscInitStruct.PLL.PLLR            = RCC_PLLR_DIV2;
    if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) Error_Handler();
    RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                     |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK) Error_Handler();
}

static void MX_LPUART1_UART_Init(void)
{
    hlpuart1.Instance = LPUART1;
    hlpuart1.Init.BaudRate = 115200;
    hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
    hlpuart1.Init.StopBits = UART_STOPBITS_1;
    hlpuart1.Init.Parity = UART_PARITY_NONE;
    hlpuart1.Init.Mode = UART_MODE_TX_RX;
    hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    hlpuart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if(HAL_UART_Init(&hlpuart1) != HAL_OK) Error_Handler();
    if(HAL_UARTEx_SetTxFifoThreshold(&hlpuart1,UART_TXFIFO_THRESHOLD_1_8) != HAL_OK) Error_Handler();
    if(HAL_UARTEx_SetRxFifoThreshold(&hlpuart1,UART_RXFIFO_THRESHOLD_1_8) != HAL_OK) Error_Handler();
    if(HAL_UARTEx_DisableFifoMode(&hlpuart1) != HAL_OK) Error_Handler();
}

static void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if(HAL_UART_Init(&huart2) != HAL_OK) Error_Handler();
    if(HAL_UARTEx_SetTxFifoThreshold(&huart2,UART_TXFIFO_THRESHOLD_1_8) != HAL_OK) Error_Handler();
    if(HAL_UARTEx_SetRxFifoThreshold(&huart2,UART_RXFIFO_THRESHOLD_1_8) != HAL_OK) Error_Handler();
    if(HAL_UARTEx_DisableFifoMode(&huart2) != HAL_OK) Error_Handler();
}

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    GPIO_InitStruct.Pin   = GPIO_PIN_5;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART2)
    {
        if(esp_rx_index < sizeof(esp_rx_buffer) - 1)
            esp_rx_buffer[esp_rx_index++] = esp_rx_byte;
        else
        {
            esp_rx_index = 0;
            memset(esp_rx_buffer, 0, sizeof(esp_rx_buffer));
        }
        HAL_UART_Receive_IT(&huart2, &esp_rx_byte, 1);
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while(1)
    {
        HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        HAL_Delay(50);
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line) {}
#endif
