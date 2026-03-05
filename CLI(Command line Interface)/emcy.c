#include <stdio.h>
#include <stdint.h>
#include <linux/can.h>
#include "emcy.h"

void emcy_decode(const struct can_frame *frame) {
    uint16_t error_code = frame->data[0] | (frame->data[1] << 8);
    uint8_t  error_reg  = frame->data[2];

    printf("\n=== EMCY Message Detected ===\n");
    printf("Node ID: %u\n", frame->can_id & 0x7F);
    printf("Error Code: 0x%04X\n", error_code);
    printf("Error Register: 0x%02X\n", error_reg);

    printf("Manufacturer Specific Data: ");
    for (int i = 3; i < 8; i++) {
        printf("%02X ", frame->data[i]);
    }
    printf("\n");

    switch (error_code) {
        case 0x1000: printf("Generic Error\n"); break;
        case 0x2310: printf("Overcurrent Error\n"); break;
        case 0x3210: printf("Overvoltage Error\n"); break;
        case 0x3220: printf("Undervoltage Error\n"); break;
        case 0x5000: printf("Device Hardware Error\n"); break;
        default:     printf("Unknown Error Code\n"); break;
    }
}
