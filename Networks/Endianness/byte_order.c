#include <stdio.h>
#include <arpa/inet.h>

int main() {
    struct sockaddr_in sa;
    uint16_t host_port = 8080;
    uint32_t host_ip = INADDR_ANY;

    sa.sin_family = AF_INET;
    sa.sin_port = htons(host_port);
    sa.sin_addr.s_addr = htonl(host_ip);

    printf("Host Port: %u (0x%04x)\n", host_port, host_port);
    printf("Network Port: %u (0x%04x)\n", sa.sin_port, sa.sin_port);

    uint16_t recovered_port = ntohs(sa.sin_port);
    printf("Recovered Port: %u\n", recovered_port);

    return 0;
}