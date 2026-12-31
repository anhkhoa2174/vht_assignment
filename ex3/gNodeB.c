#include "data.h"
#include <stdbool.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>       // memcpy
#define MAX_PENDING 1000


struct Paging pending[MAX_PENDING];

int count = 0;   

size_t total_byte = 0;

uint8_t rx_buffer[sizeof(struct Paging)];

uint16_t gNodeB_sfn = 0;   // [0..1023]

// --------- SFN ---------
void increase_sfn() {
    gNodeB_sfn = (gNodeB_sfn + 1) % 1024;
}

// --------- send MIB to UE ---------
void send_mib(int sock, struct sockaddr_in *ue) {
    struct MIB mib;                    
    mib.message_id = 1;
    mib.sfn_value = htons(gNodeB_sfn);
    sendto(sock, &mib, sizeof(mib), 0, (struct sockaddr*)ue, sizeof(*ue));
    //printf("sending MIB, sfn = %u\n", gNodeB_sfn);
}

// --------- create address (IP + port) ---------
struct sockaddr_in make_addr(uint32_t ip, uint16_t port) {
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(ip);
    return addr;
}

// --------- check complete Paging datagram ---------
bool receive_complete_paging(int *sock, struct Paging *paging) {
    if (*sock < 0) return false;      // no AMF

    ssize_t n = recv(*sock, rx_buffer + total_byte, sizeof(rx_buffer) - total_byte, MSG_DONTWAIT);
    if (n < 0 && (errno == EAGAIN || errno == EINTR)) {
        return false;                 // no data yet
    }
    if (n <= 0) {                     // AMF disconnected
        printf("AMF disconnected\n");
        close(*sock);
        *sock = -1;
        total_byte = 0;               // drop partial message
        return false;
    }
    total_byte += n;
    if (total_byte < sizeof(struct Paging)){
        return false;
    }
    memcpy(paging, rx_buffer, sizeof(*paging));
    total_byte = 0;
    return true;
}

int main(){
    // ---------- connect to AMF ----------
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    
    struct sockaddr_in me = make_addr(INADDR_ANY, 6000);

    if (bind(listen_sock, (struct sockaddr*)&me, sizeof(me)) < 0) {
        perror("bind");
        return 1;
    }
    listen(listen_sock, 1);                        
    int amf_sock = accept(listen_sock, NULL, NULL); 
    printf("connected to AMF\n");
    fcntl(listen_sock, F_SETFL, O_NONBLOCK);   // non-blocking accept
    // ---------- end ----------


    // ---------- Set up UE socket (UDP) ----------
    int ue_sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in gnb_udp = make_addr(INADDR_ANY, 5000);
    if (bind(ue_sock, (struct sockaddr*)&gnb_udp, sizeof(gnb_udp)) < 0) {
        perror("UDP bind");
        return 1;
    }

    struct sockaddr_in ue = make_addr(INADDR_LOOPBACK, 5001);   // 127.0.0.1
    // ---------- end ----------

    struct timespec next;
    clock_gettime(CLOCK_MONOTONIC, &next);     // start time

    while (1) {
        if (amf_sock < 0) {                     // reconnect AMF
            amf_sock = accept(listen_sock, NULL, NULL);
            if (amf_sock >= 0) printf("connected to AMF\n");
        }

        if (gNodeB_sfn % 8 == 0) {
            for (int i = 0; i < 3; i++) {
                ue.sin_port = htons(5001 + i);
                send_mib(ue_sock, &ue);         // send MIB every 80ms
            }
        }

        struct Paging p;
        if (receive_complete_paging(&amf_sock, &p) &&
            ntohl(p.message_type) == 100) {
            printf("got Paging, ue_id = %u\n", ntohl(p.ue_id));
            if (count < MAX_PENDING) pending[count++] = p;
        }

        for (int i = 0; i < count; i++) {
            if (gNodeB_sfn % 64 == ntohl(pending[i].ue_id) % 64) {
                printf("send RRC Paging, ue_id = %u, sfn = %u\n", ntohl(pending[i].ue_id), gNodeB_sfn);
                for (int k = 0; k < 3; k++) {          // gửi cho cả 3 UE
                    ue.sin_port = htons(5001 + k);
                    sendto(ue_sock, &pending[i], sizeof(pending[i]), 0, (struct sockaddr*)&ue, sizeof(ue));
                }
                pending[i] = pending[--count];  
                i--;                           
            }
        }

        while (receive_complete_paging(&amf_sock, &p)) {
            if (ntohl(p.message_type) != 100) break;   // no more paging messages
            if (count < MAX_PENDING) pending[count++] = p;
            else printf("queue full, drop\n");
        }
        wait_next_tick(&next);  // 10 ms per SFN
        increase_sfn();
    }
    return 0;
}
