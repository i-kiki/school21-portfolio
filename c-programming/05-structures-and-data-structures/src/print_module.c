#include "print_module.h"

#include <stdio.h>
#include <time.h>

char print_char(char ch) {
    putchar(ch);
    return ch;
}

void print_log(char (*print)(char), char* message) {
    time_t t = time(NULL);
    struct tm* tm_info = localtime(&t);
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "%s %02d:%02d:%02d %s\n", Log_prefix, tm_info->tm_hour, tm_info->tm_min,
             tm_info->tm_sec, message);

    int i = 0;
    while (buffer[i] != '\0') {
        print(buffer[i]);
        i++;
    }
}