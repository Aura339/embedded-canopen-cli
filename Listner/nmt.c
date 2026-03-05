#include "nmt.h"
#include "socketcan.h"
#include <stdio.h>
#include <string.h>
#include <linux/can.h>
#include <stdint.h>

static uint8_t current_nmt_state = NMT_ENTER_PREOPERATIONAL;  // default

uint8_t nmt_get_current_state(void) {
    return current_nmt_state;
}

void nmt_set_current_state(uint8_t new_state) {
    current_nmt_state = new_state;
}


int canopen_nmt_send(int sock, uint8_t node_id, uint8_t cmd) {

     nmt_set_current_state(cmd);

    struct can_frame frame;
    frame.can_id  = 0x000;  // NMT uses CAN-ID 0x000
    frame.can_dlc = 2;
    frame.data[0] = cmd;
    frame.data[1] = node_id;

    if (socketcan_send_frame(sock, &frame) < 0) {
        perror("NMT send failed");
        return -1;
    }

    printf("NMT sent: cmd=0x%02X, node=%u\n", cmd, node_id);
    return 0;
}

void canopen_nmt_decode(uint8_t cmd) {

    nmt_set_current_state(cmd);
    
    switch (cmd) {
        case NMT_START_NODE:
            printf("NMT: Start Remote Node\n");
            break;
        case NMT_STOP_NODE:
            printf("NMT: Stop Remote Node\n");
            break;
        case NMT_ENTER_PREOPERATIONAL:
            printf("NMT: Enter Pre-Operational\n");
            break;
        case NMT_RESET_NODE:
            printf("NMT: Reset Node\n");
            break;
        case NMT_RESET_COMMUNICATION:
            printf("NMT: Reset Communication\n");
            break;
        default:
            printf("NMT: Unknown Command (0x%02X)\n", cmd);
    }
}
