#include "date_utils.h"
#include <iostream>
#include <ctime>
#include <string>
#include <climits>

namespace DateUtils
{

    bool isLeapYear(int year)
    {
        if (year <= 0)
            return false;
        return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    }

    bool isValidDate(int day, int month, int year)
    {
        if (year <= 0 || month < 1 || month > 12 || day < 1)
        {
            return false;
        }

        const int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

        int maxDay = daysInMonth[month];
        if (month == 2 && isLeapYear(year))
        {
            maxDay = 29;
        }

        return day <= maxDay;
    }

    std::string getDayOfWeek(int day, int month, int year)
    {
        const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};

        if (month < 3)
        {
            year -= 1;
        }

        int dayOfWeek = (year + year / 4 - year / 100 + year / 400 + t[month - 1] + day) % 7;

        const std::string daysOfWeek[] = {
            "Воскресенье", "Понедельник", "Вторник",
            "Среда", "Четверг", "Пятница", "Суббота"};

        return daysOfWeek[dayOfWeek];
    }

    void getCurrentDate(int &day, int &month, int &year)
    {
        std::time_t now = std::time(nullptr);
        std::tm *localTime = std::localtime(&now);

        day = localTime->tm_mday;
        month = localTime->tm_mon + 1;
        year = localTime->tm_year + 1900;
    }

    int calculateAge(int day, int month, int year)
    {
        int currentDay, currentMonth, currentYear;
        getCurrentDate(currentDay, currentMonth, currentYear);

        int age = currentYear - year;

        if (currentMonth < month || (currentMonth == month && currentDay < day))
        {
            age--;
        }

        return age;
    }

    void clearInputBuffer()
    {
        std::cin.clear();
        while (std::cin.get() != '\n')
        {
            if (std::cin.eof())
                break;
        }
    }

    void inputBirthDate(int &day, int &month, int &year)
    {
        bool valid = false;

        while (!valid)
        {
            std::cout << "Введите день рождения (1-31): ";
            std::cin >> day;

            if (std::cin.fail() || day < 1 || day > 31)
            {
                clearInputBuffer();
                std::cout << "Ошибка: введите число от 1 до 31.\n";
                continue;
            }

            std::cout << "Введите месяц рождения (1-12): ";
            std::cin >> month;

            if (std::cin.fail() || month < 1 || month > 12)
            {
                clearInputBuffer();
                std::cout << "Ошибка: введите число от 1 до 12.\n";
                continue;
            }

            std::cout << "Введите год рождения (например, 1990): ";
            std::cin >> year;

            if (std::cin.fail() || year <= 0)
            {
                clearInputBuffer();
                std::cout << "Ошибка: введите положительное число для года.\n";
                continue;
            }

            int currentDay, currentMonth, currentYear;
            getCurrentDate(currentDay, currentMonth, currentYear);

            if (year > currentYear || (year == currentYear && month > currentMonth) ||
                (year == currentYear && month == currentMonth && day > currentDay))
            {
                std::cout << "Ошибка: дата рождения не может быть в будущем.\n";
                continue;
            }

            if (isValidDate(day, month, year))
            {
                valid = true;
            }
            else
            {
                std::cout << "Ошибка: неверная дата. Проверьте введённые значения.\n";
            }
        }
    }

} // namespace DateUtils