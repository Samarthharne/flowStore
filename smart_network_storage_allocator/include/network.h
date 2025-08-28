#ifndef NETWORK_H
#define NETWORK_H

#include <stdbool.h>

// Structure to store host details
typedef struct Host {
    char ip[16];
    int allocated_storage;
    int cpu_usage;
    int ram_usage;
    double network_speed;
    struct Host *next;
} Host;

// Function declarations
bool is_host_reachable(const char *ip);
Host* discover_hosts();
double get_network_speed(const char *ip);
void analyze_host_performance(Host *host);

#endif // NETWORK_H
