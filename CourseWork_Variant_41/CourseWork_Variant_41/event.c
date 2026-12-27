#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "event.h"

// Чтение и проверка одного события
int readEvent(char* line, Event* event) { //указывает на строку и на стркутуру, в которую записываются данные
    char extra;

    if (sscanf(line, "%d:%d %d %d %d %c",
        &event->h,
        &event->m,
        &event->node,
        &event->packages,
        &event->failures,
        &extra) != 5) { //полуачает строку с сообщением и разбивает ее на 5 полей

        return 0;
    }

    if (event->h < 0 || event->h > 23 ||
        event->m < 0 || event->m > 59 ||
        event->node < 0 ||
        event->packages < 0 ||
        event->failures < 0) { //проверяет, что остальные значения неотрицательные

        return 0; //если сообщение неправильное
    }

    return 1; //если сообщение правильное
}

// Проверка двух событий на совпадение всех полей
int isDuplicate(Event a, Event b) { //проверет, являются ли две записи дубликатами
    return a.h == b.h &&
        a.m == b.m &&
        a.node == b.node &&
        a.packages == b.packages &&
        a.failures == b.failures;
}