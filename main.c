#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_EVENTS 100 //максимальный размер буфера - 100 событий
#define ARCHIVE_LIMIT 90 //порого архивации - 90%

typedef struct {
	int h;
	int m;
	int node;
	int packages;
	int failures;
} Event; //хранятся данные одного события

int readEvent(char* line, Event* event) {
	char extra;

	if (sscanf(line, "%d:%d %d %d %d %c", (*event).h, (*event).m, (*event).node, (*event).packages, (*event).failures, &extra) != 5) { //получает строку с сообщением и разбирает ее на 5 полей проверяет правильность времени
		return 0;
	}
	if ((*event).h < 0 || (*event).h > 23 || (*event).m < 0 || (*event).m > 59 || (*event).node < 0 || (*event).packages < 0 || (*event).failures < 0) { //проверяет правильность времени и проверяет, что остальные значения неотрицательные
		return 0;
	}
	return 1;
}

int isDuplicate(Event a, Event b) {
	return a.node == d.node && a.packages == b.packages && a.failures == b.failures; 
	//два события считаются одинаковыми, если node, packages и failures совпадают (время при проверке дубликатов не учитывается)
}

int removeDuplicates(Event buffer[], int count) {//перебирает все события в буфере
	int newCount = 0;

	for (int i = 0; i < count; i++) {//для каждого события проверяет, есть ли такое же среди уже оставленных
		int duplicate = 0;

		for (int j = 0; j < count; j++) {
			if (isDuplicate(buffer[i], buffer[j])) {
				duplicate = 1;
				break; //если совпадение найдено, событие не добавляется повторно
			}
		}
		if (!duplicate) { 
			buffer[newCount] = buffer[i];
			newCount++; //если совпадения нет, событие сохраняется
		}
	}
	return newCount; //возвращается новое количество уникальных событий
}

int findMaxPackages(Event buffer[], int count) { //проверяет, есть ли события в буфере
	if (count == 0) {
		return -1; //при отсутствии возвращает -1
	}

	int maxIndex = 0;

	for (int i = 1; i < count; i++) {
		if (buffer[i].packages > buffer[maxIndex].packages) { //сравнивает количество пакетов у всех событий
			maxIndex = i; //запоминает индекс событя с максимальным значением
		}
	}
	return maxIndex; //возвращает нацденный индекс
}

int compareTime(const void* a, const void* b) {
	const Event* first = (const Event*)a;
	const Event* second = (const Event*)b;

	int time1 = (*first).h * 60 + (*first).m; //время переводится в минуты от начала суток (10:30 переволится в 630 минут)
	int time2 = (*second).h * 60 + (*second).m;

	if (time1 < time2)
		return -1; //первое событие раньше второго
	if (time1 > time2)
		return 1; //первое событие позже второго

	return 0; //одинаковое время
}