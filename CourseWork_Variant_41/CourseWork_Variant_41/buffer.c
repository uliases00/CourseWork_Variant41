#include <stdio.h>
#include <stdlib.h>
#include "buffer.h"
#include "archive.h"

int removeDuplicates(Event buffer[], int count) {
    int newCount = 0; //хранит количество уникальных записей

    for (int i = 0; i < count; i++) { //перебирает все события
        int duplicate = 0;

        for (int j = 0; j < newCount; j++) {
            if (isDuplicate(buffer[i], buffer[j])) {
                duplicate = 1;
                break; //если совпадение найдено, событие не добавляется повторно
            }
        }

        if (!duplicate) {
            buffer[newCount] = buffer[i];
            newCount++; //если совпадений нет, событие сохраняется
        }
    }

    return newCount; //возвращается новое количество уникальных событий
}

// Поиск события с максимальным количеством packages
int findMaxPackages(Event buffer[], int count) {
    if (count == 0) { //проверяет есть ли событие в буфере
        return -1; //при остутствии
    }

    int maxIndex = 0;

    for (int i = 1; i < count; i++) {
        if (buffer[i].packages > buffer[maxIndex].packages) { //сравнивает количество пакетов у всех событий
            maxIndex = i; //запоминает индекс события с  максимальным значением
        }
    }

    return maxIndex; //возвращает найденый индекс
}

// Сравнение событий по времени
int compareTime(const void* a, const void* b) {
    const Event* first = (const Event*)a;
    const Event* second = (const Event*)b;

    int time1 = first->h * 60 + first->m; //переводит время в минуты
    int time2 = second->h * 60 + second->m;

    if (time1 < time2) {
        return -1; //если первое событие раньше второго
    }

    if (time1 > time2) {
        return 1;//если первое событие позже второго
    }

    return 0; //если время одинаковое
}

// Обработка буфера
int processBuffer(Event buffer[], int* count,
    int* totalDuplicates, int* totalArchived) { //удаляет дубликаты, находит максимальное значение packages, сортирует записи по времени и записывает их в архив

    if (*count == 0) {
        return 1;
    }

    int oldCount = *count; //запоминает первоначальное количество записей

    *count = removeDuplicates(buffer, *count); //удаляет дубликаты 

    *totalDuplicates += oldCount - *count; //подсчитывает количество удаленных повторений

    printf("\nОбработка буфера:\n");
    printf("Записей до удаления дубликатов: %d\n", oldCount);
    printf("Удалено дубликатов: %d\n", oldCount - *count);

    int maxIndex = findMaxPackages(buffer, *count);

    if (maxIndex != -1) { //находит событие с максимальным количеством пакетов
        printf("Максимальное количество packages: %d\n",
            buffer[maxIndex].packages);

        printf("Время события: %02d:%02d\n",
            buffer[maxIndex].h,
            buffer[maxIndex].m);
    }

    qsort(buffer, *count, sizeof(Event), compareTime); //сортирует оставшиеся события по времени

    if (!writeArchive(buffer, *count)) {  //записывает события в архи
        return 0;
    }

    *totalArchived += *count;  //увеличивает счетчик архивированных событий

    printf("Записано в архив: %d\n", *count);

    *count = 0; //очищает буфер для дальнейшей работы

    return 1;
}