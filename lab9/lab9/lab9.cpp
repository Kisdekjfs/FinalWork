#include <stdio.h>
#include <string.h>
#include <locale.h>
#define _CRT_SECURE_NO_WARNINGS

// Максимальное количество студентов
#define MAX_STUDENTS 10
#define NAME_LEN 30
#define GROUP_LEN 10

// Структура для хранения данных о студенте
typedef struct {
    char name[NAME_LEN];
    char group[GROUP_LEN]; 
    float average_score;
    int scholarship;
} Student;

// Структура для хранения таблицы
typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} StudentTable;

// Функция для ввода данных
void input_data(StudentTable* table) {
    int n;

    printf("Введите количество студентов (максимум %d): ", MAX_STUDENTS);
    scanf_s("%d", &n);

    // Проверка корректности количества
    if (n < 1 || n > MAX_STUDENTS) {
        printf("Некорректное количество студентов. Будут введены 3 студента.\n");
        n = 3;
    }

    table->count = n;

    // Очистка буфера ввода
    while (getchar() != '\n');

    printf("\n=== ВВОД ДАННЫХ ===\n");
    for (int i = 0; i < n; i++) {
        printf("\nСтудент №%d:\n", i + 1);

        printf("ФИО: ");
        fgets(table->students[i].name, NAME_LEN, stdin);
        // Удаляем символ новой строки
        table->students[i].name[strcspn(table->students[i].name, "\n")] = 0;

        printf("Группа: ");
        fgets(table->students[i].group, GROUP_LEN, stdin);
        table->students[i].group[strcspn(table->students[i].group, "\n")] = 0;

        printf("Средний балл: ");
        scanf_s("%f", &table->students[i].average_score);

        printf("Стипендия: ");
        scanf_s("%d", &table->students[i].scholarship);

        // Очистка буфера ввода
        while (getchar() != '\n');
    }
}

// Функция для вывода таблицы
void print_table(StudentTable* table, const char* title) {
    printf("\n%c", 218);
    for (int i = 0; i < 70; i++) printf("%c", 196);
    printf("%c\n", 191);

    printf("%c", 179);
    printf("%-70s", title);
    printf("%c\n", 179);

    printf("%c", 195);
    for (int i = 0; i < 70; i++) printf("%c", 196);
    printf("%c\n", 180);

    // Заголовки столбцов
    printf("%c %-20s %c %-10s %c %-12s %c %-10s %c\n",
        179, "ФИО",
        179, "Группа",
        179, "Средний балл",
        179, "Стипендия",
        179);

    printf("%c", 195);
    for (int i = 0; i < 70; i++) printf("%c", 196);
    printf("%c\n", 180);

    // Данные
    for (int i = 0; i < table->count1; i++) {
        printf("%c %-20s %c %-10s %c %-12.2f %c %-10d %c\n",
            179, table->students[i].name,
            179, table->students[i].group,
            179, table->students[i].average_score,
            179, table->students[i].scholarship,
            179);
    }

    printf("%c", 192);
    for (int i = 0; i < 70; i++) printf("%c", 196);
    printf("%c\n", 217);
}

// Функция для перестановки верхней и нижней строки
void swap_top_bottom(StudentTable* table) {
    if (table->count < 2) {
        printf("Недостаточно строк для перестановки!\n");
        return;
    }

    Student temp;
    // Сохраняем верхнюю строку
    memcpy(&temp, &table->students[0], sizeof(Student));
    // Копируем нижнюю в верхнюю
    memcpy(&table->students[0], &table->students[table->count - 1], sizeof(Student));
    // Копируем сохраненную верхнюю в нижнюю
    memcpy(&table->students[table->count - 1], &temp, sizeof(Student));

    printf("Верхняя и нижняя строки поменялись местами.\n");
}

// Функция с тестовыми данными (для демонстрации)
void demo_data(StudentTable* table) {
    table->count = 4;

    // Заполняем тестовыми данными
    strcpy(table->students[0].name, "Иванов И.И.");
    strcpy(table->students[0].group, "ИВТ-21-1");
    table->students[0].average_score = 4.5;
    table->students[0].scholarship = 2500;

    strcpy(table->students[1].name, "Петрова А.С.");
    strcpy(table->students[1].group, "ИВТ-21-2");
    table->students[1].average_score = 4.8;
    table->students[1].scholarship = 3000;

    strcpy(table->students[2].name, "Сидоров П.К.");
    strcpy(table->students[2].group, "ПИ-21-1");
    table->students[2].average_score = 3.9;
    table->students[2].scholarship = 1800;

    strcpy(table->students[3].name, "Козлова М.В.");
    strcpy(table->students[3].group, "ПИ-21-2");
    table->students[3].average_score = 4.2;
    table->students[3].scholarship = 2200;
}

int main() {
    if (count > 0)
    {
        printf("Первая переменная положительна.\n"); //проверка на положительность
    }
    setlocale(LC_ALL, "Russian");
    StudentTable table;
    int choice;

    printf("ПРОГРАММА ДЛЯ РАБОТЫ С ТАБЛИЦЕЙ СТУДЕНТОВ\n");
    printf("Структура данных: простая таблица (вариант N=3)\n");
    printf("Предметная область: Студенты\n\n");

    printf("Выберите способ заполнения данных:\n");
    printf("1 - Ввод с клавиатуры\n");
    printf("2 - Использовать демонстрационные данные\n");
    printf("Ваш выбор: ");
    scanf_s("%d", &choice);

    if (choice == 1) {
        input_data(&table);
    }
    else {
        demo_data(&table);
        printf("\nЗагружены демонстрационные данные (4 студента).\n");
    }

    // Вывод исходных данных
    print_table(&table, "ИСХОДНЫЕ ДАННЫЕ О СТУДЕНТАХ");

    // Перестановка верхней и нижней строк
    swap_top_bottom(&table);

    // Вывод результата преобразования
    print_table(&table, "ДАННЫЕ ПОСЛЕ ПЕРЕСТАНОВКИ ВЕРХНЕЙ И НИЖНЕЙ СТРОК");

    printf("\nПрограмма завершена.\n");

    return 0;
}
