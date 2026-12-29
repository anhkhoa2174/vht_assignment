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
#define NO_MIB 1024

struct __attribute__((packed)) MIB {  
    uint8_t  message_id;
    uint16_t sfn_value;
};
