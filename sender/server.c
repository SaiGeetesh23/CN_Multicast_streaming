#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 5432
#define MAX_PENDING 5
#define MAX_LINE 512000


struct site_info {
    uint8_t site_name_size;
    char site_name[20];
    uint8_t site_desc_size;
    char site_desc[100];
    uint8_t station_count;
};

struct station_info {
    uint8_t station_number;
    char station_name[50];
    char multicast_address[32];
    uint16_t data_port;
    uint16_t info_port;
    uint32_t bit_rate;
};

int main() {
    int s, new_s;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buf[MAX_LINE];

    struct site_info site1, site2;
    struct station_info stat1, stat2;

    
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    
    if ((s = socket(PF_INET, SOCK_STREAM, 0)) < 0) {
        perror("server: socket");
        exit(1);
    }

    
    int optval = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    if (bind(s, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("server: bind");
        close(s);
        exit(1);
    }

    printf("Server started on port %d\n", SERVER_PORT);
    listen(s, MAX_PENDING);

    while (1) {
        printf("\nWaiting for client connection...\n");

        client_len = sizeof(client_addr);
        new_s = accept(s, (struct sockaddr *)&client_addr, &client_len);
        if (new_s < 0) {
            perror("server: accept");
            continue;
        }

        printf("Client connected from %s:%d\n",
               inet_ntoa(client_addr.sin_addr),
               ntohs(client_addr.sin_port));

        
        memset(buf, 0, sizeof(buf));
        recv(new_s, buf, sizeof(buf), 0);
        printf("Received from client: %s\n", buf);

        
        bzero(&site1, sizeof(site1));
        strcpy(site1.site_name, "www.friends.com");
        strcpy(site1.site_desc, "Iconic series: F.R.I.E.N.D.S.");
        site1.station_count = 2;

        bzero(&site2, sizeof(site2));
        strcpy(site2.site_name, "www.himym.com");
        strcpy(site2.site_desc, "How I Met Your Mother");
        site2.station_count = 2;

        
        bzero(&stat1, sizeof(stat1));
        stat1.station_number = 1;
        strcpy(stat1.station_name, "F.R.I.E.N.D.S");
        strcpy(stat1.multicast_address, "239.192.4.1");
        stat1.data_port = 5433;
        stat1.info_port = SERVER_PORT;
        stat1.bit_rate = 1087;

        
        bzero(&stat2, sizeof(stat2));
        stat2.station_number = 2;
        strcpy(stat2.station_name, "H.I.M.Y.M");
        strcpy(stat2.multicast_address, "239.192.4.2");
        stat2.data_port = 5433;
        stat2.info_port = SERVER_PORT;
        stat2.bit_rate = 891;

        
        send(new_s, &site1, sizeof(site1), 0);
        send(new_s, &site2, sizeof(site2), 0);
        send(new_s, &stat1, sizeof(stat1), 0);
        send(new_s, &stat2, sizeof(stat2), 0);

        printf(" Sent info for both stations to client.\n");
        printf("Station 1 → %s @ %s:%d\n", stat1.station_name,
               stat1.multicast_address, stat1.data_port);
        printf("Station 2 → %s @ %s:%d\n", stat2.station_name,
               stat2.multicast_address, stat2.data_port);

        close(new_s);
        printf("Client disconnected.\n");
    }

    close(s);
    return 0;
}
