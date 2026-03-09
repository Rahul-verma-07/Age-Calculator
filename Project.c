#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct
{
    int day;
    int month;
    int year;
} date;

int isLeap(int year);
int daysInMonth(int month, int year);
int validDate(date d);
void clear_screen(void);

int main()
{
    clear_screen();

    date birth_date, current_date;

    /* Get current system date */
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    current_date.day = t->tm_mday;
    current_date.month = t->tm_mon + 1;
    current_date.year = t->tm_year + 1900;

    printf("Today's Date: %02d/%02d/%d\n\n",
           current_date.day,
           current_date.month,
           current_date.year);

    printf("Enter Birth Day: ");
    scanf("%d", &birth_date.day);

    printf("Enter Birth Month: ");
    scanf("%d", &birth_date.month);

    printf("Enter Birth Year: ");
    scanf("%d", &birth_date.year);

    if (!validDate(birth_date))
    {
        printf("\nInvalid birth date entered.\n");
        return 1;
    }

    if (birth_date.year > current_date.year ||
       (birth_date.year == current_date.year &&
        birth_date.month > current_date.month) ||
       (birth_date.year == current_date.year &&
        birth_date.month == current_date.month &&
        birth_date.day > current_date.day))
    {
        printf("\nBirth date cannot be in the future.\n");
        return 1;
    }

    int d1 = birth_date.day;
    int m1 = birth_date.month;
    int y1 = birth_date.year;

    int d2 = current_date.day;
    int m2 = current_date.month;
    int y2 = current_date.year;

    if (d2 < d1)
    {
        m2--;

        if (m2 == 0)
        {
            m2 = 12;
            y2--;
        }

        d2 += daysInMonth(m2, y2);
    }

    int days = d2 - d1;

    if (m2 < m1)
    {
        m2 += 12;
        y2--;
    }

    int months = m2 - m1;
    int years = y2 - y1;

    printf("\nYour Age is: %d years, %d months, %d days\n",
           years, months, days);

    return 0;
}

void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int isLeap(int year)
{
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        return 1;
    return 0;
}

int daysInMonth(int month, int year)
{
    switch (month)
    {
    case 1: return 31;
    case 2: return isLeap(year) ? 29 : 28;
    case 3: return 31;
    case 4: return 30;
    case 5: return 31;
    case 6: return 30;
    case 7: return 31;
    case 8: return 31;
    case 9: return 30;
    case 10: return 31;
    case 11: return 30;
    case 12: return 31;
    default: return 0;
    }
}

int validDate(date d)
{
    if (d.year < 1 || d.month < 1 || d.month > 12)
        return 0;

    int dim = daysInMonth(d.month, d.year);

    if (d.day < 1 || d.day > dim)
        return 0;

    return 1;
}