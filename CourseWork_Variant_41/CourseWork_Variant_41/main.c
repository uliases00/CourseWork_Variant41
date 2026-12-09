#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_EVENTS 100
#define ARCHIVE_LIMIT 90

typedef struct {
    int h;
    int m;
    int node;
    int packages;
    int failures;
} Event;