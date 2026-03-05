#include "socketcan.h"
#include "listener.h"

int main() {
    int sock = socketcan_open("can0");
    listener_start(sock);
    while (1) pause(); // Keep running
    listener_stop();
    socketcan_close(sock);
    return 0;
}
