#include "mib.h"
#include <stdbool.h>
#include <stdlib.h>        // atoi

uint16_t UE_sfn = 0;     // [0..1023]

bool synced = false;

void increase_sfn(){
    UE_sfn = (UE_sfn + 1) % 1024;
    //printf("increasing SFN, sfn = %u\n", UE_sfn);
}

uint16_t receive_mib(int sock){
    struct MIB mib;
    struct sockaddr_in sender;
    socklen_t sender_len = sizeof(sender);
    ssize_t bytes_received = recvfrom(sock, &mib, sizeof(mib), MSG_DONTWAIT, (struct sockaddr*)&sender, &sender_len);
    if (bytes_received < 0) {
        return NO_MIB;
    }
    //printf("receiving MIB, sfn = %u\n", UE_sfn);
    return ntohs(mib.sfn_value);
}

void sync_sfn(uint16_t sfn){
    UE_sfn = sfn;
    printf("syncing SFN, sfn = %u\n", UE_sfn);
}

int main(int argc, char *argv[]){
    int port = argc > 1 ? atoi(argv[1]) : 5001;
    int ticks = 0;
    int sock = socket(AF_INET, SOCK_DGRAM, 0);     // SOCK_DGRAM = UDP

    struct sockaddr_in me = {0};
    me.sin_family = AF_INET;
    me.sin_port = htons(port);                 // listening on port 5001
    me.sin_addr.s_addr = htonl(INADDR_ANY);    //

    if (bind(sock, (struct sockaddr*)&me, sizeof(me)) < 0) {
        perror("bind");
        return 1;
    }

    struct timespec next;
    clock_gettime(CLOCK_MONOTONIC, &next);     // start time

    while (1) {
        uint16_t sfn = receive_mib(sock);
        if (!synced && sfn != NO_MIB) {
            sync_sfn(sfn);
            synced = true;
            ticks = 0;   
        }
        if (sfn != NO_MIB && ticks >= 80 ) {
            sync_sfn(sfn);
            ticks = 0;
        }
        wait_next_tick(&next);  // 10 ms per SFN
        increase_sfn();
        ticks ++;
    }
    return 0;

}