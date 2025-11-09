

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define TCP_PORT 5433
#define BUF_SIZE 64000

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUF_SIZE];
    ssize_t bytes_read, bytes_sent;
    FILE *fp;
    char *filename = "vid1.mp4";  

    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(TCP_PORT);

    
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(server_fd, 5);
    printf("📡 Station 1 (F.R.I.E.N.D.S) ready on port %d\n", TCP_PORT);

    
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("accept");
        exit(1);
    }
    printf(" Receiver connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    
    fp = fopen(filename, "rb");
    if (!fp) {
        perror("File open");
        close(client_fd);
        close(server_fd);
        exit(1);
    }

    
    printf("🎬 Sending file: %s\n", filename);
    while ((bytes_read = fread(buffer, 1, BUF_SIZE, fp)) > 0) {
        bytes_sent = send(client_fd, buffer, bytes_read, 0);
        if (bytes_sent < 0) {
            perror("send");
            break;
        }
    }

    printf(" Finished sending file: %s\n", filename);
    fclose(fp);
    close(client_fd);
    close(server_fd);
    return 0;
}
