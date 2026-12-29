#include "data.h"
#include <stdlib.h>     // rand, srand
#include <time.h>       // time

// ===== send NGAP Paging to gNodeB =====
void send_ngap_paging(int sock, uint32_t id, uint32_t cn, struct sockaddr_in *addr){
    struct Paging ngap_paging;
    ngap_paging.message_type = htonl(100);
    ngap_paging.ue_id = htonl(id);
    ngap_paging.tac = htonl(100);
    ngap_paging.cn_domain = htonl(cn);
    send(sock, &ngap_paging, sizeof(ngap_paging), 0);

}

int main(){
    // ---------- connect to gNodeB ----------
    int sock = socket(AF_INET, SOCK_STREAM, 0);      // STREAM = TCP

    struct sockaddr_in gnb = {0};                    // gNodeB addr
    gnb.sin_family = AF_INET;
    gnb.sin_port = htons(6000);
    gnb.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr*)&gnb, sizeof(gnb)) < 0) {
        perror("connect");
        return 1;
    }
    printf("connected to gNodeB\n");
    // ---------- end ----------

    // ---------- read "ue_id cn_domain" and send Paging ----------
    srand(time(NULL));                 
    while (1) {
        uint32_t id = rand() % 1000;    //?
        send_ngap_paging(sock, id, 100, &gnb);
        usleep(2000);
    }
    // ---------- end ----------

    close(sock);
    return 0;
}
