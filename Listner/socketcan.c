#define _DEFAULT_SOURCE
#include "socketcan.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/can/raw.h>
#include "emcy.h"
#include "rpdo.h"
#include <fcntl.h>


struct can_frame *frame;
int socketcan_open(const char *ifname) {
    int s = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (s < 0) {
        perror("socket");
        return -1;
    }

    struct ifreq ifr = {0};
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    if (ioctl(s, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl(SIOCGIFINDEX)");
        close(s);
        return -1;
    }

    struct sockaddr_can addr = {0};
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(s);
        return -1;
    }

        /* Make socket non-blocking so Ctrl+C can interrupt */
int flags = fcntl(s, F_GETFL, 0);
if (flags < 0) {
    perror("fcntl(F_GETFL)");
    close(s);
    return -1;
}
if (fcntl(s, F_SETFL, flags | O_NONBLOCK) < 0) {
    perror("fcntl(F_SETFL)");
    close(s);
    return -1;
}

return s;

}

int socketcan_send_frame(int sock, struct can_frame *frame) {
    ssize_t n = write(sock, frame, sizeof(struct can_frame));
    if (n != sizeof(struct can_frame)) {
        perror("write");
        return -1;
    }
    return 0;
}

int socketcan_receive_frame(int sock, struct can_frame *frame) {
    ssize_t n = read(sock, frame, sizeof(struct can_frame));
    if (n < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) return -1;
        perror("read");
        return -1;
    } else if (n < (ssize_t)sizeof(struct can_frame)) {
        fprintf(stderr, "read: incomplete CAN frame\n");
        return -1;
    }
    
    // if (frame->can_id >= 0x180 && frame->can_id <= 0x4FF) {
    //     canopen_pdo_process_rx(frame->can_id, frame->data, frame->can_dlc);
    // }


    // Check for Emergency COB-ID (0x80 to 0xFF)
    // if ((frame->can_id & 0x780) == 0x080) {
    //     emcy_decode(frame);
    // }

    return (int)n; 
}


void socketcan_close(int sock){
    close(sock);

}

