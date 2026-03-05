#define _POSIX_C_SOURCE 199309L

#include "heartbeat.h"
#include <linux/can.h>
#include <unistd.h>
#include <stdio.h>
#include <stdint.h>
#include <time.h>


const char* heartbeat_decode_state(uint8_t state) {
    switch (state) {
        case NMT_BOOTUP:          return "Bootup";
        case NMT_STOPPED:         return "Stopped";
        case NMT_OPERATIONAL:     return "Operational";
        case NMT_PRE_OPERATIONAL: return "Pre-Operational";
        default:                  return "Unknown";
    }
}

static uint64_t now_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ((uint64_t)ts.tv_sec * 1000) + (ts.tv_nsec / 1000000);
}

void heartbeat_consume(int sock, uint8_t node_id, int timeout_ms) {
    struct can_frame frame;
    uint64_t last_rx = now_ms();

    while (1) {
        int nbytes = read(sock, &frame, sizeof(frame));
        if (nbytes > 0) {
                if ((frame.can_id & 0x7FF) == (0x700u + (uint16_t)node_id) && frame.can_dlc >= 1)

            {
                uint8_t state = frame.data[0];
                printf("[HB] Node %u: State=0x%02X (%s)\n",
                       node_id, state, heartbeat_decode_state(state));
                last_rx = now_ms();
            }
        }

        if ((now_ms() - last_rx) > (uint64_t)timeout_ms) {
            printf("[ERROR] No heartbeat from node %u within %d ms!\n",
                   node_id, timeout_ms);
            last_rx = now_ms(); // prevent repeated spam
        }
    }
}
