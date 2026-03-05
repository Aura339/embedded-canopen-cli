// #ifndef PDO_H
// #define PDO_H

// #include <stdint.h>

// #define CANOPEN_COB_ID_TPDO1(node_id) (0x180 + (node_id))
// #define CANOPEN_COB_ID_TPDO2(node_id) (0x280 + (node_id))
// #define CANOPEN_COB_ID_TPDO3(node_id) (0x380 + (node_id))
// #define CANOPEN_COB_ID_TPDO4(node_id) (0x480 + (node_id))

// #define CANOPEN_COB_ID_RPDO1(node_id) (0x200 + (node_id))
// #define CANOPEN_COB_ID_RPDO2(node_id) (0x300 + (node_id))
// #define CANOPEN_COB_ID_RPDO3(node_id) (0x400 + (node_id))
// #define CANOPEN_COB_ID_RPDO4(node_id) (0x500 + (node_id))

// // Function prototypes
// void canopen_pdo_configure_tx(int sock, uint8_t node_id, uint8_t pdo_num,
//                               uint32_t cob_id, uint8_t transmission_type,
//                               uint8_t *mapping, uint8_t mapping_count);

// int canopen_pdo_send(int sock, uint16_t cob_id, uint8_t *data, uint8_t len);

// void canopen_pdo_process_rx(uint16_t cob_id, uint8_t *data, uint8_t len);

// #endif


#ifndef PDO_H
#define PDO_H

#include <stdint.h>

int configure_rpdo_interactive(int sock, uint8_t node_id, uint8_t pdo_number);


int send_pdo(int sock, uint32_t stored_cob_id, uint8_t *data, uint8_t len);

#endif

