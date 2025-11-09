
// #include <gtk/gtk.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <sys/types.h>
// #include <sys/socket.h>
// #include <netinet/in.h>
// #include <arpa/inet.h>
// #include <pthread.h>
// #include <unistd.h>

// #define BUF_SIZE 64000

// int done = 0;

// // structure to pass multiple args to thread safely
// struct thread_args {
//     char server_ip[64];
//     char server_port[16];
// };

// int func1(GtkWidget *widget, gpointer data) {
//     g_print("⏸️  Paused video reception\n");
//     done = 1;
//     return 0;
// }
// int func2(GtkWidget *widget, gpointer data) {
//     g_print("▶️  Resumed video reception\n");
//     done = 0;
//     return 0;
// }
// void func3(GtkWidget *widget, gpointer data) {
//     g_print("Changing station...\n");
//     system("pkill ffplay");
//     remove("live_data.mp4");
//     exit(0);
// }
// int func4(GtkWidget *widget, gpointer data) {
//     g_print("Terminated.\n");
//     system("pkill ffplay");
//     remove("live_data.mp4");
//     exit(0);
//     return 0;
// }

// // void *threadFunction(void *arg) {
// //     struct thread_args *args = (struct thread_args *)arg;
// //     char *server_ip = args->server_ip;
// //     char *server_port = args->server_port;

// //     int sockfd;
// //     struct sockaddr_in server_addr;
// //     char buffer[BUF_SIZE];
// //     ssize_t bytes_received;

// //     FILE *fp = fopen("live_data.mp4", "wb");
// //     if (!fp) {
// //         perror("File open");
// //         return NULL;
// //     }

// //     if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
// //         perror("Socket");
// //         fclose(fp);
// //         return NULL;
// //     }

// //     memset(&server_addr, 0, sizeof(server_addr));
// //     server_addr.sin_family = AF_INET;
// //     server_addr.sin_port = htons(atoi(server_port));
// //     inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

// //     printf("Connecting to %s:%s...\n", server_ip, server_port);
// //     int retries = 5;
// //     while (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0 && retries-- > 0) {
// //         perror("Connect failed");
// //         sleep(1);
// //     }
// //     if (retries <= 0) {
// //         fprintf(stderr, "❌ Could not connect to %s:%s\n", server_ip, server_port);
// //         fclose(fp);
// //         close(sockfd);
// //         return NULL;
// //     }
// //     printf("✅ Connected to server %s:%s\n", server_ip, server_port);

// //     while ((bytes_received = recv(sockfd, buffer, BUF_SIZE, 0)) > 0) {
// //         fwrite(buffer, 1, bytes_received, fp);
// //     }

// //     printf("✅ File received successfully.\n");
// //     fclose(fp);
// //     close(sockfd);

// //     printf("🎬 Playing video...\n");
// //     system("ffplay -autoexit -loglevel error live_data.mp4 &");
// //     return NULL;
// // }

// void *threadFunction(void *arg) {
//     struct thread_args *args = (struct thread_args *)arg;
//     char *server_ip = args->server_ip;
//     char *server_port = args->server_port;

//     int sockfd;
//     struct sockaddr_in server_addr;
//     char buffer[BUF_SIZE];
//     ssize_t bytes_received;

//     FILE *fp = fopen("live_data.mp4", "wb");
//     if (!fp) {
//         perror("File open");
//         return NULL;
//     }

//     if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
//         perror("Socket");
//         fclose(fp);
//         return NULL;
//     }

//     memset(&server_addr, 0, sizeof(server_addr));
//     server_addr.sin_family = AF_INET;
//     server_addr.sin_port = htons(atoi(server_port));
//     inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

//     printf("Connecting to %s:%s...\n", server_ip, server_port);
//     int retries = 5;
//     while (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0 && retries-- > 0) {
//         perror("Connect failed");
//         sleep(1);
//     }
//     if (retries <= 0) {
//         fprintf(stderr, "❌ Could not connect to %s:%s\n", server_ip, server_port);
//         fclose(fp);
//         close(sockfd);
//         return NULL;
//     }
//     printf("✅ Connected to server %s:%s\n", server_ip, server_port);

//     // --- make socket non-blocking ---
//     #include <fcntl.h>
//     fcntl(sockfd, F_SETFL, O_NONBLOCK);

//     printf("Receiving data...\n");

//     while (1) {
//         if (done) {
//             usleep(100000); // Pause for 0.1s when paused
//             continue;
//         }

//         bytes_received = recv(sockfd, buffer, BUF_SIZE, 0);

//         if (bytes_received > 0) {
//             fwrite(buffer, 1, bytes_received, fp);
//         } else if (bytes_received == 0) {
//             // Connection closed cleanly
//             break;
//         } else {
//             // No data available
//             usleep(10000); // sleep 10ms to avoid busy loop
//         }
//     }

//     printf("✅ File received successfully.\n");
//     fclose(fp);
//     close(sockfd);

//     printf("🎬 Playing video...\n");
//     system("ffplay -autoexit -loglevel error live_data.mp4 &");
//     return NULL;
// }


// int main(int argc, char *argv[]) {
//     if (argc != 3) {
//         printf("Usage: %s <server_ip> <server_port>\n", argv[0]);
//         return 1;
//     }

//     // create argument struct for thread
//     struct thread_args args;
//     strcpy(args.server_ip, argv[1]);
//     strcpy(args.server_port, argv[2]);

//     pthread_t id;
//     pthread_create(&id, NULL, &threadFunction, &args);

//     gtk_init(&argc, &argv);
//     GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
//     GtkWidget *grid = gtk_grid_new();
//     gtk_container_add(GTK_CONTAINER(window), grid);

//     gtk_window_set_title(GTK_WINDOW(window), "Control!");
//     gtk_window_set_default_size(GTK_WINDOW(window), 200, 200);
//     g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

//     GtkWidget *button;

//     button = gtk_button_new_with_label("Pause");
//     g_signal_connect(button, "clicked", G_CALLBACK(func1), NULL);
//     gtk_grid_attach(GTK_GRID(grid), button, 0, 0, 1, 1);

//     button = gtk_button_new_with_label("Resume");
//     g_signal_connect(button, "clicked", G_CALLBACK(func2), NULL);
//     gtk_grid_attach(GTK_GRID(grid), button, 0, 1, 1, 1);

//     button = gtk_button_new_with_label("Change station");
//     g_signal_connect(button, "clicked", G_CALLBACK(func3), NULL);
//     gtk_grid_attach(GTK_GRID(grid), button, 0, 2, 1, 1);

//     button = gtk_button_new_with_label("Terminate");
//     g_signal_connect(button, "clicked", G_CALLBACK(func4), NULL);
//     gtk_grid_attach(GTK_GRID(grid), button, 0, 3, 1, 1);

//     gtk_widget_show_all(window);
//     gtk_main();

//     pthread_join(id, NULL);
//     return 0;
// }


#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>

#define BUF_SIZE 64000

int done = 0;
pid_t ffplay_pid = -1; 

struct thread_args {
    char server_ip[64];
    char server_port[16];
};


int func1(GtkWidget *widget, gpointer data) {
    g_print("  Pausing video reception and playback\n");
    done = 1;
    if (ffplay_pid > 0) {
        kill(ffplay_pid, SIGSTOP); // pause ffplay
    }
    return 0;
}

int func2(GtkWidget *widget, gpointer data) {
    g_print("  Resuming video reception and playback\n");
    done = 0;
    if (ffplay_pid > 0) {
        kill(ffplay_pid, SIGCONT); // resume ffplay
    }
    return 0;
}

void func3(GtkWidget *widget, gpointer data) {
    g_print("Changing station...\n");
    if (ffplay_pid > 0)
        kill(ffplay_pid, SIGKILL);
    remove("live_data.mp4");
    exit(0);
}

int func4(GtkWidget *widget, gpointer data) {
    g_print("Terminated.\n");
    if (ffplay_pid > 0)
        kill(ffplay_pid, SIGKILL);
    remove("live_data.mp4");
    exit(0);
    return 0;
}

// ---- Thread Function ----
void *threadFunction(void *arg) {
    struct thread_args *args = (struct thread_args *)arg;
    char *server_ip = args->server_ip;
    char *server_port = args->server_port;

    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
    ssize_t bytes_received;

    FILE *fp = fopen("live_data.mp4", "wb");
    if (!fp) {
        perror("File open");
        return NULL;
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket");
        fclose(fp);
        return NULL;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(server_port));
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    printf("Connecting to %s:%s...\n", server_ip, server_port);
    int retries = 5;
    while (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0 && retries-- > 0) {
        perror("Connect failed");
        sleep(1);
    }
    if (retries <= 0) {
        fprintf(stderr, " Could not connect to %s:%s\n", server_ip, server_port);
        fclose(fp);
        close(sockfd);
        return NULL;
    }
    printf(" Connected to server %s:%s\n", server_ip, server_port);

    
    fcntl(sockfd, F_SETFL, O_NONBLOCK);

    printf("Receiving data...\n");

    while (1) {
        if (done) {
            usleep(100000); // pause loop when done=1
            continue;
        }

        bytes_received = recv(sockfd, buffer, BUF_SIZE, 0);

        if (bytes_received > 0) {
            fwrite(buffer, 1, bytes_received, fp);
        } else if (bytes_received == 0) {
            break; 
        } else {
            usleep(10000); 
        }
    }

    printf(" File received successfully.\n");
    fclose(fp);
    close(sockfd);

    printf(" Playing video...\n");
    ffplay_pid = fork();
    if (ffplay_pid == 0) {
        execlp("ffplay", "ffplay", "-autoexit", "-loglevel", "error", "live_data.mp4", (char *)NULL);
        exit(0);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <server_ip> <server_port>\n", argv[0]);
        return 1;
    }

    struct thread_args args;
    strcpy(args.server_ip, argv[1]);
    strcpy(args.server_port, argv[2]);

    pthread_t id;
    pthread_create(&id, NULL, &threadFunction, &args);

    gtk_init(&argc, &argv);
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    GtkWidget *grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(window), grid);

    gtk_window_set_title(GTK_WINDOW(window), "Control!");
    gtk_window_set_default_size(GTK_WINDOW(window), 250, 220);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *button;

    button = gtk_button_new_with_label("  Pause");
    g_signal_connect(button, "clicked", G_CALLBACK(func1), NULL);
    gtk_grid_attach(GTK_GRID(grid), button, 0, 0, 1, 1);

    button = gtk_button_new_with_label("  Resume");
    g_signal_connect(button, "clicked", G_CALLBACK(func2), NULL);
    gtk_grid_attach(GTK_GRID(grid), button, 0, 1, 1, 1);

    button = gtk_button_new_with_label("  Change station");
    g_signal_connect(button, "clicked", G_CALLBACK(func3), NULL);
    gtk_grid_attach(GTK_GRID(grid), button, 0, 2, 1, 1);

    button = gtk_button_new_with_label("  Terminate");
    g_signal_connect(button, "clicked", G_CALLBACK(func4), NULL);
    gtk_grid_attach(GTK_GRID(grid), button, 0, 3, 1, 1);

    gtk_widget_show_all(window);
    gtk_main();

    pthread_join(id, NULL);
    return 0;
}

