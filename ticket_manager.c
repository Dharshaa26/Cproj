#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define TICKET_FILE "../tickets.txt"

void decode(char *src, char *dest) {
    for (; *src != '\0'; src++, dest++) {
        if (*src == '+') *dest = ' ';
        else if (*src == '%' && src[1] && src[2]) {
            sscanf(src + 1, "%2x", (unsigned int *)dest);
            src += 2;
        } else {
            *dest = *src;
        }
    }
    *dest = '\0';
}

int main() {
    char *len_str = getenv("CONTENT_LENGTH");
    int len = len_str ? atoi(len_str) : 0;
    char data[MAX_LEN] = {0};
    char name[100] = {0}, issue[500] = {0}, decoded[MAX_LEN] = {0};

    if (len > 0 && len < MAX_LEN) {
        fread(data, 1, len, stdin);
        decode(data, decoded);
        sscanf(decoded, "name=%[^&]&issue=%[^
]", name, issue);

        FILE *file = fopen(TICKET_FILE, "a");
        if (file) {
            fprintf(file, "Name: %s\nIssue: %s\n\n", name, issue);
            fclose(file);
        }
    }

    printf("Content-Type: text/html\n\n");
    printf("<html><body><h2>Ticket Submitted</h2><p>Thank you, %s.</p></body></html>", name);
    return 0;
}
