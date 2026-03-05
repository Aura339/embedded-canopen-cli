#ifndef TPDO_H
#define TPDO_H

#include <stdint.h>

int configure_tpdo_interactive(int sock, uint8_t node_id, uint8_t pdo_number);

#endif 
