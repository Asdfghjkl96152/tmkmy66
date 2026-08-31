/* task_control.c
 * 控制任务示例：根据采样数据触发风扇 / LED
 */

#include <stdio.h>
#include "tasks/task_sensor.c"

// TODO: 用具体的 GPIO / PWM API 实现下面函数
extern void fan_set(bool on);
extern void led_set(bool on);

// 阈值定义（可放入配置）
#define TEMP_HIGH 30.0f
#define TEMP_LOW  25.0f
#define LUX_NIGHT 50

// TODO: 替换为从队列接收样本的实现
extern int sensor_receive_sample(sample_t *out, uint32_t timeout_ms);

void task_control(void *arg) {
    (void)arg;
    sample_t s;
    while (1) {
        if (sensor_receive_sample(&s, 10000) == 0) {
            if (s.temperature > TEMP_HIGH) {
                fan_set(true);
                led_set(true);
            } else if (s.temperature < TEMP_LOW) {
                fan_set(false);
                led_set(false);
            }
            if (s.lux < LUX_NIGHT) {
                // 夜间模式：可以降低屏幕亮度等
            }
            printf("Control: T=%.2f, LUX=%u\r\n", s.temperature, s.lux);
        }
    }
}
