/* task_display.c
 * TFT 显示任务骨架（模板）
 * 注意：需要将具体的 TFT 驱动（ILI9341 / ST7735 等）接入
 */

#include <stdio.h>
#include "tasks/task_sensor.c"

// TODO: 用具体驱动替换下面接口
extern void tft_init(void);
extern void tft_clear(void);
extern void tft_draw_text(int x, int y, const char *text);

// TODO: 替换为从队列接收样本的实现
extern int sensor_receive_sample(sample_t *out, uint32_t timeout_ms);

void task_display(void *arg) {
    (void)arg;
    tft_init();
    tft_clear();
    sample_t s;
    while (1) {
        if (sensor_receive_sample(&s, 5000) == 0) {
            char buf[64];
            snprintf(buf, sizeof(buf), "T: %.2f C", s.temperature);
            tft_draw_text(10, 10, buf);
            snprintf(buf, sizeof(buf), "H: %.2f %%", s.humidity);
            tft_draw_text(10, 30, buf);
            snprintf(buf, sizeof(buf), "LUX: %u", s.lux);
            tft_draw_text(10, 50, buf);
        }
        // 刷新频率视需要调整
    }
}
