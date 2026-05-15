#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_FILE "/var/log/dmesg"
#define BUFFER_SIZE 1024

int main() {

    FILE *file;
    char line[BUFFER_SIZE];

    file = fopen(LOG_FILE, "r");

    if (file == NULL) {
        printf("Failed to open kernel log file.\n");
        return 1;
    }

    printf("Kernel Log Parser\n");
    printf("----------------------------------------\n");

    while (fgets(line, sizeof(line), file)) {

        if (strstr(line, "error") ||
            strstr(line, "fail") ||
            strstr(line, "panic") ||
            strstr(line, "warning")) {

            printf("[ALERT] %s", line);
        }
    }

    fclose(file);

    return 0;
}
