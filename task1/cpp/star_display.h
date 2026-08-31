#ifndef STAR_DISPLAY_H
#define STAR_DISPLAY_H

#include <string>
#include <array>

namespace StarDisplay
{

    /**
     * @brief Инициализирует шаблоны цифр для отображения звёздочками
     * Размер каждой цифры: 5x7 символов
     * @return Массив из 10 матриц (по одной для каждой цифры 0-9)
     */
    std::array<std::array<std::string, 7>, 10> initDigitPatterns();

    /**
     * @brief Выводит дату рождения в формате ДД ММ ГГГГ звёздочками
     * @param day День рождения (1-31)
     * @param month Месяц рождения (1-12)
     * @param year Год рождения
     * @param colorCode Код цвета (1-6) для отображения звёздочек
     */
    void printDateAsStars(int day, int month, int year, int colorCode = 1);

    /**
     * @brief Выводит информационную таблицу с данными о дате рождения
     * @param day День рождения
     * @param month Месяц рождения
     * @param year Год рождения
     * @param dayOfWeek День недели
     * @param age Возраст
     * @param isLeap Флаг високосности
     */
    void printInfoTable(int day, int month, int year,
                        const std::string &dayOfWeek,
                        int age, bool isLeap, int colorCode = 1);

} // namespace StarDisplay

#endif // STAR_DISPLAY_H