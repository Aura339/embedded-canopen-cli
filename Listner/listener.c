// // #include <stdio.h>
// // #include <pthread.h>
// // #include <signal.h>
// // #include "socketcan.h"
// // #include "ut.h"

// // #include "canopen.h"   // for canopen_nmt_decode, canopen_sdo_receive_and_decode, heartbeat_decode_state
// // #include "socketcan.h" // for struct can_frame
// // #include <linux/can.h>
// // #include "sdo_abort.h"
// // #include <string.h>
// // #include "nmt.h"
// // #include "heartbeat.h"
// #include <stdlib.h>  // for strtol()
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <signal.h>
// #include <stdint.h>
// #include <unistd.h>
// #include <linux/can.h>
// #include "socketcan.h"
// #include "canopen.h"
// #include "emcy.h"
// #include "heartbeat.h"
// #include "nmt.h"
// #include "sdo_abort.h"


// static int running = 1;
// static int sock = -1;

// void sigint_handler(int sig) {
//     running = 0;
// }


// static void process_frame(const struct can_frame *frame) {
//     uint16_t cob_id = frame->can_id & CAN_SFF_MASK;
//     uint8_t node_id = cob_id & 0x7F;
// // 
//      if ((cob_id & 0x780) == 0x600) {
//         // SDO Request
//         canopen_sdo_decode(frame);
//         printf("\n");
//     }
// // 
//     else if ((cob_id & 0x780) == 0x580) {
//         // SDO Response
//         canopen_sdo_decode(frame);
//         printf("\n");
//     }
//     else if ((cob_id & 0x780) == 0x080) {
//         emcy_decode(frame);
//         printf("\n");
//     }
//     else if ((cob_id & 0x780) == 0x700) {
//         const char *state = heartbeat_decode_state(frame->data[0]);
//         printf("Heartbeat from node %u: %s\n", node_id, state);
//     }
//     else if (cob_id == 0x000 && frame->can_dlc >= 2) {
//         canopen_nmt_decode(frame->data[0]);
//     }
//     else {
//         printf("[Raw] ID: 0x%03X DLC: %d Data:", cob_id, frame->can_dlc);
//         for (int i = 0; i < frame->can_dlc; i++) {
//             printf(" %02X", frame->data[i]);
//         }
//         printf("\n");
//     }
// }
// // 

// // static void process_frame(const struct can_frame *frame) {
// //     uint16_t cob_id = frame->can_id & CAN_SFF_MASK;
// //     uint8_t node_id = cob_id & 0x7F;

// //     if ((cob_id & 0x780) == 0x600) {
// //         // SDO Request
// //         canopen_sdo_decode(frame);
// //         printf("\n");
// //     }
// //     else if ((cob_id & 0x780) == 0x580) {
// //         printf("you r inside ");
// //         // SDO Response
// //         canopen_sdo_decode(frame);
// //         // Extra CiA402 decoding for node 0x581
// //         // decode_cia402_object(cob_id, frame->data, frame->can_dlc);
// //         printf("\n");
// //     }
// //     else if ((cob_id & 0x780) == 0x080) {
// //         emcy_decode(frame);
// //         printf("\n");
// //     }
// //     else if ((cob_id & 0x780) == 0x700) {
// //         const char *state = heartbeat_decode_state(frame->data[0]);
// //         printf("Heartbeat from node %u: %s\n", node_id, state);
// //     }
// //     else if (cob_id == 0x000 && frame->can_dlc >= 2) {
// //         canopen_nmt_decode(frame->data[0]);
// //     }
// //     else {
// //         printf("[Raw] ID: 0x%03X DLC: %d Data:", cob_id, frame->can_dlc);
// //         for (int i = 0; i < frame->can_dlc; i++) {
// //             printf(" %02X", frame->data[i]);
// //         }
// //         printf("\n");
// //     }
// // }







// int main(int argc, char *argv[]) {
//     if (argc < 2) {
//         fprintf(stderr, "Usage: %s <can_interface> [filter_cobid_hex]\n", argv[0]);
//         return 1;
//     }

//     const char *ifname = argv[1];
//     int filter_cobid = -1;

//     if (argc >= 3) {
//         filter_cobid = (int)strtol(argv[2], NULL, 16);
//         printf("[Listener] Filtering for COB-ID: 0x%X\n", filter_cobid);
//     }

//     sock = socketcan_open(ifname);
//     if (sock < 0) {
//         fprintf(stderr, "Failed to open CAN interface %s\n", ifname);
//         return 1;
//     }

//     signal(SIGINT, sigint_handler);
//     printf("[Listener] Listening on %s... Press Ctrl+C to stop.\n", ifname);

//     struct can_frame frame;
//     while (running) {
//         if (socketcan_receive_frame(sock, &frame) > 0) {
//             if (filter_cobid < 0 || (frame.can_id & CAN_SFF_MASK) == filter_cobid) {
//                 process_frame(&frame);
//             }
//         }
//     }

//     socketcan_close(sock);
//     printf("[Listener] Exiting.\n");
//     return 0;
// }





#include <stdlib.h>  // for strtol()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <stdint.h>
#include <unistd.h>
#include <linux/can.h>
#include "socketcan.h"
#include "canopen.h"
#include "emcy.h"
#include "heartbeat.h"
#include "nmt.h"
#include "sdo_abort.h"


static int running = 1;
static int sock = -1;

void sigint_handler(int sig) {
    (void)sig;   // explicitly ignore unused parameter
    running = 0;
}

static void process_frame(const struct can_frame *frame) {
    uint16_t cob_id = frame->can_id & CAN_SFF_MASK;
    uint8_t node_id = cob_id & 0x7F;

    if ((cob_id & 0x780) == 0x600) {
        // SDO Request
        canopen_sdo_decode(frame);
        printf("\n");
    }
    else if ((cob_id & 0x780) == 0x580) {
        // SDO Response
        canopen_sdo_decode(frame);
        printf("\n");
    }
    else if ((cob_id & 0x780) == 0x080) {
        emcy_decode(frame);
        printf("\n");
    }
    else if ((cob_id & 0x780) == 0x700) {
        const char *state = heartbeat_decode_state(frame->data[0]);
        printf("Heartbeat from node %u: %s\n", node_id, state);
    }
    else if (cob_id == 0x000 && frame->can_dlc >= 2) {
        canopen_nmt_decode(frame->data[0]);
    }
    else {
        printf("[Raw] ID: 0x%03X DLC: %d Data:", cob_id, frame->can_dlc);
        for (int i = 0; i < frame->can_dlc; i++) {
            printf(" %02X", frame->data[i]);
        }
        printf("\n");
    }
}


int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <can_interface> [filter_cobid_hex]\n", argv[0]);
        return 1;
    }

    const char *ifname = argv[1];
    uint32_t filter_cobid = 0xFFFFFFFF;   // default: no filter

    if (argc >= 3) {
        filter_cobid = (uint32_t)strtoul(argv[2], NULL, 16);
        printf("[Listener] Filtering for COB-ID: 0x%X\n", filter_cobid);
    }

    sock = socketcan_open(ifname);
    if (sock < 0) {
        fprintf(stderr, "Failed to open CAN interface %s\n", ifname);
        return 1;
    }

    signal(SIGINT, sigint_handler);
    printf("[Listener] Listening on %s... Press Ctrl+C to stop.\n", ifname);

    struct can_frame frame;
    while (running) {
        if (socketcan_receive_frame(sock, &frame) > 0) {
            if (filter_cobid == 0xFFFFFFFF || (frame.can_id & CAN_SFF_MASK) == filter_cobid) {
                process_frame(&frame);
            }
        }
    }

    socketcan_close(sock);
    printf("[Listener] Exiting.\n");
    return 0;
}
