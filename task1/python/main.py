import sys
import locale
import color_utils
import date_utils
import star_display


def setup_console_encoding():
    """
    Настраивает кодировку для корректного отображения русского текста.
    Для Windows пытается переключить консоль в UTF-8 и установить локаль.
    """
    if sys.platform == "win32":
        try:
            # Попытка переключить кодовую страницу консоли на UTF-8
            import subprocess
            subprocess.run("chcp 65001 > nul", shell=True, check=False)
        except Exception:
            pass

        # Установка локали для Windows
        try:
            locale.setlocale(locale.LC_ALL, 'Russian_Russia.1251')
        except:
            try:
                locale.setlocale(locale.LC_ALL, 'ru_RU.cp1251')
            except:
                pass

    else:
        # Unix-подобные системы
        try:
            locale.setlocale(locale.LC_ALL, 'ru_RU.UTF-8')
        except:
            pass

    # Перенастройка stdout/stdin на UTF-8 (для Python 3.7+)
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(encoding='utf-8', errors='replace')
        sys.stdin.reconfigure(encoding='utf-8', errors='replace')
    else:
        # Для старых версий Python
        import io
        sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')
        sys.stdin = io.TextIOWrapper(sys.stdin.buffer, encoding='utf-8', errors='replace')


def main():
    setup_console_encoding()

    # Включение поддержки ANSI
    color_utils.enable_ansi_support()

    print("\n========================================")
    print("   ЗАДАЙТЕ ДАТУ ДЛЯ РАБОТЫ")
    print("========================================\n")

    day, month, year = date_utils.input_birth_date()

    day_of_week = date_utils.get_day_of_week(day, month, year)
    is_leap = date_utils.is_leap_year(year)
    age = date_utils.calculate_age(day, month, year)

    color_choice = 1  # Зелёный

    star_display.print_info_table(day, month, year, day_of_week, age, is_leap, color_choice)
    star_display.print_date_as_stars(day, month, year, color_choice)

    input("\n   Программа завершена. Нажмите Enter для выхода...")


if __name__ == "__main__":
    main()