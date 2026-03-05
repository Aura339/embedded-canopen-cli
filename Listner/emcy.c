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
        case 0x0000: printf("Error reset or no error [Category 0]\n"); break;
        case 0x1000: printf("Generic error [Category 0]\n"); break;
        case 0x1080: printf("No BTB/RTO (status not ready for operation) [Category 1]\n"); break;
        case 0x2330: printf("Error in ground connection [Category 1]\n"); break;
        case 0x2380: printf("Error in motor connection (phase fault) [Category 1]\n"); break;
        case 0x3100: printf("No mains/line-BTB [Category 1]\n"); break;
        case 0x3110: printf("Overvoltage in DC-bus/DC-link [Category 1]\n"); break;
        case 0x3120: printf("Undervoltage in DC-bus/DC-link [Category 1]\n"); break;
        case 0x3130: printf("Supply line phase missing (with PMODE=2) [Category 1]\n"); break;
        case 0x4110: printf("Ambient temperature too high [Category 1]\n"); break;
        case 0x4210: printf("Heat sink temperature too high [Category 1]\n"); break;
        case 0x4310: printf("Motor temperature too high [Category 1]\n"); break;
        case 0x5111: printf("Fault in ±15V auxiliary voltage [Category 1]\n"); break;
        case 0x5380: printf("Fault in A/D converter [Category 1]\n"); break;
        case 0x5400: printf("Fault in output stage [Category 1]\n"); break;
        case 0x5420: printf("Ballast (chopper) fault [Category 1]\n"); break;
        case 0x5441: printf("Operating error for AS-option [Category 1]\n"); break;
        case 0x5530: printf("Serial EEPROM fault [Category 1]\n"); break;
        case 0x6320: printf("Parameter error [Category 1]\n"); break;
        case 0x7111: printf("Braking error/fault [Category 1]\n"); break;
        case 0x7122: printf("Commutation error [Category 1]\n"); break;
        case 0x7181: printf("Could not enable servo amplifier [Category 1]\n"); break;
        case 0x7303: printf("Feedback device error [Category 1]\n"); break;
        case 0x7305: printf("Signal failure digital encoder input [Category 1]\n"); break;
        case 0x8182: printf("CAN bus off [Category 1]\n"); break;
        case 0x8331: printf("Torque fault [Category 1]\n"); break;
        case 0x8480: printf("Overspeed [Category 1]\n"); break;
        case 0x8611: printf("Lag/following error [Category 1]\n"); break;
        case 0x8681: printf("Invalid motion task number [Category 1]\n"); break;
        case 0xFF01: printf("Serious exception error [Category 1]\n"); break;
        case 0xFF02: printf("Error in PDO elements [Category 5]\n"); break;
        case 0xFF04: printf("Slot error [Category 5]\n"); break;
        case 0xFF05: printf("Handling error [Category 5]\n"); break;
        case 0xFF06: printf("Warning display as error [Category 5]\n"); break;
        case 0xFF07: printf("Homing error (drove onto HW limit switch) [Category 5]\n"); break;
        case 0xFF08: printf("Sercos error [Category 5]\n"); break;
        case 0xFF11: printf("Emergency timeout failure [Category 5]\n"); break;
        default:     printf("Unknown Error Code: 0x%04X [Category ?]\n", error_code); break;
    }
}
