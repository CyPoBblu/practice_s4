#ifndef COLOR_UTILS_H
#define COLOR_UTILS_H

#include <string>

namespace ColorUtils
{

    /**
     * @brief Коды цветов для отображения звёздочек
     *
     * 1 - Зеленый (Green)
     * 2 - Красный (Red)
     * 3 - Синий (Blue)
     * 4 - Желтый (Yellow)
     * 5 - Белый (White)
     * 6 - Фиолетовый (Magenta)
     */
    enum class ColorCode
    {
        GREEN = 1,
        RED = 2,
        BLUE = 3,
        YELLOW = 4,
        WHITE = 5,
        MAGENTA = 6
    };

    /**
     * @brief Включает поддержку ANSI-кодов в Windows
     * На других платформах ничего не делает
     */
    void enableAnsiSupport();

    /**
     * @brief Устанавливает цвет текста в консоли (использует ANSI-коды)
     * @param color Код цвета (1-6)
     */
    void setConsoleColor(int colorCode);

    /**
     * @brief Сбрасывает цвет текста в консоли на стандартный
     */
    void resetConsoleColor();

    /**
     * @brief Проверяет корректность кода цвета
     * @param colorCode Код цвета для проверки
     * @return true если код корректен (1-6), false в противном случае
     */
    bool isValidColorCode(int colorCode);

    /**
     * @brief Возвращает название цвета по его коду
     * @param colorCode Код цвета (1-6)
     * @return Название цвета на русском
     */
    std::string getColorName(int colorCode);

} // namespace ColorUtils

#endif // COLOR_UTILS_H