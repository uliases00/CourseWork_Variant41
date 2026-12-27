#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "archive.h"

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