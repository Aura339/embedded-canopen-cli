#include <stdio.h>
#include <linux/can.h>

extern void print_menu(void);

void process_can_frame(const struct can_frame *frame) {
    // Simple print example:
    printf("\n[CAN RX] ID=0x%X DLC=%d Data=", frame->can_id, frame->can_dlc);
    for (int i = 0; i < frame->can_dlc; i++) {
        printf("%02X ", frame->data[i]);
    }
    printf("\n");
    print_menu(); // Optional: redraw menu prompt after printing response
}