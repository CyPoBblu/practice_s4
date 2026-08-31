#ifndef DATE_UTILS_H
#define DATE_UTILS_H

#include <string>

namespace DateUtils
{

    /**
     * @brief Проверяет, является ли год високосным
     * @param year Год для проверки (положительное число)
     * @return true если год високосный, false в противном случае
     */
    bool isLeapYear(int year);

    /**
     * @brief Проверяет корректность даты
     * @param day День (1-31)
     * @param month Месяц (1-12)
     * @param year Год (положительное число)
     * @return true если дата существует, false в противном случае
     */
    bool isValidDate(int day, int month, int year);

    /**
     * @brief Определяет день недели для заданной даты
     * @param day День (1-31)
     * @param month Месяц (1-12)
     * @param year Год
     * @return Название дня недели на русском языке
     */
    std::string getDayOfWeek(int day, int month, int year);

    /**
     * @brief Вычисляет возраст пользователя на текущую дату
     * @param day День рождения (1-31)
     * @param month Месяц рождения (1-12)
     * @param year Год рождения
     * @return Количество полных лет
     */
    int calculateAge(int day, int month, int year);

    /**
     * @brief Получает текущую системную дату
     * @param day Ссылка для сохранения дня
     * @param month Ссылка для сохранения месяца
     * @param year Ссылка для сохранения года
     */
    void getCurrentDate(int &day, int &month, int &year);

    /**
     * @brief Запрашивает у пользователя дату рождения с валидацией
     * @param day Ссылка для сохранения дня
     * @param month Ссылка для сохранения месяца
     * @param year Ссылка для сохранения года
     */
    void inputBirthDate(int &day, int &month, int &year);

} // namespace DateUtils

#endif // DATE_UTILS_H