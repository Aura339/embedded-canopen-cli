#ifndef CANOPEN_H
#define CANOPEN_H

#include <stdint.h>
#include <linux/can.h>

// for normal sdos 
void canopen_sdo_read(int sock, uint8_t node_id, uint16_t index, uint8_t subindex);
void canopen_sdo_write(int sock, uint8_t node_id, uint16_t index, uint8_t subindex, uint32_t value);
void canopen_sdo_receive_and_decode(int sock);
// For decoding a single received SDO frame
void canopen_sdo_decode(const struct can_frame *frame);

uint8_t sdo_command_byte(int data_size_bytes);





// for pdos
int canopen_sdo_write_raw(int sock, uint8_t node_id, uint16_t index, uint8_t subindex,
                           const uint8_t *data, uint8_t size);

int canopen_sdo_write_u8(int sock, uint8_t node_id, uint16_t index, uint8_t subindex, uint8_t value);
int canopen_sdo_write_u32(int sock, uint8_t node_id, uint16_t index, uint8_t subindex, uint32_t value);
int canopen_sdo_write_u16(int sock, uint8_t node_id, uint16_t index, uint8_t subindex, uint16_t value) ;



void decode_status_word(uint16_t sw);
void decode_control_word(uint16_t cw);
void decode_mode_of_operation(uint8_t mode);

void decode_60FF(uint32_t val);
void decode_606C(uint32_t val, int size);
#endif
