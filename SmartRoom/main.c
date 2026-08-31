/* main.c
 * 智能室内环境助手 - 程序入口与任务创建示例
 * 注意：本文件为模板，需根据实际 RTOS（LiteOS/Keil RTX/CMSIS-RTOS2）适配 API
 */

#include <stdint.h>
#include <stdio.h>
#include "hal/i2c.h"
#include "drivers/sht30.h"
#include "drivers/bh1750.h"

// RTOS 原语占位：根据你的 RTOS 替换下面函数（osKernelStart 等）
extern void osKernelInit(void);
extern void osKernelStart(void);
extern void create_tasks(void);

int main(void) {
    // 硬件初始化
    SystemInit(); // 若使用 CMSIS
    hal_i2c_init();

    // 初始化传感器驱动（可选）
    sht30_init();
    bh1750_init();

    // RTOS 初始化与任务创建
    osKernelInit();
    create_tasks();
    osKernelStart();

    while (1) {
        // 应该不会到达这里
    }
    return 0;
}
