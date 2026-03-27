#ifndef BSO_H
#define BSO_H

#include <stdint.h>

#define BSO_UNIT_NUM 1

typedef void (*bso_edge_cb_t)(void);

typedef struct{
    uint16_t len;
    uint8_t value;
}bso_item_t;

typedef struct{
    const bso_item_t *sequence; 
    uint16_t sequence_len; 
    uint16_t item_index;
    uint16_t remain_ticks;
    uint8_t current_val;
    uint8_t prev_val;
    uint8_t idle_val;
    bso_edge_cb_t rising_edge_cb;
    bso_edge_cb_t falling_edge_cb;
}bso_unit_t;

typedef struct{
    bso_unit_t units[BSO_UNIT_NUM];
    uint8_t registered_unit_count;
}bso_t;

extern bso_t bso;
bso_unit_t *bso_register_unit(bso_edge_cb_t rising_edge_cb, bso_edge_cb_t falling_edge_cb, uint8_t idle_val);
void bso_unit_set_sequence(bso_unit_t *unit, const bso_item_t *sequence, uint16_t sequence_len);
void bso_loop(void);

#endif
