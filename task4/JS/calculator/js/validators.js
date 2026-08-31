/**
 * Модуль валидации ввода
 */
class Validator {
    /**
     * Проверяет, является ли значение числом
     * @param {string} value - Строка для проверки
     * @returns {boolean} true если число, иначе false
     */
    static isNumber(value) {
        if (typeof value !== 'string') {
            value = String(value);
        }
        // Удаляем пробелы и проверяем
        const trimmed = value.trim();
        if (trimmed === '') return false;
        
        // Разрешаем числа с плавающей точкой
        const number = Number(trimmed);
        return !isNaN(number) && isFinite(number);
    }

    /**
     * Преобразует строку в число с валидацией
     * @param {string} value - Строка для преобразования
     * @returns {Object} { valid: boolean, number: number|null, error: string|null }
     */
    static parseNumber(value) {
        const trimmed = String(value).trim();
        
        if (trimmed === '') {
            return {
                valid: false,
                number: null,
                error: 'Поле не может быть пустым'
            };
        }

        // Проверяем, что введено число (разрешаем точки и запятые)
        // Заменяем запятую на точку для поддержки разных форматов
        const normalized = trimmed.replace(',', '.');
        
        // Проверяем, содержит ли строка только цифры, точку и знак минус
        if (!/^-?\d*\.?\d+$/.test(normalized) && !/^-?\d+\.?\d*$/.test(normalized)) {
            return {
                valid: false,
                number: null,
                error: `"${trimmed}" не является числом`
            };
        }

        const number = Number(normalized);
        
        if (!isFinite(number)) {
            return {
                valid: false,
                number: null,
                error: 'Число выходит за допустимый диапазон'
            };
        }

        return {
            valid: true,
            number: number,
            error: null
        };
    }

    /**
     * Валидация двух чисел
     * @param {string} num1 - Первое число
     * @param {string} num2 - Второе число
     * @returns {Object} { valid: boolean, numbers: [number, number]|null, errors: string[] }
     */
    static validateNumbers(num1, num2) {
        const result1 = this.parseNumber(num1);
        const result2 = this.parseNumber(num2);
        const errors = [];

        if (!result1.valid) {
            errors.push(`${result1.error}`);
        }
        if (!result2.valid) {
            errors.push(`${result2.error}`);
        }

        if (errors.length > 0) {
            return {
                valid: false,
                numbers: null,
                errors: errors
            };
        }

        return {
            valid: true,
            numbers: [result1.number, result2.number],
            errors: []
        };
    }
}

// Экспортируем для использования в других файлах
window.Validator = Validator;