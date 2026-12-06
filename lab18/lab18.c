#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <time.h>

#define MAXGRUZ 10
#define WINW 80
#define WINH 10

typedef struct
{
    float x;
    float y;
    char name;
} Point;

typedef struct
{
    char marka[30];
    char proizv[40];
    float gruzop;
    int godvyp;
    int rden;
    int rmes;
    int rgod;
} Gruzovik;

int put_point(Point z);
float dist(Point z, Point w);
Point seredina(Point z, Point w);
int chetvert(Point z);
int centerline(char res[], const char text[]);
int checkdata(int d, int m, int y, int tekyear);
int bolshegoda(Gruzovik g, int ty, int tm, int td);

int main()
{
    int choice, i, n, found, ty, tm, td;
    Point p1, p2, mid;

    time_t t;
    struct tm* mytime = NULL;
    char msg1[120], msg2[120], line1[200], line2[200], border[WINW + 1];
    const char* mesnames[12] = {
        "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря"
    };

    Gruzovik one;
    Gruzovik trucks[MAXGRUZ];

    setlocale(LC_ALL, ".UTF8");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА 18 (СТРУКТУРЫ) =====\n");
        printf("1 - Задание 1 (Точки на плоскости)\n");
        printf("2 - Задание 2 (Текущее время, п.3 и окно 80x10)\n");
        printf("3 - Задание 3 (Одна структура «Грузовик»)\n");
        printf("4 - ДЗ / Вариант 15 (Массив грузовиков: рег. > 1 года и груз. > 3 т)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 0;
        }

        if (choice >= 2 && choice <= 4)
        {
            t = time(NULL);
            mytime = localtime(&t);
            if (mytime == NULL)
            {
                printf("Не удалось получить системное время.\n");
                continue;
            }
            ty = mytime->tm_year + 1900;
            tm = mytime->tm_mon + 1;
            td = mytime->tm_mday;
        }

        switch (choice)
        {
        case 1:
            printf("\nВведите первую точку (имя x y): ");
            if (scanf(" %c %f %f", &p1.name, &p1.x, &p1.y) != 3)
            {
                printf("Ошибка ввода первой точки.\n");
                break;
            }
            printf("Введите вторую точку (имя x y): ");
            if (scanf(" %c %f %f", &p2.name, &p2.x, &p2.y) != 3)
            {
                printf("Ошибка ввода второй точки.\n");
                break;
            }

            printf("\n");
            put_point(p1);
            put_point(p2);

            printf("Расстояние между точками: %.2f\n", dist(p1, p2));
            mid = seredina(p1, p2);
            printf("Середина отрезка: ");
            put_point(mid);
            break;

        case 2:
            sprintf(msg1, " Московское время %02d:%02d:%02d ",
                mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
            sprintf(msg2, " Сегодня %d %s ", td, mesnames[mytime->tm_mon]);

            for (i = 0; i < WINW; i++)
            {
                border[i] = '*';
            }
            border[WINW] = '\0';

            if (centerline(line1, msg1) == 0 || centerline(line2, msg2) == 0)
            {
                printf("Сообщение слишком длинное для окна.\n");
                break;
            }

            printf("\n");
            for (i = 1; i <= WINH; i++)
            {
                if (i == 4)
                {
                    printf("%s\n", line1);
                }
                else if (i == 6)
                {
                    printf("%s\n", line2);
                }
                else
                {
                    printf("%s\n", border);
                }
            }
            break;

        case 3:
            printf("\nВведите марку автомобиля: ");
            if (scanf(" %29[^\n]", one.marka) != 1)
            {
                printf("Ошибка ввода марки.\n");
                break;
            }
            printf("Введите производителя: ");
            if (scanf(" %39[^\n]", one.proizv) != 1)
            {
                printf("Ошибка ввода производителя.\n");
                break;
            }
            printf("Введите грузоподъемность (т): ");
            if (scanf("%f", &one.gruzop) != 1 || one.gruzop <= 0.0f)
            {
                printf("Ошибка ввода грузоподъемности.\n");
                break;
            }
            printf("Введите год выпуска: ");
            if (scanf("%d", &one.godvyp) != 1 || one.godvyp < 1900 || one.godvyp > ty)
            {
                printf("Некорректный год выпуска.\n");
                break;
            }
            printf("Введите дату регистрации (день месяц год): ");
            if (scanf("%d %d %d", &one.rden, &one.rmes, &one.rgod) != 3 ||
                checkdata(one.rden, one.rmes, one.rgod, ty) == 0)
            {
                printf("Некорректная дата регистрации.\n");
                break;
            }

            printf("\n--- Карточка грузовика ---\n");
            printf("Марка: %s\n", one.marka);
            printf("Производитель: %s\n", one.proizv);
            printf("Грузоподъемность: %.2f т\n", one.gruzop);
            printf("Год выпуска: %d\n", one.godvyp);
            printf("Дата регистрации: %02d.%02d.%04d\n", one.rden, one.rmes, one.rgod);
            break;

        case 4:
            printf("\nВведите количество грузовиков (5..%d): ", MAXGRUZ);
            if (scanf("%d", &n) != 1 || n < 5 || n > MAXGRUZ)
            {
                printf("Ошибка: количество записей должно быть от 5 до %d\n", MAXGRUZ);
                break;
            }

            for (i = 0; i < n; i++)
            {
                printf("\nГрузовик %d:\n", i + 1);
                printf("Марка автомобиля: ");
                if (scanf(" %29[^\n]", trucks[i].marka) != 1)
                {
                    printf("Ошибка ввода марки.\n");
                    break;
                }
                printf("Производитель: ");
                if (scanf(" %39[^\n]", trucks[i].proizv) != 1)
                {
                    printf("Ошибка ввода производителя.\n");
                    break;
                }
                printf("Грузоподъемность (т): ");
                if (scanf("%f", &trucks[i].gruzop) != 1 || trucks[i].gruzop <= 0.0f)
                {
                    printf("Ошибка ввода грузоподъемности.\n");
                    break;
                }
                printf("Год выпуска: ");
                if (scanf("%d", &trucks[i].godvyp) != 1 || trucks[i].godvyp < 1900 || trucks[i].godvyp > ty)
                {
                    printf("Некорректный год выпуска.\n");
                    break;
                }
                printf("Дата регистрации (день месяц год): ");
                if (scanf("%d %d %d", &trucks[i].rden, &trucks[i].rmes, &trucks[i].rgod) != 3 ||
                    checkdata(trucks[i].rden, trucks[i].rmes, trucks[i].rgod, ty) == 0)
                {
                    printf("Некорректная дата регистрации.\n");
                    break;
                }
            }
            if (i < n)
            {
                break;
            }

            printf("\nГрузовики, зарегистрированные более года назад и с грузоподъемностью > 3 т:\n");
            found = 0;
            for (i = 0; i < n; i++)
            {
                if (bolshegoda(trucks[i], ty, tm, td) && trucks[i].gruzop > 3.0f)
                {
                    printf("- %s (%s) | Выпуск: %d | Груз.: %.2f т | Рег.: %02d.%02d.%04d\n",
                        trucks[i].marka, trucks[i].proizv, trucks[i].godvyp,
                        trucks[i].gruzop, trucks[i].rden, trucks[i].rmes, trucks[i].rgod);
                    found = 1;
                }
            }
            if (found == 0)
            {
                printf("Подходящих грузовиков не найдено.\n");
            }
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню.\n");
            break;
        }
    } while (choice != 0);

    return 0;
}

int put_point(Point z)
{
    int q;

    q = chetvert(z);
    printf("point %c (%.1f, %.1f): ", z.name, z.x, z.y);
    if (q == 0)
    {
        printf("на оси координат\n");
    }
    else
    {
        printf("четверть %d\n", q);
    }
    return 0;
}

float dist(Point z, Point w)
{
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point seredina(Point z, Point w)
{
    Point m;

    m.name = 'M';
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    return m;
}

int chetvert(Point z)
{
    if (z.x > 0 && z.y > 0)
    {
        return 1;
    }
    if (z.x < 0 && z.y > 0)
    {
        return 2;
    }
    if (z.x < 0 && z.y < 0)
    {
        return 3;
    }
    if (z.x > 0 && z.y < 0)
    {
        return 4;
    }
    return 0;
}

int centerline(char res[], const char text[])
{
    int symbols, i, left, right, pos;

    symbols = 0;
    for (i = 0; text[i] != '\0'; i++)
    {
        if (((unsigned char)text[i] & 0xC0) != 0x80)
        {
            symbols++;
        }
    }
    if (symbols > WINW)
    {
        return 0;
    }

    left = (WINW - symbols) / 2;
    right = WINW - symbols - left;
    pos = 0;

    for (i = 0; i < left; i++)
    {
        res[pos++] = '*';
    }
    for (i = 0; text[i] != '\0'; i++)
    {
        res[pos++] = text[i];
    }
    for (i = 0; i < right; i++)
    {
        res[pos++] = '*';
    }
    res[pos] = '\0';
    return 1;
}

int checkdata(int d, int m, int y, int tekyear)
{
    return (m >= 1 && m <= 12 && d >= 1 && d <= 31 && y >= 1900 && y <= tekyear);
}

int bolshegoda(Gruzovik g, int ty, int tm, int td)
{
    if (ty - g.rgod > 1)
    {
        return 1;
    }
    if (ty - g.rgod == 1)
    {
        if (tm > g.rmes || (tm == g.rmes && td > g.rden))
        {
            return 1;
        }
    }
    return 0;
}