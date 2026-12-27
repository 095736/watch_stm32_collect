#include "app_sensor.h"
#include <stdio.h>
#include <string.h>

// ---------------- 统一初始化表 ----------------
// optional=1：硬件未到，FAIL 属预期，打印备注不阻塞启动
typedef struct
{
    const char        *name;
    HAL_StatusTypeDef (*init)(void);
    uint8_t            optional;
} Sensor_Ops_t;

static const Sensor_Ops_t sensor_tab[] =
{
    { "MPU6050",  MPU6050_Init,  0 },
    { "MAX30102", MAX30102_Init, 0 },
    { "PCF8563",  PCF8563_Init,  0 },
    { "SHT30",    SHT_Init,      1 },  // 硬件未到
    { "BATTERY",  Battery_Init,  1 },  // 硬件未到
    { "LSM303",   LSM303_Init,   1 },  // 硬件未到
};
#define SENSOR_TAB_NUM  (sizeof(sensor_tab) / sizeof(sensor_tab[0]))

void Sensor_AllInit(void)
{
    I2C_Mutex_Init(&i2c1_mutex);

    for (uint8_t i = 0; i < SENSOR_TAB_NUM; i++)
    {
        HAL_StatusTypeDef e = sensor_tab[i].init();
        if (e == HAL_OK)
        {
            printf("[INIT] %-8s OK\r\n", sensor_tab[i].name);
        }
        else
        {
            printf("[INIT] %-8s FAIL%s\r\n",
                   sensor_tab[i].name,
                   sensor_tab[i].optional ? " (硬件未到,预期)" : "");
        }
    }

    // RTC 首次上电可能读到非法时间，写入默认值，便于观察走秒
    // ⚠️ 必须同时校验年份：只查时分秒的话，读出 "00-01-01 03:09:28"
    //    时 03<23 / 09<59 / 28<59 全部合法 → 跳过本分支 → 永远停在 2000 年，
    //    ESP32 端判为不可信时间，锁屏就只能显示 00:00（本地也没 NTP）。
    PCF8563_TimeTypeDef t;
    if (PCF8563_ReadTime(&t) != HAL_OK ||
        t.year == 0 ||                       // 年份为 0 → 从未校准过
        t.month == 0 || t.month > 12 ||
        t.day == 0 || t.day > 31 ||
        t.hour > 23 || t.min > 59 || t.sec > 59)
    {
        t.year = 26; t.month = 9; t.day = 25; t.week = 4;   // 2026-09-25 周五
        t.hour = 22; t.min = 54; t.sec = 0;
        PCF8563_SetTime(&t);
        printf("[RTC ] set default time 2026-09-25 22:54:00 (Fri)\r\n");
    }
}

// ---------------- 打包 + 发帧 ----------------
static uint32_t tx_seq = 0;

uint32_t Sensor_GetTxSeq(void)
{
    return tx_seq;
}

// 读传感器 → 打调试行 → UART_DMA_Send（文本先阻塞发完再启动 DMA，天然不冲突；
// ASCII 文本不含 0xAA，ESP32 解析器按 AA55 同步即可跳过文本）
//
// ⚠️ 调试行只发 PPG（MAX r:/i:），MPU/RTC 已走二进制帧，重复发纯属浪费。
//    50Hz 下每行多几十字节 = 每周期多 ~12ms 阻塞，会把 20ms 周期撑爆，
//    导致实际频率掉到 1Hz（ESP32 端算法窗口就永远攒不满）。
void Sensor_ReportTask(void)
{
    MPU6050_Data_t      mpu;
    MAX30102_Data_t     max;
    PCF8563_TimeTypeDef rtc;

    HAL_StatusTypeDef e_mpu = MPU6050_GetSample(&mpu);
    HAL_StatusTypeDef e_max = MAX30102_GetSample(&max);
    HAL_StatusTypeDef e_rtc = PCF8563_ReadTime(&rtc);

    // ---- PPG 调试行（阻塞，发完才启动下面的 DMA 帧）----
    // ~25字节 ≈ 4ms，20ms 周期内充裕
    printf("%sMAX r:%lu i:%lu\r\n",
           e_max == HAL_OK ? "" : "!",
           (unsigned long)max.red, (unsigned long)max.ir);

    // ---- 打包二进制帧 ----
    SensorData_T d;
    memset(&d, 0, sizeof(d));

    if (e_mpu == HAL_OK)
    {
        // float g → int16 mg（±2g 量程 → ±2000，不溢出）
        d.accel[0] = (int16_t)(mpu.ax * 1000.0f);
        d.accel[1] = (int16_t)(mpu.ay * 1000.0f);
        d.accel[2] = (int16_t)(mpu.az * 1000.0f);
        // float dps → int16 0.1dps（±250dps → ±2500，不溢出）
        d.gyro[0] = (int16_t)(mpu.gx * 10.0f);
        d.gyro[1] = (int16_t)(mpu.gy * 10.0f);
        d.gyro[2] = (int16_t)(mpu.gz * 10.0f);
    }

    if (e_rtc == HAL_OK)
    {
        d.datetime[0] = rtc.year;
        d.datetime[1] = rtc.month;
        d.datetime[2] = rtc.day;
        d.datetime[3] = rtc.hour;
        d.datetime[4] = rtc.min;
        d.datetime[5] = rtc.sec;
    }

    // SHT 硬件未到 → temp/humi 保持 0
    // MAX30102 心率血氧算法在 ESP32 → 本地不算，字段保持 0
    d.battery = Battery_GetPercent();  // ADC 硬件未到时为估算值

    UART_DMA_Send(&d);
    tx_seq++;
}
