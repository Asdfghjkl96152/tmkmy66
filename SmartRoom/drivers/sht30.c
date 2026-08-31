/* SHT30 驱动（简化版）
 * 工作流程：向传感器发送测量命令，等待后读取 6 字节（T[2] + CRC + RH[2] + CRC）
 * 注意：本实现为参考模板，需确认 I2C 总线实现与延时
 */

#include "sht30.h"
#include "hal/i2c.h"
#include <stdint.h>
#include <string.h>

#define SHT30_ADDR 0x44 // 7-bit

// CRC 校验（多项式 0x31）
static uint8_t sht30_crc8(const uint8_t *data, int len) {
    uint8_t crc = 0xFF;
    for (int i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            if (crc & 0x80) crc = (crc << 1) ^ 0x31;
            else crc <<= 1;
        }
    }
    return crc;
}

int sht30_init(void) {
    // SHT30 一般不需要额外初始化；可以添加复位命令
    return 0;
}

int sht30_read(float *temperature, float *humidity) {
    uint8_t cmd[2] = {0x2C, 0x06}; // 高精度测量，周期单次
    if (hal_i2c_write(SHT30_ADDR, cmd, 2) != 0) return -1;

    // 等待采样（约 15 ms），确保你的系统有延时函数
    // TODO: 使用 RTOS delay 或 HAL 延时
    for (volatile int i = 0; i < 500000; i++); // 简单阻塞延时示例

    uint8_t buf[6];
    if (hal_i2c_read(SHT30_ADDR, buf, 6) != 0) return -2;

    // CRC 校验
    if (sht30_crc8(buf, 2) != buf[2]) return -3;
    if (sht30_crc8(buf + 3, 2) != buf[5]) return -4;

    uint16_t rawT = (buf[0] << 8) | buf[1];
    uint16_t rawH = (buf[3] << 8) | buf[4];

    *temperature = -45.0f + 175.0f * (float)rawT / 65535.0f;
    *humidity = 100.0f * (float)rawH / 65535.0f;
    return 0;
}
