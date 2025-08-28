#include <stdio.h>
#include <stdlib.h>
#include "../include/storage.h"
#include "../include/utils.h"

void free_storage(char *ip) {
    printf("Freeing storage from %s...\n", ip);
    char log_msg[100];
    sprintf(log_msg, "Freed storage from %s", ip);
    log_message(log_msg);
}
