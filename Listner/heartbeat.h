#ifndef HEARTBEAT_H
#define HEARTBEAT_H

#include <stdint.h>

enum CANopenState {
    NMT_BOOTUP        = 0x00,
    NMT_STOPPED       = 0x04,
    NMT_OPERATIONAL   = 0x05,
    NMT_PRE_OPERATIONAL = 0x7F
};

// Returns decoded string for state
const char* heartbeat_decode_state(uint8_t state);

// Sends a heartbeat frame on an existing CAN socket
void heartbeat_send(int sock, uint8_t node_id);

// Monitors heartbeat frames for one node
void heartbeat_consume(int sock, uint8_t node_id, int timeout_ms);

#endif
