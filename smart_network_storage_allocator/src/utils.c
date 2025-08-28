#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/utils.h"

#define LOG_FILE "logs/system.log"

// Initialize log file
void init_logs() {
    FILE *fp = fopen(LOG_FILE, "w");
    if (fp) {
        fprintf(fp, "==== Storage Allocator Logs ====\n");
        fclose(fp);
    }
}

// Log messages to a file
void log_message(const char *message) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp) {
        time_t now;
        time(&now);
        fprintf(fp, "[%s] %s\n", strtok(ctime(&now), "\n"), message);
        fclose(fp);
    }
}

// View logs
void view_logs() {
    char buffer[256];
    FILE *fp = fopen(LOG_FILE, "r");
    if (!fp) {
        printf("No logs found!\n");
        return;
    }

    printf("\n==== System Logs ====\n");
    while (fgets(buffer, sizeof(buffer), fp)) {
        printf("%s", buffer);
    }
    fclose(fp);
}

void cleanup_hosts() {
    printf("Cleaning up host resources...\n");
}