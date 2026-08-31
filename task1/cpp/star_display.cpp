#include "star_display.h"
#include "color_utils.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <array>
#include <sstream>

namespace StarDisplay
{

    // Константы для выравнивания
    const int TABLE_WIDTH = 51;      // Ширина таблицы (включая рамки)
    const int LEFT_INDENT = 3;       // Отступ слева

    std::array<std::array<std::string, 7>, 10> initDigitPatterns()
    {
        std::array<std::array<std::string, 7>, 10> patterns;

        // 0
        patterns[0] = {
            " *** ",
            "*   *",
            "*   *",
            "*   *",
            "*   *",
            "*   *",
            " *** "};

        // 1
        patterns[1] = {
            "  *  ",
            " **  ",
            "* *  ",
            "  *  ",
            "  *  ",
            "  *  ",
            "*****"};

        // 2
        patterns[2] = {
            " *** ",
            "*   *",
            "    *",
            "   * ",
            "  *  ",
            " *   ",
            "*****"};

        // 3
        patterns[3] = {
            " *** ",
            "*   *",
            "    *",
            "  ** ",
            "    *",
            "*   *",
            " *** "};

        // 4
        patterns[4] = {
            "*   *",
            "*   *",
            "*   *",
            "*****",
            "    *",
            "    *",
            "    *"};

        // 5
        patterns[5] = {
            "*****",
            "*    ",
            "*    ",
            "**** ",
            "    *",
            "*   *",
            " *** "};

        // 6
        patterns[6] = {
            " *** ",
            "*   *",
            "*    ",
            "**** ",
            "*   *",
            "*   *",
            " *** "};

        // 7
        patterns[7] = {
            "*****",
            "    *",
            "   * ",
            "  *  ",
            " *   ",
            "*    ",
            "*    "};

        // 8
        patterns[8] = {
            " *** ",
            "*   *",
            "*   *",
            " *** ",
            "*   *",
            "*   *",
            " *** "};

        // 9
        patterns[9] = {
            " *** ",
            "*   *",
            "*   *",
            " ****",
            "    *",
            "*   *",
            " *** "};

        return patterns;
    }

    std::array<std::string, 7> getDotPattern()
    {
        std::array<std::string, 7> dotPattern = {
            " ",
            " ",
            " ",
            " ",
            " ",
            " ",
            "*"};
        return dotPattern;
    }

    // Вспомогательная функция для центрирования текста
    std::string centerText(const std::string& text, int width, char fill = ' ')
    {
        if (static_cast<int>(text.length()) >= width)
            return text;
        
        int padding = (width - static_cast<int>(text.length())) / 2;
        return std::string(padding, fill) + text + std::string(width - text.length() - padding, fill);
    }

    void printDateAsStars(int day, int month, int year, int colorCode)
    {
        if (!ColorUtils::isValidColorCode(colorCode))
            colorCode = 1;

        auto patterns = initDigitPatterns();
        auto dotPattern = getDotPattern();

        std::string dayStr = (day < 10) ? "0" + std::to_string(day) : std::to_string(day);
        std::string monthStr = (month < 10) ? "0" + std::to_string(month) : std::to_string(month);
        std::string yearStr = std::to_string(year);
        std::string fullDate = dayStr + "." + monthStr + "." + yearStr;

        ColorUtils::setConsoleColor(colorCode);
        
        std::cout << "\n";

        // Заголовок "ДАТА"
        std::cout << std::string(LEFT_INDENT, ' ') 
                  << centerText("ДАТА", TABLE_WIDTH) << "\n";
        
        // Верхняя разделительная линия
        std::cout << std::string(LEFT_INDENT, ' ') 
                  << std::string(TABLE_WIDTH, '=') << "\n";

        // Вывод даты звёздочками
        for (int row = 0; row < 7; ++row)
        {
            std::ostringstream line;
            line << std::string(LEFT_INDENT, ' ');
            
            for (char ch : fullDate)
            {
                if (ch == '.')
                    line << dotPattern[row] << " ";
                else if (ch >= '0' && ch <= '9')
                {
                    int digit = ch - '0';
                    line << patterns[digit][row] << " ";
                }
            }
            
            // Центрируем каждую строку с датой
            std::string lineStr = line.str();
            std::cout << centerText(lineStr, TABLE_WIDTH + LEFT_INDENT + 2) << "\n";
        }

        // Нижняя разделительная линия
        std::cout << std::string(LEFT_INDENT, ' ') 
                  << std::string(TABLE_WIDTH, '=') << "\n\n";

        ColorUtils::resetConsoleColor();
    }

    void printInfoTable(int day, int month, int year,
                        const std::string &dayOfWeek,
                        int age, bool isLeap, int colorCode)
    {
        if (!ColorUtils::isValidColorCode(colorCode))
            colorCode = 1;

        std::string dateStr = std::to_string(day) + "." +
                              std::to_string(month) + "." +
                              std::to_string(year);
        std::string leapStr = isLeap ? "Да" : "Нет";
        std::string ageStr = std::to_string(age) + " лет";

        ColorUtils::setConsoleColor(colorCode);

        // Пустая строка перед блоком
        std::cout << "\n";

        // Верхняя граница
        std::cout << std::string(LEFT_INDENT, ' ') 
                  << "*" << std::string(TABLE_WIDTH - 2, '*') << "*\n";

        // Заголовок (центрированный)
        std::cout << std::string(LEFT_INDENT, ' ') << "*" 
                  << centerText("ПОЛУЧЕННАЯ ИНФОРМАЦИЯ", TABLE_WIDTH - 2)
                  << "*\n";

        // Разделительная линия
        std::cout << std::string(LEFT_INDENT, ' ') 
                  << "*" << std::string(TABLE_WIDTH - 2, '*') << "*\n";

        
        // Строки с данными (значения выравниваются по правому краю)
        auto printRow = [&](const std::string& label, const std::string& value) {
            // Вычисляем длину метки с двоеточием
            std::string labelWithColon = label + ": ";
            int labelWidth = static_cast<int>(labelWithColon.length());
            
            // Доступная ширина для значения
            int valueWidth = TABLE_WIDTH - 4 - labelWidth;
            
            // Формируем строку: метка + значение (значения выравниваются по правому краю)
            std::cout << std::string(LEFT_INDENT, ' ') << "* " 
                      << labelWithColon
                      << std::right << std::setw(valueWidth) << value
                      << " *\n";
        };

        printRow("ДАТА РОЖДЕНИЯ", dateStr);
        printRow("ДЕНЬ НЕДЕЛИ", dayOfWeek);
        printRow("ВИСОКОСНЫЙ", leapStr);
        printRow("ТЕКУЩИЙ ВОЗРАСТ", ageStr);

        // Нижняя граница
        std::cout << std::string(LEFT_INDENT, ' ') 
                  << "*" << std::string(TABLE_WIDTH - 2, '*') << "*\n\n";

        ColorUtils::resetConsoleColor();
    }

} // namespace StarDisplay