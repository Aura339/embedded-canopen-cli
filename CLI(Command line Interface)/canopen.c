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

// void canopen_sdo_write(int sock, uint8_t node_id, uint16_t index,
//                        uint8_t subindex, uint32_t value)
// {
//     struct can_frame frame;
//     memset(&frame, 0, sizeof(frame));

//     frame.can_id  = CANOPEN_COB_ID_SDO_TX(node_id);
//     frame.can_dlc = 8;
//     frame.data[0] = cmd_byte; // initiate SDO download (expedited, 4 bytes)
//     frame.data[1] = index & 0xFF;
//     frame.data[2] = index >> 8;
//     frame.data[3] = subindex;
//     frame.data[4] = value & 0xFF;
//     frame.data[5] = (value >> 8) & 0xFF;
//     frame.data[6] = (value >> 16) & 0xFF;
//     frame.data[7] = (value >> 24) & 0xFF;


//     // Pack the value bytes according to the data size
//     for (int i = 0; i < OD_Entry->data_size; i++) {
//         frame.data[4 + i] = (value >> (8 * i)) & 0xFF;
//     }

//     // Zero remaining unused bytes
//     for (int i = 4 + entry->data_size; i < 8; i++) {
//         frame.data[i] = 0;
//     }

//     socketcan_send_frame(sock, &frame);
// }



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
