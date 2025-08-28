#include <stdio.h>
#include <stdlib.h>
#include "../include/allocator.h"
#include "../include/utils.h"

void allocate_storage_to_best_host(Host *head) {
    if (!head || !head->next) {
        printf("At least two hosts are required for comparison.\n");
        return;
    }

    Host *best_host = head;
    Host *current = head->next;

    while (current) {
        if (current->cpu_usage < best_host->cpu_usage && 
            current->ram_usage < best_host->ram_usage && 
            current->network_speed > best_host->network_speed) {
            best_host = current;
        }
        current = current->next;
    }

    best_host->allocated_storage += 10;
    printf("\nStorage allocated to best host: %s (CPU: %d%%, RAM: %d%%, Speed: %d Mbps)\n", 
            best_host->ip, best_host->cpu_usage, best_host->ram_usage, best_host->network_speed);

    char log_msg[100];
    sprintf(log_msg, "Storage allocated to %s", best_host->ip);
    log_message(log_msg);
}
