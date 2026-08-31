#include "color_utils.h"
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace ColorUtils
{

#ifdef _WIN32
    static bool g_ansiSupported = false;
#endif

    void enableAnsiSupport()
    {
#ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode))
        {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            if (SetConsoleMode(hOut, dwMode))
                g_ansiSupported = true;
        }
#else
        // На не-Windows ничего не делаем – ANSI поддерживается всегда
#endif
    }

    void setConsoleColor(int colorCode)
    {
        std::string code;
        switch (colorCode)
        {
        case 1: code = "32"; break; // Зеленый
        case 2: code = "31"; break; // Красный
        case 3: code = "34"; break; // Синий
        case 4: code = "33"; break; // Желтый
        case 5: code = "37"; break; // Белый (яркий)
        case 6: code = "35"; break; // Фиолетовый/Magenta
        default: code = "0"; break; // Сброс (не используется)
        }

#ifdef _WIN32
        if (g_ansiSupported)
        {
            std::cout << "\033[" << code << "m";
        }
        else
        {
            // Fallback на старый метод (для старых Windows)
            HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
            WORD colorAttr = 7;
            switch (colorCode)
            {
            case 1: colorAttr = 10; break;
            case 2: colorAttr = 12; break;
            case 3: colorAttr = 9; break;
            case 4: colorAttr = 14; break;
            case 5: colorAttr = 15; break;
            case 6: colorAttr = 13; break;
            default: colorAttr = 7; break;
            }
            SetConsoleTextAttribute(hConsole, colorAttr);
        }
#else
        std::cout << "\033[" << code << "m";
#endif
    }

    void resetConsoleColor()
    {
#ifdef _WIN32
        if (g_ansiSupported)
            std::cout << "\033[0m";
        else
        {
            HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
            SetConsoleTextAttribute(hConsole, 7); // Стандартный белый
        }
#else
        std::cout << "\033[0m";
#endif
    }

    bool isValidColorCode(int colorCode)
    {
        return (colorCode >= 1 && colorCode <= 6);
    }

    std::string getColorName(int colorCode)
    {
        switch (colorCode)
        {
        case 1: return "Зеленый";
        case 2: return "Красный";
        case 3: return "Синий";
        case 4: return "Желтый";
        case 5: return "Белый";
        case 6: return "Фиолетовый";
        default: return "Неизвестный";
        }
    }

} // namespace ColorUtils