#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MC_PORT 5432
#define BUF_SIZE 64000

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

int updateLabel(GtkLabel *lab, const gchar *display) {
    gtk_label_set_text(lab, display);
    while (gtk_events_pending())
        gtk_main_iteration();
    return 0;
}


void launch_receiver(const char *ip, const char *port) {
    pid_t pid = fork();
    if (pid == 0) {
        execlp("./receiver", "./receiver", ip, port, (char *)NULL);
        perror("execlp receiver");
        exit(1);
    }
}

int func1(GtkWidget *widget, gpointer data) {
    GtkLabel *lab = (GtkLabel *)data;
    updateLabel(lab, " Connecting to Station 1...");
    launch_receiver("127.0.0.1", "5433");
    updateLabel(lab, " Connected to Station 1 (F.R.I.E.N.D.S)");
    return 0;
}

int func2(GtkWidget *widget, gpointer data) {
    GtkLabel *lab = (GtkLabel *)data;
    updateLabel(lab, " Connecting to Station 2...");
    launch_receiver("127.0.0.1", "5434");
    updateLabel(lab, " Connected to Station 2 (H.I.M.Y.M)");
    return 0;
}

int func3(GtkWidget *widget, gpointer data) {
    (void)data;
    gtk_main_quit();
    return 0;
}


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <server_ip>\n", argv[0]);
        exit(1);
    }

    const char *host = argv[1];
    printf("\nClient connecting to server: %s\n", host);

    int s_tcp;
    struct hostent *hp;
    struct sockaddr_in sin_t;

    if ((hp = gethostbyname(host)) == NULL) {
        fprintf(stderr, "Unknown host: %s\n", host);
        exit(1);
    }

    memset(&sin_t, 0, sizeof(sin_t));
    sin_t.sin_family = AF_INET;
    bcopy(hp->h_addr, &sin_t.sin_addr, hp->h_length);
    sin_t.sin_port = htons(MC_PORT);

    if ((s_tcp = socket(PF_INET, SOCK_STREAM, 0)) < 0) {
        perror("client: socket");
        exit(1);
    }

    if (connect(s_tcp, (struct sockaddr *)&sin_t, sizeof(sin_t)) < 0) {
        perror("client: connect");
        close(s_tcp);
        exit(1);
    }

    printf(" Connected to control server.\n");
    send(s_tcp, "Start\n", strlen("Start\n") + 1, 0);

    struct site_info site1, site2;
    struct station_info stat1, stat2;

    memset(&site1, 0, sizeof(site1));
    memset(&site2, 0, sizeof(site2));
    memset(&stat1, 0, sizeof(stat1));
    memset(&stat2, 0, sizeof(stat2));

    recv(s_tcp, &site1, sizeof(site1), 0);
    recv(s_tcp, &site2, sizeof(site2), 0);
    recv(s_tcp, &stat1, sizeof(stat1), 0);
    recv(s_tcp, &stat2, sizeof(stat2), 0);

    printf("\n-------------------------------------------------------\n");
    printf("Station 1 Info:\nSite: %s\nDescription: %s\nPort: 5433\n\n",
           site1.site_name, site1.site_desc);
    printf("Station 2 Info:\nSite: %s\nDescription: %s\nPort: 5434\n",
           site2.site_name, site2.site_desc);
    printf("-------------------------------------------------------\n");

    close(s_tcp);

    
    gtk_init(&argc, &argv);
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    GtkWidget *grid = gtk_grid_new();
    GtkWidget *lab = gtk_label_new("Welcome! Choose a Station:");

    gtk_window_set_title(GTK_WINDOW(window), " TCP Television");
    gtk_window_set_default_size(GTK_WINDOW(window), 350, 200);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    gtk_container_add(GTK_CONTAINER(window), grid);

    GtkWidget *btn1 = gtk_button_new_with_label("  F.R.I.E.N.D.S");
    g_signal_connect(btn1, "clicked", G_CALLBACK(func1), lab);
    gtk_grid_attach(GTK_GRID(grid), btn1, 0, 0, 1, 1);

    GtkWidget *btn2 = gtk_button_new_with_label("  H.I.M.Y.M");
    g_signal_connect(btn2, "clicked", G_CALLBACK(func2), lab);
    gtk_grid_attach(GTK_GRID(grid), btn2, 1, 0, 1, 1);

    GtkWidget *exit_btn = gtk_button_new_with_label("  EXIT");
    g_signal_connect(exit_btn, "clicked", G_CALLBACK(func3), lab);
    gtk_grid_attach(GTK_GRID(grid), exit_btn, 0, 2, 2, 1);

    gtk_grid_attach(GTK_GRID(grid), lab, 0, 3, 2, 1);
    gtk_widget_show_all(window);
    gtk_main();

    printf("Client exiting.\n");
    return 0;
}
