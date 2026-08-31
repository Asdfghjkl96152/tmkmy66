#ifndef HAL_I2C_H
#define HAL_I2C_H

#include <stdint.h>

// 初始化 I2C 外设
int hal_i2c_init(void);

// 向 I2C 设备写数据（blocking）
// addr: 7-bit 地址
// reg: 指令或起始寄存器（若无可传 NULL）
int hal_i2c_write(uint8_t addr, const uint8_t *data, uint16_t len);

// 从 I2C 设备读取数据（blocking）
int hal_i2c_read(uint8_t addr, uint8_t *data, uint16_t len);

#endif // HAL_I2C_H
