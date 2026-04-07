#include "bso.h"

bso_t bso = {0};

/**
 * @brief 向bso中注册一个unit
 * @param rising_edge_cb 上升沿回调函数
 * @param falling_edge_cb 下降沿回调函数
 * @param idle_val 定义的空闲电平状态 0-低电平 1-高电平
 * @return 返回注册的unit句柄
 */
bso_unit_handle_t bso_register_unit(bso_edge_cb_t rising_edge_cb, bso_edge_cb_t falling_edge_cb, uint8_t idle_val)
{
    bso_unit_handle_t unit = &bso.units[bso.registered_unit_count];
    unit->rising_edge_cb = rising_edge_cb;
    unit->falling_edge_cb = falling_edge_cb;
    unit->idle_val = idle_val;
    unit->current_val = idle_val;
    unit->prev_val = idle_val;
    bso.registered_unit_count++;
    return unit;
}

/**
 * @brief 向指定unit单元写入新的sequence
 * @param unit 指定的unit句柄
 * @param sequence 新的sequence指针
 * @param sequence_len 新的sequence段数量
 */
void bso_unit_set_sequence(bso_unit_handle_t unit, const bso_item_t *sequence, uint16_t sequence_len)
{
    unit->sequence = sequence;
    unit->sequence_len = sequence_len;
    unit->item_index = 0;
    unit->remain_ticks = unit->sequence[0].len;
    unit->current_val = unit->idle_val;
    unit->prev_val = unit->idle_val;
}

/**
 * @brief BSO调度主循环
 * @note 
 * 1. 需要一个恒定的周期调用，决定了BSO的时间精度，周期越短，时间精度越高，但CPU占用也越大；周期越长，时间精度越低，但CPU占用也越小。一般100hz的调用频率可以满足大多数应用的需求。
 * 2. 检测电平变化：
 *    - 从0变1时触发上升沿回调 rising_edge_cb；
 *    - 从1变0时触发下降沿回调 falling_edge_cb；    
 * 3. 上层控制序列状态的部分和这个loop最好放在一个地方先后执行，可以避免共享变量的竞争问题。 
 */
void bso_loop(void)
{
    for(uint16_t unit_index = 0; unit_index < bso.registered_unit_count; unit_index++)
    {
        bso_unit_t *unit_temp = &bso.units[unit_index];

        unit_temp->current_val = unit_temp->sequence[unit_temp->item_index].value;
        if(unit_temp->current_val ^ unit_temp->prev_val)
        {
            switch((unit_temp->current_val << 1) | unit_temp->prev_val)
            {
                case 1: unit_temp->falling_edge_cb(); break;
                case 2: unit_temp->rising_edge_cb(); break;
            }
        }
        unit_temp->prev_val = unit_temp->current_val;
        if(!(--unit_temp->remain_ticks))
        {
            if(++unit_temp->item_index == unit_temp->sequence_len)
            {
                unit_temp->item_index = 0;
            }
            unit_temp->remain_ticks = unit_temp->sequence[unit_temp->item_index].len;
        }
    }
}