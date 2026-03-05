#ifndef SOCKETCAN_H
#define SOCKETCAN_H

#include <linux/can.h>
#include <unistd.h>

int socketcan_open(const char *ifname);
int socketcan_send_frame(int sock, struct can_frame *frame);
int socketcan_receive_frame(int sock, struct can_frame *frame);

void socketcan_close(int sock);

#endif
