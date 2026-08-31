/**
 * Модуль математических операций
 */
class Calculator {
    /**
     * Сложение двух чисел
     * @param {number} a - Первое слагаемое
     * @param {number} b - Второе слагаемое
     * @returns {number} Сумма
     */
    static sum(a, b) {
        const result = a + b;
        // Проверка на переполнение
        if (!isFinite(result)) {
            return 'Ошибка: результат слишком большой';
        }
        return result;
    }

    /**
     * Вычитание двух чисел
     * @param {number} a - Уменьшаемое
     * @param {number} b - Вычитаемое
     * @returns {number} Разность
     */
    static subtract(a, b) {
        const result = a - b;
        if (!isFinite(result)) {
            return 'Ошибка: результат слишком большой';
        }
        return result;
    }

    /**
     * Умножение двух чисел
     * @param {number} a - Первый множитель
     * @param {number} b - Второй множитель
     * @returns {number} Произведение
     */
    static multiply(a, b) {
        const result = a * b;
        if (!isFinite(result)) {
            return 'Ошибка: результат слишком большой';
        }
        return result;
    }

    /**
     * Деление двух чисел
     * @param {number} a - Делимое
     * @param {number} b - Делитель
     * @returns {number|string} Частное или сообщение об ошибке
     */
    static divide(a, b) {
        // Проверка на деление на ноль
        if (b === 0) {
            return 'Ошибка: деление на ноль';
        }
        const result = a / b;
        if (!isFinite(result)) {
            return 'Ошибка: результат слишком большой';
        }
        return result;
    }

    /**
     * Выполняет операцию над двумя числами
     * @param {string} operation - Название операции (sum, subtract, multiply, divide)
     * @param {number} a - Первое число
     * @param {number} b - Второе число
     * @returns {number|string} Результат операции или сообщение об ошибке
     */
    static calculate(operation, a, b) {
        // Проверка на NaN
        if (isNaN(a) || isNaN(b)) {
            return 'Ошибка: неверное число';
        }

        switch (operation) {
            case 'sum':
                return this.sum(a, b);
            case 'subtract':
                return this.subtract(a, b);
            case 'multiply':
                return this.multiply(a, b);
            case 'divide':
                return this.divide(a, b);
            default:
                return 'Ошибка: неизвестная операция';
        }
    }

    /**
     * Получает название операции для отображения
     * @param {string} operation - Код операции
     * @returns {string} Название операции
     */
    static getOperationName(operation) {
        const names = {
            'sum': 'Сумма',
            'subtract': 'Разность',
            'multiply': 'Произведение',
            'divide': 'Деление'
        };
        return names[operation] || operation;
    }

    /**
     * Форматирует результат для отображения
     * @param {number|string} result - Результат вычисления
     * @returns {string} Отформатированный результат
     */
    static formatResult(result) {
        if (typeof result === 'string') {
            return result;
        }
        
        if (!isFinite(result)) {
            return 'Ошибка: недопустимое значение';
        }

        // Если число целое, выводим без дробной части
        if (Number.isInteger(result)) {
            return result.toString();
        }

        // Округляем до 10 знаков после запятой для избежания ошибок плавающей точки
        const rounded = Number(result.toFixed(10));
        
        // Убираем лишние нули в конце
        const str = rounded.toString();
        if (str.includes('.')) {
            return str.replace(/\.?0+$/, '');
        }
        return str;
    }
}

// Экспортируем для использования в других файлах
window.Calculator = Calculator;