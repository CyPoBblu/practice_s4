from color_utils import set_console_color, reset_console_color, is_valid_color_code
import sys

TABLE_WIDTH = 51
LEFT_INDENT = 3


def init_digit_patterns():
    """Возвращает шаблоны цифр 0-9 (каждая цифра – список из 7 строк)"""
    patterns = [None] * 10

    patterns[0] = [
        " *** ",
        "*   *",
        "*   *",
        "*   *",
        "*   *",
        "*   *",
        " *** "
    ]

    patterns[1] = [
        "  *  ",
        " **  ",
        "* *  ",
        "  *  ",
        "  *  ",
        "  *  ",
        "*****"
    ]

    patterns[2] = [
        " *** ",
        "*   *",
        "    *",
        "   * ",
        "  *  ",
        " *   ",
        "*****"
    ]

    patterns[3] = [
        " *** ",
        "*   *",
        "    *",
        "  ** ",
        "    *",
        "*   *",
        " *** "
    ]

    patterns[4] = [
        "*   *",
        "*   *",
        "*   *",
        "*****",
        "    *",
        "    *",
        "    *"
    ]

    patterns[5] = [
        "*****",
        "*    ",
        "*    ",
        "**** ",
        "    *",
        "*   *",
        " *** "
    ]

    patterns[6] = [
        " *** ",
        "*   *",
        "*    ",
        "**** ",
        "*   *",
        "*   *",
        " *** "
    ]

    patterns[7] = [
        "*****",
        "    *",
        "   * ",
        "  *  ",
        " *   ",
        "*    ",
        "*    "
    ]

    patterns[8] = [
        " *** ",
        "*   *",
        "*   *",
        " *** ",
        "*   *",
        "*   *",
        " *** "
    ]

    patterns[9] = [
        " *** ",
        "*   *",
        "*   *",
        " ****",
        "    *",
        "*   *",
        " *** "
    ]

    return patterns


def get_dot_pattern():
    """Шаблон для точки (разделителя)"""
    return [
        " ",
        " ",
        " ",
        " ",
        " ",
        " ",
        "*"
    ]


def center_text(text: str, width: int, fill: str = ' ') -> str:
    """Центрирует текст в поле заданной ширины"""
    if len(text) >= width:
        return text
    padding = (width - len(text)) // 2
    return fill * padding + text + fill * (width - len(text) - padding)


def print_date_as_stars(day: int, month: int, year: int, color_code: int = 1):
    """Выводит дату в формате ДД.ММ.ГГГГ звёздочками"""
    if not is_valid_color_code(color_code):
        color_code = 1

    patterns = init_digit_patterns()
    dot = get_dot_pattern()

    day_str = f"{day:02d}"
    month_str = f"{month:02d}"
    year_str = str(year)
    full_date = f"{day_str}.{month_str}.{year_str}"

    set_console_color(color_code)
    print("\n")

    # Заголовок
    print(" " * LEFT_INDENT + center_text("ДАТА", TABLE_WIDTH))
    print(" " * LEFT_INDENT + "=" * TABLE_WIDTH)

    # Вывод строк звёздочек
    for row in range(7):
        line = " " * LEFT_INDENT
        for ch in full_date:
            if ch == '.':
                line += dot[row] + " "
            elif '0' <= ch <= '9':
                digit = ord(ch) - ord('0')
                line += patterns[digit][row] + " "
        # Центрируем всю строку с датой
        print(center_text(line, TABLE_WIDTH + LEFT_INDENT + 2))

    print(" " * LEFT_INDENT + "=" * TABLE_WIDTH)
    print()
    reset_console_color()


def print_info_table(day: int, month: int, year: int,
                     day_of_week: str, age: int, is_leap: bool,
                     color_code: int = 1):
    """Выводит информационную таблицу с данными о дате рождения"""
    if not is_valid_color_code(color_code):
        color_code = 1

    date_str = f"{day}.{month}.{year}"
    leap_str = "Да" if is_leap else "Нет"
    age_str = f"{age} лет"

    set_console_color(color_code)
    print("\n")

    # Верхняя граница
    print(" " * LEFT_INDENT + "*" + "*" * (TABLE_WIDTH - 2) + "*")
    # Заголовок
    print(" " * LEFT_INDENT + "*" + center_text("ПОЛУЧЕННАЯ ИНФОРМАЦИЯ", TABLE_WIDTH - 2) + "*")
    # Разделитель
    print(" " * LEFT_INDENT + "*" + "*" * (TABLE_WIDTH - 2) + "*")

    # Вспомогательная функция для вывода строки с меткой и значением
    def print_row(label: str, value: str):
        label_with_colon = label + ": "
        label_width = len(label_with_colon)
        value_width = TABLE_WIDTH - 4 - label_width
        # Формируем строку: метка + значение (выравниваем значение по правому краю)
        row = f"* {label_with_colon}{value:>{value_width}} *"
        print(" " * LEFT_INDENT + row)

    print_row("ДАТА РОЖДЕНИЯ", date_str)
    print_row("ДЕНЬ НЕДЕЛИ", day_of_week)
    print_row("ВИСОКОСНЫЙ", leap_str)
    print_row("ТЕКУЩИЙ ВОЗРАСТ", age_str)

    # Нижняя граница
    print(" " * LEFT_INDENT + "*" + "*" * (TABLE_WIDTH - 2) + "*")
    print()
    reset_console_color()