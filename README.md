# Device tree for OPPO A5 (`PBAM00`)

OPPO A5（2018，PBAM00）设备树，提供 PixelOS / LineageOS 的 Android 17 产品入口。

## 硬件规格

| 项目 | 规格 |
| --- | --- |
| 设备型号 / 项目编号 | `PBAM00` / `18031` |
| SoC | Qualcomm Snapdragon 450（SDM450 / msm8953 平台） |
| CPU | 八核 ARM Cortex-A53，最高 1.8 GHz |
| GPU | Qualcomm Adreno 506 |
| 内存 | LPDDR3 3 GB/4 GB |
| 存储 | eMMC5.1 32 GB/64 GB|
| 显示屏 | 6.2 英寸 LCD，720 × 1520 |
| 后置摄像头 | 13 MP 主摄 + 2 MP 景深 |
| 前置摄像头 | 8 MP |
| 电池 | 4230 mAh（典型） |
| USB | Micro-USB，USB 2.0 |
| 出厂系统 | ColorOS 5.1，基于 Android 8.1 |
| 分区结构 | A-Only，独立 boot / recovery，非动态分区 |

表中为硬件规格，不代表第三方 ROM 已实现全部原厂功能。

## 构建

设备树、vendor 和内核分别放在 `device/oppo/PBAM00`、`vendor/oppo/PBAM00`、`kernel/oppo/PBAM00`。
在装好依赖的兼容 Android 17 源码根目录运行 `bash device/oppo/PBAM00/tools/build-rom.sh`。
可选源码布局配置见 `build-dependencies/pbam00.xml`。
