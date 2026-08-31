#ifndef SHT30_H
#define SHT30_H

#include <stdint.h>

int sht30_init(void);
// 返回 0 成功，非 0 失败
int sht30_read(float *temperature, float *humidity);

#endif // SHT30_H
