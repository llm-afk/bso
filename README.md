# BSO

## 使用demo
``` c
// 定义需要的时间序列数组
bso_item_t led_state_blink_quck[] = {{10, 0}, {10, 1}};
bso_item_t led_state_blink_slow[] = {{20, 0}, {20, 1}};

// 实现两个边沿的回调并注册拿到控制该unit的句柄，并设置初始的时间序列
void led1_rising_edge_cb(void){};
void led1_falling_edge_cb(void){};
bso_unit_handle_t led_1 = bso_register_unit(led1_rising_edge_cb, led1_falling_edge_cb, 0);
bso_unit_set_sequence_auto(led_1, led_state_blink_quck, 0);

// 在某处循环顺序执行状态判定设定序列和bso_loop
if() bso_unit_set_sequence_auto(led_1, led_state_blink_quck, 0);
else bso_unit_set_sequence_auto(led_1, led_state_blink_slow, 0);
bso_loop();
```
