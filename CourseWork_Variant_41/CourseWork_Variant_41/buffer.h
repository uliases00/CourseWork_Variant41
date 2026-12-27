#ifndef BUFFER_H
#define BUFFER_H

#include "event.h"

int removeDuplicates(Event buffer[], int count);
int findMaxPackages(Event buffer[], int count);
int compareTime(const void* a, const void* b);

int processBuffer(Event buffer[], int* count, int* totalDuplicates, int* totalArchived);

#endif