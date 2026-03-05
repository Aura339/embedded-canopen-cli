#include <stdio.h>
#include <pthread.h>
#include <signal.h>
#include "socketcan.h"
#include "ut.h"

#include "canopen.h"   // for canopen_nmt_decode, canopen_sdo_receive_and_decode, heartbeat_decode_state
#include "socketcan.h" // for struct can_frame
#include <linux/can.h>
#include "sdo_abort.h"
#include <string.h>
#include "nmt.h"
#include "heartbeat.h"



static pthread_t listener_thread;
static volatile int run_listener = 0;
static int listener_sock = -1;

extern void process_can_frame(const struct can_frame *frame); // define somewhere

// static void *listener_thread_func(void *arg) {
//     int sock = *(int *)arg;
//     struct can_frame frame;

//     while (run_listener) {
//         int ret = socketcan_receive_frame(sock, &frame);
//         if (ret > 0) {
//             process_can_frame(&frame);
//         }
//         // Optional sleep for CPU relief if needed
//     }
//     return NULL;
// }


static void *listener_thread_func(void *arg) {
    int sock = *(int *)arg;
    struct can_frame frame;

    printf("[Listener] Thread started\n");  // << Add here to confirm thread start

    while (run_listener) {
        // Debug before receive
        printf("[Listener] Waiting to receive CAN frame...\n");

        int ret = socketcan_receive_frame(sock, &frame);

        // if (ret > 0) {
        //     printf("[Listener] Frame received: ID=0x%X DLC=%d Data=", frame.can_id, frame.can_dlc);
        //     for (int i = 0; i < frame.can_dlc; i++) {
        //         printf("%02X ", frame.data[i]);
        //     }
        //     printf("\n");

        //     process_can_frame(&frame);
        // } else if (ret == 0) {
        //     printf("[Listener] No data received yet\n");
        // } else {
        //     perror("[Listener] socketcan_receive_frame error");
        // }

        // Optional: small sleep to avoid busy looping
        // usleep(1000);



        if (ret > 0) {
    uint32_t can_id = frame.can_id & CAN_SFF_MASK;

    // --- NMT Command (0x000) ---
    if (can_id == 0x000 && frame.can_dlc >= 2) {
        uint8_t cmd     = frame.data[0];
        uint8_t node_id = frame.data[1];
        printf("[Listener] NMT Command for Node %u: ", node_id);
        canopen_nmt_decode(cmd);
    }

    // --- Heartbeat (0x700 + NodeID) ---
    else if ((can_id & 0x780) == 0x700) {
        uint8_t node_id = can_id - 0x700;
        printf("[Listener] Heartbeat from Node %u: State=%s (0x%02X)\n",
               node_id,
               heartbeat_decode_state(frame.data[0]),
               frame.data[0]);
    }

    // --- SDO Response (0x580 + NodeID) ---
    else if ((can_id & 0x580) == 0x580) {
        printf("[Listener] SDO Response from Node %u:\n", can_id - 0x580);
        // Pass directly to your existing decode function
        // but adapt it to work with already-received frame
        if (frame.data[0] == 0x43 || frame.data[0] == 0x4B ||
            frame.data[0] == 0x4F || frame.data[0] == 0x41) {
            uint32_t value = 0;
            memcpy(&value, &frame.data[4], 4);
            printf("  SDO Read Response: 0x%X (%u)\n", value, value);
        }
        else if (frame.data[0] == 0x60) {
            printf("  SDO Write Acknowledged\n");
        }
        else if (frame.data[0] == 0x80) {
            uint32_t abort_code;
            memcpy(&abort_code, &frame.data[4], 4);
            printf("  SDO Abort: 0x%X\n", abort_code);
            print_sdo_abort(abort_code);
        }
    }

    // --- SDO Request (0x600 + NodeID) ---
    else if ((can_id & 0x600) == 0x600) {
        printf("[Listener] SDO Request to Node %u\n", can_id - 0x600);
        // You could optionally decode index/subindex here
    }

    // --- Default: raw CAN frame ---
    else {
        printf("[Listener] Raw CAN ID=0x%X DLC=%d Data=", can_id, frame.can_dlc);
        for (int i = 0; i < frame.can_dlc; i++) {
            printf("%02X ", frame.data[i]);
        }
        printf("\n");
    }
}







    }

    printf("[Listener] Thread exiting\n"); // << Add here to confirm thread exit
    return NULL;
}





// int listener_start(int sock) {
//     if (run_listener) return -1; // already running
//     run_listener = 1;
//     listener_sock = sock;
//     if (pthread_create(&listener_thread, NULL, listener_thread_func, &listener_sock) != 0) {
//         perror("pthread_create");
//         run_listener = 0;
//         return -1;
//     }
//     return 0;
// }


int listener_start(int sock) {
    if (run_listener) {
        printf("[Listener] Already running\n");
        return -1; // already running
    }
    run_listener = 1;
    listener_sock = sock;
    if (pthread_create(&listener_thread, NULL, listener_thread_func, &listener_sock) != 0) {
        perror("[Listener] pthread_create");
        run_listener = 0;
        return -1;
    }
    printf("[Listener] Thread started successfully\n"); // << Add here
    return 0;
}


void listener_stop(void) {
    if (!run_listener) return;
    run_listener = 0;
    pthread_join(listener_thread, NULL);
    printf("[Listener] Thread stopped\n");
}




// void listener_stop(void) {
//     if (!run_listener) return;
//     run_listener = 0;
//     pthread_join(listener_thread, NULL);
// }
