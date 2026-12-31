#include <stdio.h>
#include <stdint.h>      // uint8_t, uint16_t
#include <arpa/inet.h>   // htons, sockaddr_in

//? struct sockaddr_in {               //
//?    sa_family_t    sin_family;     // IPv4
//?     in_port_t      sin_port;       // port
//?     struct in_addr sin_addr;       // IP
//? };

#include <sys/socket.h>   // socket, sendto
#include <unistd.h>       // usleep
#include <time.h>
#define NO_MIB 1024

struct __attribute__((packed)) MIB {  
    uint8_t  message_id;
    uint16_t sfn_value;
};

#define TICK_NS 10000000L     // 10 ms

// sleep until next tick
static inline void wait_next_tick(struct timespec *next) {
    next->tv_nsec += TICK_NS;
    if (next->tv_nsec >= 1000000000L) {
        next->tv_nsec -= 1000000000L;
        next->tv_sec++;
    }
    clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, next, NULL);
}
