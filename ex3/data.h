#ifndef EX3_DATA_H
#define EX3_DATA_H

// Shared headers used by the UE, gNodeB, and AMF programs.
#include <arpa/inet.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/socket.h>
#include <unistd.h>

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

#endif
