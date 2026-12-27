#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "event.h"
#include "buffer.h"

#define MAX_EVENTS 100 //максимальное количество событий в буфере
#define ARCHIVE_LIMIT 90 //процент выполнения, при котором запускается архивация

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