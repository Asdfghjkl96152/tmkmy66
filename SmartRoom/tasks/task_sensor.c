/* task_sensor.c
 * 传感器采样任务示例（模板）
 * 将读取 SHT30 与 BH1750 并把结果通过队列/回调传递给其它任务
 */

#include <stdio.h>
#include "drivers/sht30.h"
#include "drivers/bh1750.h"

typedef struct {
    uint32_t ts;
    float temperature;
    float humidity;
    uint32_t lux;
} sample_t;

// TODO: 用你的 RTOS 替换以下队列发送函数原型
extern void sensor_send_sample(const sample_t *s);
extern uint32_t get_unix_time(void);

void task_sensor(void *arg) {
    (void)arg;
    sample_t s;
    while (1) {
        if (sht30_read(&s.temperature, &s.humidity) == 0) {
            if (bh1750_read_lux(&s.lux) != 0) {
                s.lux = 0;
            }
            s.ts = get_unix_time();
            // 发送到数据队列
            sensor_send_sample(&s);
            printf("Sensor: T=%.2fC H=%.2f%% LUX=%u\r\n", s.temperature, s.humidity, s.lux);
        } else {
            printf("SHT30 read error\r\n");
        }
        // 阻塞等待，例如 osDelay(5000)
        for (volatile int i = 0; i < 1000000; i++);
    }
}
