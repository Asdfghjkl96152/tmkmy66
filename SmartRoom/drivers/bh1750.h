#ifndef BH1750_H
#define BH1750_H

#include <stdint.h>

int bh1750_init(void);
int bh1750_read_lux(uint32_t *lux);

#endif // BH1750_H
