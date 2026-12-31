#include "mib.h"

uint16_t gNodeB_sfn = 0;   // [0..1023]

void increase_sfn() {
    gNodeB_sfn = (gNodeB_sfn + 1) % 1024;
}

void send_mib(int sock, struct sockaddr_in *ue) {
    struct MIB mib;                    
    mib.message_id = 1;
    mib.sfn_value = htons(gNodeB_sfn);
    sendto(sock, &mib, sizeof(mib), 0, (struct sockaddr*)ue, sizeof(*ue));
    printf("sending MIB, sfn = %u\n", gNodeB_sfn);
}

int main(){
    int sock = socket(AF_INET, SOCK_DGRAM, 0);     // SOCK_DGRAM = UDP

    struct sockaddr_in ue = {0};
    ue.sin_family = AF_INET;                      // family: IPv4
    //ue.sin_port = htons(5001);                    // port
    ue.sin_addr.s_addr = inet_addr("127.0.0.1");  // IP

    struct timespec next;
    clock_gettime(CLOCK_MONOTONIC, &next);     // start time

    while (1) {
        if (gNodeB_sfn % 8 == 0) {
            for (int i = 0; i < 3; i++) {
                ue.sin_port = htons(5001 + i);
                send_mib(sock, &ue);         // send MIB every 80ms
            }
        }
        wait_next_tick(&next);  // 10 ms per SFN
        increase_sfn();
    }
    return 0;
}