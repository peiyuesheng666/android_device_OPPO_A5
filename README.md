# Device tree for OPPO A5 (`PBAM00`)

OPPO A5（2018，PBAM00）设备树，提供 PixelOS / LineageOS 的 Android 17 产品入口。

## 硬件规格

| 项目 | 规格 |
| --- | --- |
| 设备型号 / 项目编号 | `PBAM00` / `18031` |
| SoC | Qualcomm Snapdragon 450（SDM450 / msm8953 平台） |
| CPU | 八核 ARM Cortex-A53，最高 1.8 GHz |
| GPU | Qualcomm Adreno 506 |
| 内存 | 本项目测试机为 4 GB |
| 存储 | eMMC |
| 显示屏 | 6.2 英寸 LCD，720 × 1520 |
| 后置摄像头 | 13 MP 主摄 + 2 MP 景深 |
| 前置摄像头 | 8 MP |
| 电池 | 4230 mAh（典型） |
| USB | Micro-USB，USB 2.0 |
| 出厂系统 | ColorOS 5.1，基于 Android 8.1 |
| 分区结构 | A-only，独立 boot / recovery，非动态分区 |

表中为硬件规格，不代表第三方 ROM 已实现全部原厂功能。

## 源码布局

设备树放在 `device/oppo/PBAM00`，配套厂商文件放在 `vendor/oppo/PBAM00`，
内核源码放在 `kernel/oppo/PBAM00`。对应仓库为
[`android_vendor_OPPO_A5`](https://github.com/peiyuesheng666/android_vendor_OPPO_A5)
和 [`android_kernel_OPPO_A5`](https://github.com/peiyuesheng666/android_kernel_OPPO_A5)。
当前归档内核为 Linux 4.19.325；ACK Android 18 / 7.3 的迁移另行进行。

PixelOS 产品为 `custom_PBAM00-cp2a-userdebug`，LineageOS 产品为
`lineage_PBAM00-cp2a-userdebug`。构建入口为 Android 源码根目录下的
`bash device/oppo/PBAM00/tools/build-rom.sh`；需使用兼容的 Android 17 ROM 源码、
配套 vendor / kernel 仓库及 Proton Clang 13 工具链。

## 获取与构建

三份 A5 仓库需要有读取权限的 GitHub 账号。以下命令在 Linux 上执行，
并预先安装 Android 构建依赖、`repo` 和已登录的 GitHub CLI：

```sh
repo init -u https://github.com/PixelOS-AOSP/android_manifest.git -b 29f6010bcd2bd4742502ea7ccee763c64f02a3c1 -m default.xml
mkdir -p .repo/local_manifests
gh api 'repos/peiyuesheng666/android_device_OPPO_A5/contents/build-dependencies/pbam00.xml?ref=main' --jq .content | base64 -d > .repo/local_manifests/pbam00.xml
repo sync -c -j8
bash device/oppo/PBAM00/tools/build-rom.sh
```

本地 manifest 包含三份 A5 仓库和固定版本的 Proton Clang，不依赖本机绝对路径链接。
基础 ROM 的 QCOM / Lineage 组件由所选 ROM 的 manifest 提供。
构建生成 boot、vendor、system 和标准 OTA；
额外的 C17 联合策略检查与交付打包需要另行提供对应 C17 system 输入。
