# 智能室内环境助手 (Smart Room Assistant)

本目录包含项目的代码骨架与两个传感器驱动：SHT30（温湿度）与 BH1750（光照）。

目录结构：
- hal/         : 硬件抽象层（I2C 示例）
- drivers/     : 传感器驱动（sht30, bh1750）
- tasks/       : RTOS 任务骨架（sensor/control/display）
- main.c       : 程序入口与任务创建示例

说明：
- 这些代码为可移植模板，针对具体 MCU（如 STM32 / STV321431）需要补充低层 HAL 实现与 Keil 工程配置文件。
- 推荐将此分支合并到你的工程 BSP 后再编译；我可以根据你提供的 MCU/引脚进一步端口化代码。
