#include "rpdo.h"
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <linux/can.h>
#include <stdio.h>  
extern int stored_pdo_length;;

int send_pdo(int sock, uint32_t stored_cob_id, uint8_t *data, uint8_t len) {
    struct can_frame frame;
    if (len > 32) len = 32;

    frame.can_id = stored_cob_id;
    frame.can_dlc = stored_pdo_length;
    memcpy(frame.data, data, stored_pdo_length);

    int nbytes = write(sock, &frame, sizeof(frame));
    if (nbytes != sizeof(frame)) {
        perror("send_pdo write failed");
        return -1;
    }
    return 0;
}
