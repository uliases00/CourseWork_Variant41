#ifndef EVENT_H
#define EVENT_H

typedef struct {
    int h; //часы
    int m; //минуты
    int node; //номер узла
    int packages; //количество пакетов
    int failures;//количество ошибок
} Event;

int readEvent(char* line, Event* event);
int isDuplicate(Event a, Event b);

#endif
