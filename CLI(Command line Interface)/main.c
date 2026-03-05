#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "socketcan.h"
#include "canopen.h"
#include "nmt.h"
#include "heartbeat.h"
#include "rpdo.h"
#include "tpdo.h"
#include "object_dictionary.h" 

#include "ut.h"


void print_menu() {
    printf("\n=== CANopen CLI Tool ===\n");
    printf("1. Send SDO Read\n");
    printf("2. Send SDO Write\n");
    printf("3. send nmt \n");
    printf("4. send hb_producer \n");
    printf("5. send hb_consumer \n");
    printf("6. rx_pdo (from master to slave)\n");
    printf("7. tx_pdo (from slave to master)\n");
    printf("8, send pdo\n");
    printf("0. Exit\n");
    printf("Select option: ");
}



int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <can_interface>\n", argv[0]);
        return 1;
    }

    const char *ifname = argv[1];
    int sock = socketcan_open(ifname);
    if (sock < 0) {
        fprintf(stderr, "Failed to open CAN interface %s\n", ifname);
        return 1;
    }
////
    //  if (listener_start(sock) != 0) {
    //  fprintf(stderr, "Failed to start listener\n");
    //  socketcan_close(sock);
    //  return 1;
    // }

///

    int choice;
    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid input.\n");
            break;
        }

        switch (choice) {
            // case 1: {
            //     uint8_t node_id;
            //     uint16_t index;
            //     uint8_t subindex;

            //     printf("Node ID: ");
            //     scanf("%hhu", &node_id);
            //     printf("Index (hex): 0x");
            //     scanf("%hx", &index);
            //     printf("Subindex (hex): 0x");
            //     scanf("%hhx", &subindex);

            //     canopen_sdo_read(sock, node_id, index, subindex);
            //     canopen_sdo_receive_and_decode(sock);
            //     break;
                        // }

          case 1: {
                uint8_t node_id;
                char input[64];
                uint16_t index;
                uint8_t subindex;
                        
                printf("Node ID: ");
                scanf("%hhu", &node_id);
                        
                printf("Enter object name or index (e.g. Statusword or 0x6041): ");
                scanf("%s", input);
                        
                // First try lookup by name
                const OD_Entry *entry = od_lookup_by_name(input);
                if (entry) {
                    index = entry->index;
                    subindex = entry->subindex;
                
                    // Auto-fill if subindex is wildcard or if there's only one in OD
                    if (subindex == 0xFF) {
                        const OD_Entry *only = od_lookup_by_index(index, 0x00);
                        if (only) {
                            subindex = only->subindex;
                            printf("Auto-filled subindex: %02X\n", subindex);
                        }
                    }
                
                    printf("Found in OD: %s → 0x%04X:%02X\n", entry->name, index, subindex);
                } else {
                    // Not found by name → treat as index
                    sscanf(input, "%hx", &index);
                
                    const OD_Entry *by_index = od_lookup_by_index(index, 0x00);
                    if (by_index) {
                        // Check if multiple subindexes exist for this index
                        int count = 0;
                        const OD_Entry *first_match = NULL;
                        for (int i = 0; i < object_dictionary_size; i++) {
                            if (object_dictionary[i].index == index) {
                                count++;
                                if (!first_match)
                                    first_match = &object_dictionary[i];
                            }
                        }
                    
                        if (count == 1) {
                            subindex = first_match->subindex;
                            printf("Auto-filled subindex: %02X (%s)\n", subindex, first_match->name);
                        } else {
                            printf("Subindex (hex): 0x");
                            scanf("%hhx", &subindex);
                        }
                    } else {
                        printf("Subindex (hex): 0x");
                        scanf("%hhx", &subindex);
                    }
                }
            
                canopen_sdo_read(sock, node_id, index, subindex);
                //canopen_sdo_receive_and_decode(sock);
                break;
            }
            
     case 2: {
        uint8_t node_id;
        char input[64];
        uint16_t index;
        uint8_t subindex;
        uint32_t raw_value;

        printf("Node ID: ");
        scanf("%hhu", &node_id);

        printf("Enter object name or index (e.g. Controlword or 0x6040): ");
        scanf("%s", input);

        const OD_Entry *entry = od_lookup_by_name(input);
        if (entry) {
            index = entry->index;
            subindex = entry->subindex;

            // Handle auto-fill if subindex is placeholder
            if (subindex == 0xFF) {
                const OD_Entry *only = od_lookup_by_index(index, 0x00);
                if (only) {
                    subindex = only->subindex;
                    printf("Auto-filled subindex: %02X\n", subindex);
                }
            }

            printf("Found in OD: %s → 0x%04X:%02X\n", entry->name, index, subindex);

            if (entry->unit && entry->unit[0] != '\0') {
                // Engineering input (e.g. rpm, Nm)
                double eng_value;
                printf("Enter %s value (%s): ", entry->name, entry->unit);
                scanf("%lf", &eng_value);

                raw_value = od_convert_to_raw(entry, eng_value);
                printf("Converted: %.2f %s -> %u (dec) -> 0x%X (hex raw)\n",
                       eng_value, entry->unit, raw_value, raw_value);
            } else {
                // Raw value input (hex or decimal)
                char format;
                printf("Enter value format (d=decimal, h=hex): ");
                scanf(" %c", &format);

                if (format == 'd') {
                    printf("Decimal value: ");
                    scanf("%u", &raw_value);
                } else {
                    printf("Hex value (e.g. 0x1234): ");
                    scanf("%x", &raw_value);
                }
            }

            canopen_sdo_write(sock, node_id, index, subindex, raw_value);

        } else {
            // Not found by name, interpret as hex index
            sscanf(input, "%hx", &index);

            const OD_Entry *by_index = od_lookup_by_index(index, 0x00);
            if (by_index) {
                int count = 0;
                const OD_Entry *first_match = NULL;
                for (int i = 0; i < object_dictionary_size; i++) {
                    if (object_dictionary[i].index == index) {
                        count++;
                        if (!first_match)
                            first_match = &object_dictionary[i];
                    }
                }

                if (count == 1) {
                    subindex = first_match->subindex;
                    printf("Auto-filled subindex: %02X (%s)\n",
                           subindex, first_match->name);
                } else {
                    printf("Subindex (hex): 0x");
                    scanf("%hhx", &subindex);
                }
            } else {
                printf("Subindex (hex): 0x");
                scanf("%hhx", &subindex);
            }

            // ✅ Use OD scaling if entry exists
            const OD_Entry *final_entry = od_lookup_by_index(index, subindex);
            if (final_entry && final_entry->unit && final_entry->unit[0] != '\0') {
                double eng_value;
                printf("Enter %s value (%s): ", final_entry->name, final_entry->unit);
                scanf("%lf", &eng_value);

                raw_value = od_convert_to_raw(final_entry, eng_value);
                printf("Converted: %.2f %s -> %u (dec) -> 0x%X (hex raw)\n",
                       eng_value, final_entry->unit, raw_value, raw_value);
            } else {
                char format;
                printf("Enter value format (d=decimal, h=hex): ");
                scanf(" %c", &format);

                if (format == 'd') {
                    printf("Decimal value: ");
                    scanf("%u", &raw_value);
                } else {
                    printf("Hex value (e.g. 0x1234): ");
                    scanf("%x", &raw_value);
                }
            }

            canopen_sdo_write(sock, node_id, index, subindex, raw_value);
        }
        break;
    }














            case 3: {
                uint8_t node_id;
                uint8_t cmd;

                printf("Node ID: ");
                scanf("%hhu", &node_id);
                printf("cmd: ");
                scanf("%hhx",&cmd);

                canopen_nmt_send(sock, node_id,cmd);
                canopen_nmt_decode(cmd);

                break;             
            }

            case 4: { // Producer
                uint8_t node_id;
                int period;

                printf("Enter Node ID: ");
                scanf("%hhu", &node_id);

                printf("Enter Period (ms): ");
                scanf("%d", &period);

                while (1) {
                    heartbeat_send(sock, node_id);
                    //usleep(period * 1000);
                }
                break;
            }           

            case 5: { // Consumer
                uint8_t node_id;
                int timeout;

                printf("Enter Node ID to monitor: ");
                scanf("%hhu", &node_id);

                printf("Enter Timeout (ms): ");
                scanf("%d", &timeout);

                heartbeat_consume(sock, node_id, timeout);
                break;
            } 

            case 6: {
                
                    uint8_t node_id;
                    uint8_t pdo_num;
                    printf("Enter Node ID: ");
                    scanf("%hhu", &node_id);
                    printf("Enter RPDO number (1-4): ");
                    scanf("%hhu", &pdo_num);
                    configure_rpdo_interactive(sock, node_id, pdo_num);
                    break;
                }       


            case 7: {

                uint8_t node_id;
                uint8_t pdo_num;
                printf("Enter Node ID: ");
                scanf("%hhu", &node_id);
                printf("Enter RPDO number (1-4): ");
                scanf("%hhu", &pdo_num);
                configure_tpdo_interactive(sock, node_id, pdo_num);

            }       

            case 8: {

                extern uint32_t stored_cob_id;  // your global variable somewhere
                extern int stored_pdo_length;
                uint8_t data[8];
                // int len;

                // printf("Enter number of data bytes (max 8): ");
                // scanf("%d", &len);
                // if (len > 8) len = 8;

                printf("Enter %d data bytes in hex (space separated): ", stored_pdo_length);
                for (int i = 0; i < stored_pdo_length; i++) {
                unsigned int byte;
                scanf("%x", &byte);
                data[i] = (uint8_t)byte;
                }

                if (send_pdo(sock, stored_cob_id, data, stored_pdo_length) == 0) {
                printf("PDO sent successfully with COB-ID 0x%X\n", stored_cob_id);
                } else {
                printf("Failed to send PDO\n");
                }


                
                break;
            }


            case 0:
                printf("user chose option 0\n");
                printf("Exiting...\n");
                
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    // On exit:
    // listener_stop();
    socketcan_close(sock);
    return 0;
}







