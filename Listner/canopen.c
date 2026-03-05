// canopen.c
#include "canopen.h"
#include "socketcan.h"
#include <linux/can.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include <poll.h>
#include "object_dictionary.h"
#include "sdo_abort.h"



#define CANOPEN_COB_ID_SDO_TX(node_id) (0x600 + (node_id))
#define CANOPEN_COB_ID_SDO_RX(node_id) (0x580 + (node_id))

void decode_60FF(uint32_t val) {
    // Look up the dictionary entry for 0x60FF:00
    const OD_Entry* entry = od_lookup_by_index(0x60FF, 0x00);
    if (!entry) {
        printf("TargetVelocity (0x60FF:00) not found in OD\n");
        return;
    }

    // Apply scaling
    double eng_value = val * entry->scale;
    printf("TargetVelocity: %u (raw) -> %.3f %s\n",
           val, eng_value, entry->unit ? entry->unit : "");
}

void decode_606C(uint32_t val, int size) {
    const OD_Entry* entry = od_lookup_by_index(0x606C, 0x00);
    if (!entry) return;

    double eng_value = val / entry->scale;
    printf("ActualVelocity: 0x%0*X (raw %u) -> %.3f %s\n",
           size*2, val, val, eng_value, entry->unit ? entry->unit : "");
}



// Status Word decoder
void decode_status_word(uint16_t sw) {
    printf("  Status Word bits:\n");
    if(sw & (1<<0)) printf("   - Ready to Switch On\n");
    if(sw & (1<<1)) printf("   - Switched On\n");
    if(sw & (1<<2)) printf("   - Operation Enabled\n");
    if(sw & (1<<3)) printf("   - Fault\n");
    if(sw & (1<<4)) printf("   - Voltage Enabled\n");
    if(sw & (1<<5)) printf("   - Quick Stop\n");
    if(sw & (1<<6)) printf("   - Switch On Disabled\n");
    if(sw & (1<<7)) printf("   - Warning\n");
    if(sw & (1<<10)) printf("   - Target Reached\n");
    if(sw & (1<<11)) printf("   - Internal Limit Active\n");
}

// Control Word decoder
void decode_control_word(uint16_t cw) {
    printf("  Control Word bits:\n");
    if(cw & (1<<0)) printf("   - Switch On\n");
    if(cw & (1<<1)) printf("   - Enable Voltage\n");
    if(cw & (1<<2)) printf("   - Quick Stop\n");
    if(cw & (1<<3)) printf("   - Enable Operation\n");
    if(cw & (1<<4)) printf("   - Fault Reset\n");
    if(cw & (1<<5)) printf("   - Halt\n");
}

// Mode of Operation decoder
void decode_mode_of_operation(uint8_t mode) {
    const char *mode_str;
    switch(mode) {
        case 0: mode_str = "No Mode"; break;
        case 1: mode_str = "Profile Position Mode"; break;
        case 3: mode_str = "Profile Velocity Mode"; break;
        case 4: mode_str = "Profile Torque Mode"; break;
        case 5: mode_str = "Homing Mode"; break;
        case 6: mode_str = "Interpolated Position Mode"; break;
        case 7: mode_str = "Cyclic Synchronous Position Mode"; break;
        case 8: mode_str = "Cyclic Synchronous Velocity Mode"; break;
        case 9: mode_str = "Cyclic Synchronous Torque Mode"; break;
        default: mode_str = "Unknown Mode"; break;
    }
    printf("  Mode: %s (%u)\n", mode_str, mode);
}



uint8_t sdo_command_byte(int data_size_bytes) {
    switch(data_size_bytes) {
        case 4: return 0x23; // 4 bytes expedited write
        case 3: return 0x27; // 3 bytes expedited write
        case 2: return 0x2B; // 2 bytes expedited write
        case 1: return 0x2F; // 1 byte expedited write
        default: return 0x20; // no expedited
    }
}




void canopen_sdo_read(int sock, uint8_t node_id, uint16_t index, uint8_t subindex) {

    printf("SDO Read request sent. Waiting for response...\n");

    struct can_frame frame;
    frame.can_id = CANOPEN_COB_ID_SDO_TX(node_id);
    frame.can_dlc = 8;
    frame.data[0] = 0x40; // Initiate SDO upload
    frame.data[1] = index & 0xFF;
    frame.data[2] = index >> 8;
    frame.data[3] = subindex;
    memset(&frame.data[4], 0, 4);

    socketcan_send_frame(sock, &frame);
}


void canopen_sdo_write(int sock, uint8_t node_id, uint16_t index,
                       uint8_t subindex, uint32_t value)
{


    const OD_Entry *entry = od_lookup_by_index(index, subindex);
    if (!entry) {
        printf("Error: Object dictionary entry not found for index 0x%04X subindex 0x%02X\n",
               index, subindex);
        return;
    }

    uint8_t cmd_byte = sdo_command_byte(entry->data_size);

    struct can_frame frame;
    memset(&frame, 0, sizeof(frame));

    frame.can_id  = CANOPEN_COB_ID_SDO_TX(node_id);
    frame.can_dlc = 8;
    frame.data[0] = cmd_byte;
    frame.data[1] = index & 0xFF;
    frame.data[2] = index >> 8;
    frame.data[3] = subindex;

    // Pack the value bytes according to the data size
    for (int i = 0; i < entry->data_size; i++) {
        frame.data[4 + i] = (value >> (8 * i)) & 0xFF;
    }

    // Zero remaining unused bytes
    for (int i = 4 + entry->data_size; i < 8; i++) {
        frame.data[i] = 0;
    }

    printf("Sending SDO write: index=0x%04X subindex=0x%02X data_size=%u cmd=0x%02X\n",
       index, subindex, entry->data_size, cmd_byte);


    socketcan_send_frame(sock, &frame);

    //return 0;
}





void canopen_sdo_receive_and_decode(int sock) {
    struct can_frame frame;
    if (socketcan_receive_frame(sock, &frame) < 0)
        return;

    if (frame.data[0] == 0x43 || frame.data[0] == 0x4B ||
        frame.data[0] == 0x4F || frame.data[0] == 0x41) {
        uint32_t value = 0;
        memcpy(&value, &frame.data[4], 4);
        printf("SDO Read Response: 0x%X (%u)\n", value, value);
    }
    else if (frame.data[0] == 0x40) {
        // Upload request
        uint16_t index = frame.data[1] | (frame.data[2] << 8);
        uint8_t subindex = frame.data[3];

        printf("SDO Read Request → Object 0x%04X:%02X\n", index, subindex);
    }


    else if (frame.data[0] == 0x60) {
        printf("SDO Write Acknowledged\n");
    }
    else if (frame.data[0] == 0x80) {
        uint32_t abort_code;
        memcpy(&abort_code, &frame.data[4], 4);
        printf("SDO Abort: 0x%X\n", abort_code);
        print_sdo_abort(abort_code);


        }
}






int canopen_sdo_write_raw(int sock, uint8_t node_id, uint16_t index, uint8_t subindex,
                         const uint8_t *data, uint8_t size) {
    if (size > 4) {
        printf("Error: Expedited SDO write supports max 4 bytes\n");
        return -1;
    }

    uint8_t cmd_byte = sdo_command_byte(size);
    struct can_frame frame;
    memset(&frame, 0, sizeof(frame));

    frame.can_id = CANOPEN_COB_ID_SDO_TX(node_id);
    frame.can_dlc = 8;
    frame.data[0] = cmd_byte;
    frame.data[1] = index & 0xFF;
    frame.data[2] = index >> 8;
    frame.data[3] = subindex;

    for (int i = 0; i < size; i++) {
        frame.data[4 + i] = data[i];
    }
    // Zero remaining bytes
    for (int i = 4 + size; i < 8; i++) {
        frame.data[i] = 0;
    }

    return socketcan_send_frame(sock, &frame);
}

int canopen_sdo_write_u8(int sock, uint8_t node_id, uint16_t index, uint8_t subindex, uint8_t value) {
    return canopen_sdo_write_raw(sock, node_id, index, subindex, &value, 1);
}

int canopen_sdo_write_u32(int sock, uint8_t node_id, uint16_t index, uint8_t subindex, uint32_t value) {
    uint8_t data[4];
    data[0] = value & 0xFF;
    data[1] = (value >> 8) & 0xFF;
    data[2] = (value >> 16) & 0xFF;
    data[3] = (value >> 24) & 0xFF;
    return canopen_sdo_write_raw(sock, node_id, index, subindex, data, 4);
}


int canopen_sdo_write_u16(int sock, uint8_t node_id, uint16_t index, uint8_t subindex, uint16_t value) {
    uint8_t data[2];
    data[0] = value & 0xFF;
    data[1] = (value >> 8) & 0xFF;
    return canopen_sdo_write_raw(sock, node_id, index, subindex, data, 2);
}


    // ------------------------
    // SDO DECODE
//     // ------------------------

// void canopen_sdo_decode(const struct can_frame *frame) {
//     if (frame->can_dlc < 4) {
//         printf("[SDO] Invalid frame (dlc=%d)\n", frame->can_dlc);
//         return;
//     }

//     uint8_t  command  = frame->data[0];
//     uint16_t index    = frame->data[1] | (frame->data[2] << 8);
//     uint8_t  subindex = frame->data[3];

//     printf("[SDO] Response: cmd=0x%02X index=0x%04X sub=0x%02X\n",
//            command, index, subindex);

//            uint32_t value = frame->data[4] |
//                  (frame->data[5] << 8) |
//                  (frame->data[6] << 16) |
//                  (frame->data[7] << 24);

// printf("Raw value: %u (decimal) = 0x%X (hexadecimal)\n", value, value);


//     // ------------------------
//     // SDO Abort
//     // ------------------------
//     if (command == 0x80) {
//         uint32_t code = frame->data[4] |
//                         (frame->data[5] << 8) |
//                         (frame->data[6] << 16) |
//                         (frame->data[7] << 24);
//         printf("  -> Abort code: 0x%08X\n", code);
//         print_sdo_abort(code);
//         return;
//     }

//     // ------------------------
//     // SDO Write Acknowledge
//     // ------------------------
//     if (command == 0x60) {
//         printf("  -> Write Acknowledged for 0x%04X:%02X\n", index, subindex);
//         return;
//     }

//  // ------------------------
// // SDO Upload Response (Read)
// // ------------------------
// if (command == 0x43 || command == 0x4B ||
//     command == 0x4F || command == 0x41) 
// {
//     uint32_t value = 0;

//     // Determine size from command or OD entry
//     int size = 4; // default
//     if (command == 0x4F) size = 1; // expedited, 1 byte
//     if (command == 0x4B) size = 2; // expedited, 2 bytes
//     if (command == 0x43) size = 4; // expedited, 4 bytes

//     memcpy(&value, &frame->data[4], size); // little endian

//     const OD_Entry *entry = od_lookup_by_index(index, subindex);

//     if (entry) {
//         double eng_value = value / entry->scale;
//         if (entry->unit)
//             printf("  -> %s (0x%04X:%02X) = %.2f %s\n",
//                    entry->name, index, subindex, eng_value, entry->unit);
                   
//         else
//             printf("  -> %s (0x%04X:%02X) = %u\n",
//                    entry->name, index, subindex, value);
//     } else {
//         printf("  -> Unknown Object (0x%04X:%02X) = 0x%X (%u)\n",
//                index, subindex, value, value);
//     }

//     // Call specialized decoders with correct casting
//     switch(index) {
//         case 0x6041: decode_status_word((uint16_t)value); break;
//         case 0x6040: decode_control_word((uint16_t)value); break;
//         case 0x6060: decode_mode_of_operation((uint8_t)value); break;
//         case 0x6061: decode_mode_of_operation((uint8_t)value); break;
//         case 0x60FF: decode_60FF(value); break;
//         case 0x606C: decode_606C(value); break;
//         default: break;
//     }
//     return;
// }

//     // ------------------------
//     // SDO Upload Request (Read Request, 0x40)
//     // ------------------------
//     if (command == 0x40) {
//         printf("  -> Upload Read Request for 0x%04X:%02X\n", index, subindex);
//         return;
//     }

//     // ------------------------
//     // SDO Download Request (Write)
//     // ------------------------
//     if (command == 0x2F || command == 0x2B || command == 0x23) {
//         uint32_t value = frame->data[4] |
//                          (frame->data[5] << 8) |
//                          (frame->data[6] << 16) |
//                          (frame->data[7] << 24);

//         int size = (command == 0x2F) ? 1 :
//                    (command == 0x2B) ? 2 : 4;

//         const OD_Entry *entry = od_lookup_by_index(index, subindex);

//         if (entry) {
//             double eng_value = value * entry->scale;
//             if (entry->unit && 1)
//                 printf("  -> Write Request (%d bytes): %s (0x%04X:%02X) = %.2f %s\n",
//                        size, entry->name, index, subindex, eng_value, entry->unit);
//             else
//                 printf("  -> Write Request (%d bytes): %s (0x%04X:%02X) = %u\n",
//                        size, entry->name, index, subindex, value);
//         } else {
//             printf("  -> Write Request (%d bytes): Unknown Object (0x%04X:%02X) = 0x%X (%u)\n",
//                    size, index, subindex, value, value);
//         }
//        // Call specialized decoders with correct casting
//     switch(index) {
//         case 0x6041: decode_status_word((uint16_t)value); break;
//         case 0x6040: decode_control_word((uint16_t)value); break;
//         case 0x6060: decode_mode_of_operation((uint8_t)value); break;
//         case 0x6061: decode_mode_of_operation((uint8_t)value); break;
//         case 0x60FF: decode_60FF(value); break;
//         case 0x606C: decode_606C(value); break;
//         default: break;
//     }
//     return;
// }


//     // ------------------------
//     // Fallback
//     // ------------------------
//     printf("  -> Unhandled SDO command 0x%02X (Index: 0x%04X, Sub: 0x%02X, Data:",
//            command, index, subindex);
//     for (int i = 4; i < frame->can_dlc; i++) {
//         printf(" %02X", frame->data[i]);
//     }
//     printf(")\n");
// }



void canopen_sdo_decode(const struct can_frame *frame) {
    if (frame->can_dlc < 4) {
        printf("[SDO] Invalid frame (dlc=%d)\n", frame->can_dlc);
        return;
    }

    uint8_t  command  = frame->data[0];
    uint16_t index    = frame->data[1] | (frame->data[2] << 8);
    uint8_t  subindex = frame->data[3];

    printf("[SDO] Response: cmd=0x%02X index=0x%04X sub=0x%02X\n",
           command, index, subindex);

    // ------------------------
    // SDO Abort
    // ------------------------
    if (command == 0x80) {
        uint32_t code = frame->data[4] |
                        (frame->data[5] << 8) |
                        (frame->data[6] << 16) |
                        (frame->data[7] << 24);
        printf("  -> Abort code: 0x%08X\n", code);
        print_sdo_abort(code);
        return;
    }

    // ------------------------
    // SDO Write Acknowledge
    // ------------------------
    if (command == 0x60) {
        printf("  -> Write Acknowledged for 0x%04X:%02X\n", index, subindex);
        return;
    }

    // ------------------------
    // SDO Upload Response (Read)
    // ------------------------
if (command == 0x43 || command == 0x4B || command == 0x4F || command == 0x41) 
{
    int size = 4; // default
    if (command == 0x4F) size = 1;
    if (command == 0x4B) size = 2;
    if (command == 0x43) size = 4;

    uint32_t raw_value = 0;
    for (int i = 0; i < size; i++) {
        raw_value |= ((uint32_t)frame->data[4 + i]) << (8 * i);
    }

    const OD_Entry *entry = od_lookup_by_index(index, subindex);
    if (entry) {
        double eng_value = raw_value / entry->scale; // divide by scaling factor
        printf("  -> Raw value: 0x%0*X (decimal %u)\n", size*2, raw_value, raw_value);
        printf("  -> %s (0x%04X:%02X) = %.3f %s\n",
               entry->name, index, subindex, eng_value, entry->unit ? entry->unit : "");
    }

    // Call specialized decoders with correct size
    switch(index) {
        case 0x606C: decode_606C(raw_value, size); break; // pass size!
       // case 0x60FF: decode_60FF(raw_value, size); break;
        default: break;
    }
    return;
}


    // ------------------------
    // SDO Upload Request (Read Request, 0x40)
    // ------------------------
    if (command == 0x40) {
        printf("  -> Upload Read Request for 0x%04X:%02X\n", index, subindex);
        return;
    }

    // ------------------------
    // SDO Download Request (Write)
    // ------------------------
    if (command == 0x2F || command == 0x2B || command == 0x23) {
        int size = (command == 0x2F) ? 1 :
                   (command == 0x2B) ? 2 : 4;

        uint32_t value = 0;
        for (int i = 0; i < size; i++) {
            value |= frame->data[4 + i] << (8 * i);
        }

        const OD_Entry *entry = od_lookup_by_index(index, subindex);
        if (entry) {
            double eng_value = value;
            if (entry->scale != 1.0) {
                eng_value = value / entry->scale;
            }

            if (entry->unit)
                printf("  -> Write Request (%d bytes): %s (0x%04X:%02X) = %.3f %s\n",
                       size, entry->name, index, subindex, eng_value, entry->unit);
            else
                printf("  -> Write Request (%d bytes): %s (0x%04X:%02X) = %.0f\n",
                       size, entry->name, index, subindex, eng_value);
        } else {
            printf("  -> Write Request (%d bytes): Unknown Object (0x%04X:%02X) = %u\n",
                   size, index, subindex, value);
        }

        // Call specialized decoders
        switch (index) {
            case 0x6041: decode_status_word((uint16_t)value); break;
            case 0x6040: decode_control_word((uint16_t)value); break;
            case 0x6060: decode_mode_of_operation((uint8_t)value); break;
            case 0x6061: decode_mode_of_operation((uint8_t)value); break;
            // case 0x60FF: decode_60FF(value); break;
            // case 0x606C: decode_606C(value); break;
            default: break;
        }
        return;
    }

    // ------------------------
    // Fallback
    // ------------------------
    printf("  -> Unhandled SDO command 0x%02X (Index: 0x%04X, Sub: 0x%02X, Data:",
           command, index, subindex);
    for (int i = 4; i < frame->can_dlc; i++) {
        printf(" %02X", frame->data[i]);
    }
    printf(")\n");
}
