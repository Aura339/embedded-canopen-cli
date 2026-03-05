#include "heartbeat.h"
#include <linux/can.h>
#include <unistd.h>
#include <stdio.h>
#include"nmt.h"

void heartbeat_send(int sock, uint8_t node_id) {
    struct can_frame frame;
    frame.can_id  = 0x700 + node_id;
    frame.can_dlc = 1;
    frame.data[0] = nmt_get_current_state();

    if (write(sock, &frame, sizeof(frame)) != sizeof(frame)) {
        perror("heartbeat_send");
    }
}
