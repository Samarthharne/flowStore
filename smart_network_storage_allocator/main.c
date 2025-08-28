#include <stdio.h>
#include <stdlib.h>
#include "include/network.h"
#include "include/analyzer.h"
#include "include/allocator.h"
#include "include/storage.h"
#include "include/utils.h"

void menu() {
    printf("\n==== Smart Network-Aware Storage Allocator ====\n");
    printf("1. Add Host & Analyze Performance\n");
    printf("2. Compare Hosts\n");
    printf("3. Allocate Storage to the Best Host\n");
    printf("4. Free Storage from a Host\n");
    printf("5. View Logs\n");
    printf("6. Exit\n");
}

int main() {
    init_logs();
    Host *hosts = NULL;
    int choice;
    char ip[16];

    while (1) {
        menu();
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                hosts = discover_hosts();
                analyze_host_performance(hosts);
                break;
            case 2:
                analyze_host_performance(hosts);
                break;
            case 3:
                allocate_storage_to_best_host(hosts);
                break;
            case 4:
                printf("Enter Host IP to free storage: ");
                scanf("%s", ip);
                free_storage(ip);
                break;
            case 5:
                view_logs();
                break;
            case 6:
                cleanup_hosts(hosts);
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }
}
