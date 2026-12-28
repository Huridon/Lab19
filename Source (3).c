#define _CRT_SECURE_NO_WARNINGS
#define STR_LEN 50
#define MAX_PLAYERS 20
#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef struct {
    char surname[STR_LEN];
    int birth_day;
    int birth_month;
    int birth_year;
    char club[STR_LEN];
    char position[STR_LEN];
    int games;
    char birthplace[STR_LEN];
} Footballer;

double f_tab(double x);
int task1_numbers();
int task2_tabulate();
int writefile(char* fname, Footballer* arr, int size);

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

    printf("--- ЗАДАНИЕ 1 ---\n");
    task1_numbers();

    printf("\n--- ЗАДАНИЕ 2 ---\n");
    task2_tabulate();

    printf("\n--- ЗАДАНИЕ 3 (Вариант 21) ---\n");
    int n, i;
    Footballer list[MAX_PLAYERS];

    printf("Введите количество футболистов (от 1 до %d): ", MAX_PLAYERS);
    scanf("%d", &n);
    if (n <= 0 || n > MAX_PLAYERS)
    {
        printf("Ошибка: некорректное количество записей!\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nФутболист %d:\n", i + 1);
        printf("Фамилия (без пробелов): ");
        scanf("%49s", list[i].surname);
        printf("Дата рождения (день месяц год через пробел): ");
        scanf("%d %d %d", &list[i].birth_day, &list[i].birth_month, &list[i].birth_year);
        printf("Клуб (без пробелов): ");
        scanf("%49s", list[i].club);
        printf("Амплуа (без пробелов, например Защитник): ");
        scanf("%49s", list[i].position);
        printf("Количество игр: ");
        scanf("%d", &list[i].games);
        printf("Место рождения (без пробелов): ");
        scanf("%49s", list[i].birthplace);
    }

    if (writefile("footballers.txt", list, n))
    {
        printf("\nДанные успешно записаны в файл footballers.txt\n");
    }

    return 0;
}

double f_tab(double x)
{
    if (x > 1.0)
    {
        return sqrt(tan(x * x - 1.0));
    }
    else if (x >= 0.0 && x <= 1.0)
    {
        return -2.0 * x;
    }
    else
    {
        return exp(cos(x));
    }
}

int task1_numbers()
{
    char fname[] = "number.txt";
    FILE* out;

    puts("Создание файла number.txt");
    if ((out = fopen(fname, "wt")) == NULL)
    {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }
    fprintf(out, "%d\n", 5);
    fclose(out);

    if ((out = fopen(fname, "at")) == NULL)
    {
        printf("Ошибка открытия файла для дозаписи\n");
        return 0;
    }
    fprintf(out, "%.2f\n", 12.56);
    fclose(out);

    printf("Числа 5 и 12.56 записаны в %s построчно.\n", fname);
    return 1;
}

int task2_tabulate()
{
    double a, b, h, x;
    int mode;
    FILE* out;

    printf("Выберите действие: 1 - запись в новый файл, 2 - дозапись в существующий: ");
    scanf("%d", &mode);

    if (mode == 1)
    {
        out = fopen("temp.txt", "wt");
    }
    else if (mode == 2)
    {
        out = fopen("temp.txt", "at");
    }
    else
    {
        printf("Ошибка: неверный режим!\n");
        return 0;
    }

    if (out == NULL)
    {
        printf("Ошибка открытия файла temp.txt!\n");
        return 0;
    }

    printf("Введите начало интервала a, конец b и шаг h: ");
    scanf("%lf %lf %lf", &a, &b, &h);

    if (h <= 0 || a > b)
    {
        printf("Ошибка: некорректный интервал или шаг!\n");
        fclose(out);
        return 0;
    }

    fprintf(out, "-----------------------------\n");
    for (x = a; x <= b + h / 1000.0; x += h)
    {
        if (x > 1.0 && tan(x * x - 1.0) < 0.0)
        {
            fprintf(out, "x = %6.2lf | не входит в ОДЗ\n", x);
        }
        else
        {
            fprintf(out, "x = %6.2lf | y = %10.4lf\n", x, f_tab(x));
        }
    }
    fprintf(out, "-----------------------------\n");

    fclose(out);
    printf("Таблица успешно сохранена в temp.txt\n");
    return 1;
}

int writefile(char* fname, Footballer* arr, int size)
{
    FILE* out;
    int i;

    if ((out = fopen(fname, "wt")) == NULL)
    {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    for (i = 0; i < size; i++)
    {
        fprintf(out, "Фамилия:%s Дата:%02d.%02d.%d Клуб:%s Амплуа:%s Игры:%d Место:%s\n",
            arr[i].surname,
            arr[i].birth_day, arr[i].birth_month, arr[i].birth_year,
            arr[i].club, arr[i].position, arr[i].games, arr[i].birthplace);
    }

    fclose(out);
    return 1;
}