import datetime
import sys


def is_leap_year(year: int) -> bool:
    """Проверяет, является ли год високосным"""
    if year <= 0:
        return False
    return (year % 400 == 0) or (year % 4 == 0 and year % 100 != 0)


def is_valid_date(day: int, month: int, year: int) -> bool:
    """Проверяет корректность даты"""
    if year <= 0 or not (1 <= month <= 12) or day < 1:
        return False

    days_in_month = [0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    max_day = days_in_month[month]
    if month == 2 and is_leap_year(year):
        max_day = 29
    return day <= max_day


def get_day_of_week(day: int, month: int, year: int) -> str:
    """Возвращает день недели на русском языке"""
    try:
        dt = datetime.date(year, month, day)
        weekdays = ["Понедельник", "Вторник", "Среда",
                    "Четверг", "Пятница", "Суббота", "Воскресенье"]
        return weekdays[dt.weekday()]  # weekday() возвращает 0-6 (пн-вс)
    except ValueError:
        return "Неизвестно"


def get_current_date() -> tuple:
    """Возвращает текущую дату (день, месяц, год)"""
    now = datetime.datetime.now()
    return now.day, now.month, now.year


def calculate_age(day: int, month: int, year: int) -> int:
    """Вычисляет возраст в полных годах"""
    today = datetime.date.today()
    birth = datetime.date(year, month, day)
    age = today.year - birth.year
    if (today.month, today.day) < (birth.month, birth.day):
        age -= 1
    return age


def input_birth_date() -> tuple:
    """Запрашивает у пользователя дату рождения с валидацией"""
    while True:
        try:
            day = int(input("Введите день рождения (1-31): "))
            if not (1 <= day <= 31):
                print("Ошибка: введите число от 1 до 31.")
                continue

            month = int(input("Введите месяц рождения (1-12): "))
            if not (1 <= month <= 12):
                print("Ошибка: введите число от 1 до 12.")
                continue

            year = int(input("Введите год рождения (например, 1990): "))
            if year <= 0:
                print("Ошибка: введите положительное число для года.")
                continue

            current_day, current_month, current_year = get_current_date()
            if year > current_year or \
               (year == current_year and month > current_month) or \
               (year == current_year and month == current_month and day > current_day):
                print("Ошибка: дата рождения не может быть в будущем.")
                continue

            if is_valid_date(day, month, year):
                return day, month, year
            else:
                print("Ошибка: неверная дата. Проверьте введённые значения.")
        except ValueError:
            print("Ошибка: введите корректное число.")
            continue