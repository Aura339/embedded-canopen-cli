#ifndef PDO_H
#define PDO_H

#include <stdint.h>

int configure_rpdo_interactive(int sock, uint8_t node_id, uint8_t pdo_number);


int send_pdo(int sock, uint32_t stored_cob_id, uint8_t *data, uint8_t len);

#endif

