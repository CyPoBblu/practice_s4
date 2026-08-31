import sys
from enum import IntEnum

try:
    import colorama # желательна установка пакета - pip install colorama
    colorama.init(convert=True)
    ANSI_SUPPORTED = True
except ImportError:
    ANSI_SUPPORTED = False
    # Если colorama не установлен, пробуем включить VT-режим вручную (Win10+)
    if sys.platform == "win32":
        try:
            import ctypes
            kernel32 = ctypes.windll.kernel32
            h_out = kernel32.GetStdHandle(-11)
            mode = ctypes.c_ulong()
            if kernel32.GetConsoleMode(h_out, ctypes.byref(mode)):
                mode.value |= 0x0004
                kernel32.SetConsoleMode(h_out, mode)
                ANSI_SUPPORTED = True
        except Exception:
            pass


class ColorCode(IntEnum):
    GREEN = 1
    RED = 2
    BLUE = 3
    YELLOW = 4
    WHITE = 5
    MAGENTA = 6


def enable_ansi_support():
    """Включает поддержку ANSI-кодов"""
    pass


def set_console_color(color_code: int):
    """Устанавливает цвет текста в консоли"""
    if not is_valid_color_code(color_code):
        color_code = ColorCode.GREEN

    color_map = {
        ColorCode.GREEN: "32",
        ColorCode.RED: "31",
        ColorCode.BLUE: "34",
        ColorCode.YELLOW: "33",
        ColorCode.WHITE: "37",
        ColorCode.MAGENTA: "35",
    }
    code = color_map.get(color_code, "0")

    if ANSI_SUPPORTED or sys.platform != "win32":
        print(f"\033[{code}m", end="")


def reset_console_color():
    """Сбрасывает цвет текста на стандартный"""
    if ANSI_SUPPORTED or sys.platform != "win32":
        print("\033[0m", end="")


def is_valid_color_code(color_code: int) -> bool:
    return 1 <= color_code <= 6


def get_color_name(color_code: int) -> str:
    names = {
        ColorCode.GREEN: "Зеленый",
        ColorCode.RED: "Красный",
        ColorCode.BLUE: "Синий",
        ColorCode.YELLOW: "Желтый",
        ColorCode.WHITE: "Белый",
        ColorCode.MAGENTA: "Фиолетовый",
    }
    return names.get(color_code, "Неизвестный")