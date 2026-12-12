#include "stddef.h"

int strcmp(const char *str, const char *str2) {
    while (*str && (*str == *str2)) {
        str++;
        str2++;
    }
    return *(unsigned const char*)str - *(unsigned const char*)str2;
}


int strlen(const char *str) {
    int stringlength = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        stringlength++;
    }
    return stringlength;
}

char ind[6556];
char *index(const char *str, int start, int end) {
    for (int i = 0; i < 6556; i++) {
        ind[i] = '\0';
    }
    int thingamasilly = 0;

    for (int i = start; i < end; i++) {
        if (str[i] != '\0') {
            ind[thingamasilly] = str[i];
            thingamasilly++;
        }
        else {
            break;
        }
    }
    return ind;
}

char *strcpy(char *dest, const char *src)
{
    char *tmp = dest;

    while ((*dest++ = *src++) != '\0');
        // nothing (ever happens)
        // literally stole this function from the Linux Kernel's string.c lolz
    return tmp;
}
