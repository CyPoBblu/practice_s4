#include "date_utils.h"
#include "star_display.h"
#include "color_utils.h"
#include <iostream>
#include <climits>
#include <locale>

#ifdef _WIN32
#include <windows.h>
#include <cstdlib>
#endif

void setupConsoleEncoding()
{
#ifdef _WIN32
    // Меняем кодовую страницу консоли на Windows-1251
    system("chcp 1251 > nul");

    // Устанавливаем кодовую страницу через WinAPI
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#endif

    // Устанавливаем локаль
    std::setlocale(LC_ALL, "ru_RU.1251");
    std::ios_base::sync_with_stdio(false);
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

int main()
{
    setupConsoleEncoding();

    // Включаем поддержку ANSI-цветов (на Windows)
    ColorUtils::enableAnsiSupport();

    std::cout << "\n========================================\n";
    std::cout << "   ЗАДАЙТЕ ДАТУ ДЛЯ РАБОТЫ   \n";
    std::cout << "========================================\n\n";

    int day, month, year;

    DateUtils::inputBirthDate(day, month, year);

    std::string dayOfWeek = DateUtils::getDayOfWeek(day, month, year);
    bool isLeap = DateUtils::isLeapYear(year);
    int age = DateUtils::calculateAge(day, month, year);

    int colorChoice = 1; // Зеленый по умолчанию

    // Вывод таблицы с информацией
    StarDisplay::printInfoTable(day, month, year, dayOfWeek, age, isLeap, colorChoice);

    // Вывод даты звёздочками
    StarDisplay::printDateAsStars(day, month, year, colorChoice);

    clearInputBuffer();

    std::cout << "   Программа завершена. Нажмите Enter для выхода...";
    std::cin.get();

    return 0;
}