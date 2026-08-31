/* BH1750 驱动（简化版）
 * 工作流程：发送单次高分辨率测量命令 0x20，等待采样（~120 ms），读取 2 字节结果
 */

#include "bh1750.h"
#include "hal/i2c.h"
#include <stdint.h>

#define BH1750_ADDR 0x23 // 或 0x5C（取决于 ADDR 引脚），常见为 0x23

int bh1750_init(void) {
    // 上电后可发送 power on / reset 指令
    uint8_t cmd = 0x01; // power on
    hal_i2c_write(BH1750_ADDR, &cmd, 1);
    cmd = 0x07; // reset
    hal_i2c_write(BH1750_ADDR, &cmd, 1);
    return 0;
}

int bh1750_read_lux(uint32_t *lux) {
    uint8_t cmd = 0x20; // 一次高分辨率模式
    if (hal_i2c_write(BH1750_ADDR, &cmd, 1) != 0) return -1;

    // 等待约 120 ms
    for (volatile int i = 0; i < 200000; i++);

    uint8_t buf[2];
    if (hal_i2c_read(BH1750_ADDR, buf, 2) != 0) return -2;
    uint16_t raw = (buf[0] << 8) | buf[1];
    // Convert to lux (per datasheet)
    *lux = (uint32_t)(raw / 1.2);
    return 0;
}
