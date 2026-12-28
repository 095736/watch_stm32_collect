# watch_stm32_collect

STM32L031 传感器采集节点 —— 为 [ESP32 Watch](https://github.com/095736/35) 提供生理与运动数据。

```
本节点 (STM32L031)  ──UART 单向──▶  ESP32 手表  ──▶  心率/血氧/姿态计算 · 显示
   50Hz 采样 + 打帧                    解析 AA55 帧
```

本节点**只负责采样与打包发送**，心率、血氧等算法在手表端完成——因此 PPG 必须以 **50Hz 连续采样**上传，否则手表端无法计算。

---

## 硬件

| 项 | 值 |
|---|---|
| MCU | **STM32L031G6Ux** · Cortex-M0+ · 80 MHz |
| 资源 | **32 KB Flash / 8 KB RAM** |
| 工程 | Keil MDK-ARM（`MDK-ARM/first.uvprojx`） |

### 外设与驱动

| 传感器 | 用途 | 驱动 |
|---|---|---|
| **MAX30102** | PPG 光电心率 / 血氧 | `BSP/bsp_max30102.c` |
| **MPU6050** | 三轴加速度 + 陀螺仪 | `BSP/bsp_mpu6050.c` |
| **LSM303** | 磁力计（姿态辅助） | `BSP/bsp_lsm303.c` |
| **PCF8563** | RTC 实时时钟 | `BSP/bsp_pcf8563.c` |
| **SHT** | 温湿度 | `BSP/bsp_sht.c` |
| 电池 | ADC 电量 | `BSP/bsp_battery.c` |
| LED | 状态指示 | `BSP/bsp_led.c` |
| ESP32 链路 | UART 上行 | `BSP/bsp_esp32_usart.c` |

中断与电源管理：`hard_interrupt.c`、`software_interrupt.c`、`sensor_power.c`。

## 通信协议

- **方向**：单向，本节点 → ESP32
- **速率**：**50 Hz**（20 ms 周期，`App/app_task.c`）
- **帧格式**：二进制帧，**`AA55` 同步头 + 32 字节载荷**
- **内容**：PPG 原始数据、MPU 姿态、RTC 时间、电量等；慢变字段（MPU/RTC/电量）随帧重复无害

> 帧内不含 `0xAA` 字节，因此 ESP32 解析器可按 `AA55` 同步直接跳过调试用 ASCII 文本行。

帧格式已在 **STM32 与 ESP32 两端逐字节核对一致**。

## 目录结构

```
Core/          STM32CubeMX 生成（main/gpio/adc/dma/i2c/tim/usart + 中断）
App/           应用层：app_sensor(采样打帧) · app_task(调度) · app_power · i2c_lock · task_sched
BSP/           板级驱动：传感器 + UART + 中断 + 电源
Middleware/    占位（当前未被引用）
MDK-ARM/       Keil 工程与启动文件
Drivers/       ST HAL + CMSIS（厂商提供）
```

## 构建

用 **Keil MDK** 打开 `MDK-ARM/first.uvprojx` 直接编译烧录（本机 UV4 位于 `D:\keil5\core\UV4`）。

## 已知限制

- **链路单向**：本节点只发不收，暂无握手/重传/应答
- **三级功耗管理为占位实现**，尚未接入实际的功耗状态机
- `Middleware/` 目前无引用，保留为后续扩展占位

## 关联项目

- [`35`](https://github.com/095736/35) —— ESP32 手表固件（**私有**），本节点的数据接收端
