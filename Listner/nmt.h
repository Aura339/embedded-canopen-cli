#ifndef NMT_H
#define NMT_H

#include <stdint.h>

// ====================
// NMT Command Specifiers
// ====================
#define NMT_START_NODE           0x01
#define NMT_STOP_NODE            0x02
#define NMT_ENTER_PREOPERATIONAL 0x80
#define NMT_RESET_NODE           0x81
#define NMT_RESET_COMMUNICATION  0x82

// NMT Functions
int canopen_nmt_send(int sock, uint8_t node_id, uint8_t cmd);
void canopen_nmt_decode(uint8_t cmd);


uint8_t nmt_get_current_state(void);
void nmt_set_current_state(uint8_t new_state);

#endif


