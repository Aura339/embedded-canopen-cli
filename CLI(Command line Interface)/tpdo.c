#include "tpdo.h"
#include "canopen.h"
#include "object_dictionary.h"
#include <stdio.h>
#include <stdint.h>

static uint32_t pdo_map_entry(uint16_t index, uint8_t sub, uint8_t len_bits) {
    return ((uint32_t)index << 16) | ((uint32_t)sub << 8) | (uint32_t)len_bits;
}

int configure_tpdo_interactive(int sock, uint8_t node_id, uint8_t pdo_number)
{
    if (pdo_number < 1 || pdo_number > 4) {
        printf("ERROR: TPDO number must be 1..4\n");
        return -1;
    }

    int ret;
    uint16_t index;
    uint8_t sub, len_bits, count = 0;
    const OD_Entry *od_entry;

    // Communication and Mapping parameter indices
    uint16_t comm_index    = 0x1800 + (pdo_number - 1);
    uint16_t mapping_index = 0x1A00 + (pdo_number - 1);

    printf("=== Configuring TPDO%d for Node %u ===\n", pdo_number, node_id);

    // --- Step 1: Disable PDO by setting highest bit in COB-ID
    uint32_t cob_id_disable = 0x80000000 | (0x180 + (0x100 * (pdo_number - 1)) + node_id);
    ret = canopen_sdo_write_u32(sock, node_id, comm_index, 1, cob_id_disable);
    if (ret) return ret;

    // --- Step 2: Clear mapping (number of mapped objects = 0)
    ret = canopen_sdo_write_u8(sock, node_id, mapping_index, 0, 0x00);
    if (ret) return ret;

    while (count < 8) {
        printf("\nAdd TPDO mapping entry #%d? (y/n): ", count + 1);
        char ans;
        scanf(" %c", &ans);
        if (ans != 'y' && ans != 'Y') break;

        // --- Ask for index
        printf("Enter object index (hex): 0x");
        scanf("%hx", &index);

        od_entry = od_lookup(index);
        if (!od_entry) {
            printf("WARNING: Index 0x%04X not found in Object Dictionary. Skipping.\n", index);
            continue;
        }

        // --- Ask for subindex only if multiple available
        if (od_entry->sub_count == 1) {
            sub = 0x00; // default subindex
            printf("Auto-using subindex 0x%02X for %s\n", sub, od_entry->name);
        } else {
            printf("Enter subindex (hex): 0x");
            scanf("%hhx", &sub);
        }

        // --- Check if PDO mappable
        if (!od_entry->pdo_mappable) {
            printf("WARNING: Object 0x%04X:%02X is not marked as PDO mappable!\n", index, sub);
        }

        // --- Get bit length of data
        len_bits = od_entry->data_size * 8;
        if (len_bits == 0) {
            printf("ERROR: Could not get bit length for 0x%04X:%02X. Skipping.\n", index, sub);
            continue;
        }

        // --- Write mapping entry
        uint32_t map_val = pdo_map_entry(index, sub, len_bits);
        ret = canopen_sdo_write_u32(sock, node_id, mapping_index, count + 1, map_val);
        if (ret) return ret;

        count++;
    }

    // --- Step 3: Write number of mapped objects
    ret = canopen_sdo_write_u8(sock, node_id, mapping_index, 0, count);
    if (ret) return ret;

    // --- Step 4: Enable PDO by writing valid COB-ID (without disable bit)
    uint32_t cob_id_enable = (0x180 + (0x100 * (pdo_number - 1)) + node_id);
    ret = canopen_sdo_write_u32(sock, node_id, comm_index, 1, cob_id_enable);
    if (ret) return ret;

    // --- Write Transmission Type
    uint8_t transmission_type;
    printf("Enter transmission type (decimal): ");
    scanf("%hhu", &transmission_type);
    ret = canopen_sdo_write_u8(sock, node_id, comm_index, 2, transmission_type);
    if (ret) return ret;


    // Set Inhibit Time
    uint16_t inhibit_time;
    printf("Enter inhibit time (in 10ms units, 0 = disabled): ");
    scanf("%hu", &inhibit_time);
    ret = canopen_sdo_write_u16(sock, node_id, comm_index, 3, inhibit_time);
    if (ret) return ret;

    // Set Event Timer
    uint16_t event_timer;
    printf("Enter event timer (in 10ms units, 0 = disabled): ");
    scanf("%hu", &event_timer);
    ret = canopen_sdo_write_u16(sock, node_id, comm_index, 5, event_timer);
    if (ret) return ret;




    printf("TPDO%d configured successfully for node %u.\n", pdo_number, node_id);
    return 0;
}
