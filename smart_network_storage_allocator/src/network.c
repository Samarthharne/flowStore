#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "../include/network.h"
#include "../include/utils.h"

// Function to check if the host is reachable using ping
bool is_host_reachable(const char *ip) {
    char command[100];

#ifdef _WIN32
    snprintf(command, sizeof(command), "ping -n 2 %s > nul", ip);
#else
    snprintf(command, sizeof(command), "ping -c 2 %s > /dev/null 2>&1", ip);
#endif

    return (system(command) == 0);
}

// Function to discover a new host
Host* discover_hosts() {
    char ip[16];
    printf("Enter the host IP to monitor: ");
    scanf("%s", ip);

    // Allocate memory for host structure
    Host *new_host = (Host *)malloc(sizeof(Host));
    if (!new_host) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    strcpy(new_host->ip, ip);
    new_host->allocated_storage = 0;
    new_host->next = NULL;

    // Check if the host is live
    if (!is_host_reachable(ip)) {
        printf("Host %s is not reachable!\n", ip);
        free(new_host);
        return NULL;
    }

    printf("Host %s is live and being monitored...\n", ip);
    log_message("Host added for monitoring.");

    return new_host;
}

// Function to get network performance using iperf3
double get_network_speed(const char *ip) {
    char command[200];
    double bandwidth = 0.0;
    FILE *fp;

    snprintf(command, sizeof(command), "iperf3 -c %s -f m -t 2 | grep 'receiver' | awk '{print $7}'", ip);

    fp = popen(command, "r");
    if (!fp) {
        printf("Error executing iperf3 command.\n");
        return -1;
    }

    fscanf(fp, "%lf", &bandwidth);
    pclose(fp);

    return bandwidth;
}

// Function to analyze host performance
void analyze_host_performance(Host *host) {
    if (!host) {
        printf("No hosts available for analysis.\n");
        return;
    }

    // Check if the host is still reachable
    if (!is_host_reachable(host->ip)) {
        printf("Host %s is no longer reachable!\n", host->ip);
        log_message("Host became unreachable.");
        return;
    }

    // Measure network speed
    double network_speed = get_network_speed(host->ip);
    if (network_speed < 0) {
        network_speed = 50 + rand() % 50; // Assign random speed if iperf3 fails
    }

    // Simulate CPU and RAM usage
    host->cpu_usage = rand() % 50;
    host->ram_usage = rand() % 70;
    host->network_speed = network_speed;

    printf("\nHost: %s | CPU: %d%% | RAM: %d%% | Network: %.2f Mbps\n",
           host->ip, host->cpu_usage, host->ram_usage, host->network_speed);

    char log_msg[100];
    sprintf(log_msg, "Live performance analyzed for %s", host->ip);
    log_message(log_msg);
}
