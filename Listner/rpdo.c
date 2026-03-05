#include "rpdo.h"
#include "canopen.h"
#include "object_dictionary.h"
#include <stdio.h>
#include <stdint.h>

uint32_t stored_cob_id = 0;
int stored_pdo_length = 0;

static uint32_t pdo_map_entry(uint16_t index, uint8_t sub, uint8_t len_bits) {
    return ((uint32_t)index << 16) | ((uint32_t)sub << 8) | (uint32_t)len_bits;
}

int configure_rpdo_interactive(int sock, uint8_t node_id, uint8_t pdo_number)
{
    if (pdo_number < 1 || pdo_number > 4) {
        printf("ERROR: RPDO number must be 1..4\n");
        return -1;
    }

    int ret;
    uint16_t index;
    uint8_t sub, len_bits, count = 0;
    const OD_Entry *od_entry;

    // Communication & Mapping parameter indices
    uint16_t comm_index    = 0x1400 + (pdo_number - 1);  // 0x1400, 0x1401, ...
    uint16_t mapping_index = 0x1600 + (pdo_number - 1);  // 0x1600, 0x1601, ...

    printf("=== Configuring RPDO%d for Node %u ===\n", pdo_number, node_id);

    // --- Step 1: Disable PDO by setting highest bit in COB-ID
    uint32_t cob_id_disable = 0x80000000 | (0x200 + (0x100 * (pdo_number - 1)) + node_id);
    ret = canopen_sdo_write_u32(sock, node_id, comm_index, 1, cob_id_disable);
    if (ret) return ret;

    // --- Step 2: Clear mapping (number of mapped objects = 0)
    ret = canopen_sdo_write_u8(sock, node_id, mapping_index, 0, 0x00);
    if (ret) return ret;

    while (count < 8) {
        printf("\nAdd PDO mapping entry #%d? (y/n): ", count + 1);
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


        stored_pdo_length += od_entry->data_size;
printf("Stored PDO length now: %d bytes\n", stored_pdo_length);
fflush(stdout);


        count++;
    }


//     stored_pdo_length += od_entry->data_size;
// printf("Stored PDO length now: %d bytes\n", stored_pdo_length);
// fflush(stdout);

    // --- Step 3: Write number of mapped objects
    ret = canopen_sdo_write_u8(sock, node_id, mapping_index, 0, count);
    if (ret) return ret;

    // --- Step 4: Enable PDO by writing valid COB-ID (without disable bit)
    uint32_t cob_id_enable = (0x200 + (0x100 * (pdo_number - 1)) + node_id);
    ret = canopen_sdo_write_u32(sock, node_id, comm_index, 1, cob_id_enable); 
    if (ret) return ret;

    stored_cob_id = cob_id_enable;
    printf("Stored COB-ID = 0x%X\n", stored_cob_id);




    // --- Write Transmission Type
    uint8_t transmission_type;
    printf("Enter transmission type (decimal): ");
    scanf("%hhu", &transmission_type);
    ret = canopen_sdo_write_u8(sock, node_id, comm_index, 2, transmission_type);
    if (ret) return ret;

    printf("RPDO%d configured successfully for node %u.\n", pdo_number, node_id);
    return 0;
}
