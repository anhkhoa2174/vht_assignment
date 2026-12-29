#include "data.h"
#include <stdbool.h>
#include <stdlib.h>        // atoi
#include <string.h>        // memcpy

uint16_t UE_sfn = 0;     // [0..1023]

uint32_t my_id;  

bool synced = false;

void increase_sfn(){
    UE_sfn = (UE_sfn + 1) % 1024;
    //printf("increasing SFN, sfn = %u\n", UE_sfn);
}

uint16_t receive_msg(int sock){
    uint8_t buf[sizeof(struct Paging)];
    ssize_t n = recv(sock, buf, sizeof(buf), MSG_DONTWAIT);

    if (n == sizeof(struct MIB)) {
        struct MIB *mib = (struct MIB*)buf;
        return ntohs(mib->sfn_value);
    }
    if (n == sizeof(struct Paging)) {
        struct Paging p;
        memcpy(&p, buf, sizeof(p));              
        if (ntohl(p.message_type) == 100 && ntohl(p.tac) == 100
            && ntohl(p.ue_id) == my_id) {
            printf("UE %u is paged, cn = %u, sfn = %u\n",
                   my_id, ntohl(p.cn_domain), UE_sfn);
        }
    }
    return NO_MIB;        // no MIB sent in this turn
}

// uint16_t receive_msg(int sock){
//     uint16_t sfn = NO_MIB;
//     uint8_t buf[sizeof(struct Paging)];
//     ssize_t n;

//     while ((n = recv(sock, buf, sizeof(buf), MSG_DONTWAIT)) > 0) {   // đọc đến hết
//         if (n == sizeof(struct MIB)) {
//             struct MIB *mib = (struct MIB*)buf;
//             sfn = ntohs(mib->sfn_value);           // nhớ lại, chưa return
//         }
//         if (n == sizeof(struct Paging)) {
//             struct Paging p;
//             memcpy(&p, buf, sizeof(p));
//             if (ntohl(p.message_type) == 100 && ntohl(p.tac) == 100
//                 && ntohl(p.ue_id) == my_id) {
//                 printf("UE %u is paged, cn = %u, sfn = %u\n",
//                        my_id, ntohl(p.cn_domain), UE_sfn);
//             }
//         }
//     }
//     return sfn;
// }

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
    my_id = argc > 2 ? atoi(argv[2]) : 1;

    while (1) {
        uint16_t sfn = receive_msg(sock);
        if (!synced && sfn != NO_MIB) {
            sync_sfn(sfn);
            synced = true;
            ticks = 0;   
        }
        if (sfn != NO_MIB && ticks >= 80 ) {
            sync_sfn(sfn);
            ticks = 0;
        }
        usleep(10000);          // every 10ms, SFN increases by 1
        increase_sfn();
        ticks ++;
    }
    return 0;

}
