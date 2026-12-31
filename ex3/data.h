#ifndef EX3_DATA_H
#define EX3_DATA_H

// Shared headers used by the UE, gNodeB, and AMF programs.
#include <arpa/inet.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define NO_MIB 1024

struct __attribute__((packed)) MIB {  
    uint8_t  message_id;
    uint16_t sfn_value;
};

struct Paging {
    uint32_t message_type;   // 100 = đây là Paging
    uint32_t ue_id;          // gọi ai
    uint32_t tac;            // 100 = đúng vùng
    uint32_t cn_domain;      // 100 = gọi thoại, 101 = data
};                           // 16 byte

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

#endif
