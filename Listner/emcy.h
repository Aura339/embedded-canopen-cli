#ifndef EMCY_H
#define EMCY_H

#include <linux/can.h>

void emcy_decode(const struct can_frame *frame);

#endif
