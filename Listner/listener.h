#ifndef LISTENER_H
#define LISTENER_H

#include "socketcan.h"
#include <stdint.h>
#include <stdlib.h>  // for strtol()

int listener_start(int sock);
void listener_stop(void);

#endif
