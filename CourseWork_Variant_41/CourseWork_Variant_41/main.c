#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_EVENTS 100 //максимальное количество событий в буфере
#define ARCHIVE_LIMIT 90 //процент выполнения, при котором запускается архивация

typedef struct {
    int h; //часы
    int m; //минуты
    int node; //номер узла
    int packages; //количество пакетов
    int failures;//количество ошибок
} Event;

int readEvent(char* line, Event* event);
int isDuplicate(Event a, Event b);
int removeDuplicates(Event buffer[], int count);
int findMaxPackages(Event buffer[], int count);
int compareTime(const void* a, const void* b);
int writeArchive(Event buffer[], int count);
int processBuffer(Event buffer[], int* count, int* totalDuplicates, int* totalArchived);

int main() {
    setlocale(LC_CTYPE, ".UTF-8");

    Event buffer[MAX_EVENTS];

    int count = 0;
    int totalReceived = 0; //количество полученных корректных сообщений
    int totalDuplicates = 0; //количество удаленных дубликатов
    int totalArchived = 0; //количество записей, сохраненных в архив
    int invalidLines = 0;

    char line[256];

    FILE* input = fopen("input.txt", "r"); //открывает файл с исходным сообщением

    if (input == NULL) {
        printf("Ошибка! Не удалось открыть input.txt\n");
        return 1;
    }

    printf("Сервис обновлений запущен.\n");

    while (fgets(line, sizeof(line), input) != NULL) { //построчно считываеи информацию из файла
        Event event;

        if (!readEvent(line, &event)) {
            printf("Некорректное сообщение: %s", line);
            invalidLines++; 
            continue;
        }

        buffer[count] = event;
        count++; //после каждой успешной проверки запись добавляется в буфер

        totalReceived++;

        if (count >= MAX_EVENTS * ARCHIVE_LIMIT / 100) { //проверяет заполнения буфера на 90%
            printf("\nДостигнуто заполнение буфера на 90%%.\n");

            if (!processBuffer(buffer, &count,
                &totalDuplicates, &totalArchived)) { //если условие выполняется, запускается функция processBuffer()

                fclose(input);
                printf("Ошибка обработки буфера.\n");
                return 1;
            }
        }
    }

    fclose(input);

    if (count > 0) {
        printf("\nОбработка оставшихся записей.\n");

        if (!processBuffer(buffer, &count,
            &totalDuplicates, &totalArchived)) {

            printf("Ошибка записи оставшихся записей.\n");
            return 1;
        }
    }

    printf("\n========== ИТОГИ РАБОТЫ ==========\n");

    printf("Получено сообщений: %d\n", totalReceived);
    printf("Некорректных сообщений: %d\n", invalidLines);
    printf("Удалено дубликатов: %d\n", totalDuplicates);
    printf("Архивировано записей: %d\n", totalArchived);

    printf("Архив сохранен в archive.txt\n");
    printf("\nРабота программы завершена.\n");

    return 0;
}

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

// Удаление дубликатов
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

// Запись событий в архив
int writeArchive(Event buffer[], int count) {
    FILE* file = fopen("archive.txt", "a"); //отвечает за запись обработанных данных в файл archive.txt

    if (file == NULL) {
        printf("Ошибка открытия файла архива!\n"); //если файл не удалочь открыть, сообщает об ошибке
        return 0;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%02d:%02d %d %d %d\n",
            buffer[i].h,
            buffer[i].m,
            buffer[i].node,
            buffer[i].packages,
            buffer[i].failures); //записывает данные о каждом событии из буфера
    }

    fclose(file); //закрывает файл после заверении записи

    return 1; //если запись прошла успешно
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