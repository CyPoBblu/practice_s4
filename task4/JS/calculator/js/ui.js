/**
 * Модуль управления интерфейсом
 */
class UI {
    constructor() {
        // Элементы DOM
        this.num1Input = document.getElementById('num1');
        this.num2Input = document.getElementById('num2');
        this.resultDisplay = document.getElementById('result');
        this.buttons = document.querySelectorAll('.btn');
        
        // Состояние
        this.currentResult = null;
        this.isError = false;
        this.lastOperation = 'sum'; // Запоминаем последнюю операцию для Enter

        // Инициализация
        this.init();
    }

    /**
     * Инициализация UI
     */
    init() {
        // Добавляем обработчики событий на кнопки
        this.buttons.forEach(button => {
            button.addEventListener('click', (e) => {
                const operation = button.dataset.operation;
                this.lastOperation = operation; // Запоминаем операцию
                this.handleButtonClick(operation);
            });
        });

        // Добавляем обработчики для очистки ошибок при вводе
        this.num1Input.addEventListener('input', () => {
            this.clearErrorStyle(this.num1Input);
        });
        
        this.num2Input.addEventListener('input', () => {
            this.clearErrorStyle(this.num2Input);
        });

        // Поддержка клавиатуры
        document.addEventListener('keydown', (e) => {
            if (e.key === 'Enter') {
                // Если активен один из инпутов, выполняем последнюю операцию
                if (document.activeElement === this.num1Input || 
                    document.activeElement === this.num2Input) {
                    this.handleButtonClick(this.lastOperation);
                }
            }
        });

        // Очистка полей при фокусе (опционально)
        this.num1Input.addEventListener('focus', () => {
            this.num1Input.select();
        });
        
        this.num2Input.addEventListener('focus', () => {
            this.num2Input.select();
        });
    }

    /**
     * Обработчик нажатия на кнопку
     * @param {string} operation - Код операции
     */
    handleButtonClick(operation) {
        const num1 = this.num1Input.value;
        const num2 = this.num2Input.value;

        // Валидация ввода
        const validation = Validator.validateNumbers(num1, num2);
        
        if (!validation.valid) {
            this.showError(validation.errors.join('; '));
            this.applyErrorStyle();
            return;
        }

        // Очищаем ошибки
        this.clearErrorStyle();
        
        // Вычисляем результат
        const [a, b] = validation.numbers;
        const result = Calculator.calculate(operation, a, b);
        
        // Отображаем результат
        const formattedResult = Calculator.formatResult(result);
        this.showResult(formattedResult);
        
        // Если результат - это строка с ошибкой
        if (typeof result === 'string' && result.includes('Ошибка')) {
            this.showError(formattedResult);
            this.applyErrorStyle(this.resultDisplay);
        } else {
            this.showSuccess(formattedResult);
            // ✅ Очищаем инпуты после успешного вычисления
            this.clearInputs();
        }

        // Фокусируемся на первом инпуте для быстрого ввода
        this.num1Input.focus();
    }

    /**
     * ✅ Очищает оба инпута
     */
    clearInputs() {
        this.num1Input.value = '';
        this.num2Input.value = '';
        // Убираем стили ошибок
        this.num1Input.classList.remove('error');
        this.num2Input.classList.remove('error');
    }

    /**
     * Показывает результат
     * @param {string} value - Результат для отображения
     */
    showResult(value) {
        this.resultDisplay.textContent = value;
        this.currentResult = value;
        this.isError = false;
    }

    /**
     * Показывает ошибку
     * @param {string} message - Сообщение об ошибке
     */
    showError(message) {
        this.resultDisplay.textContent = `❌ ${message}`;
        this.isError = true;
    }

    /**
     * Показывает успешный результат
     * @param {string} value - Результат
     */
    showSuccess(value) {
        this.resultDisplay.textContent = `✅ ${value}`;
        this.isError = false;
    }

    /**
     * Применяет стили ошибки к инпутам
     */
    applyErrorStyle() {
        this.num1Input.classList.add('error');
        this.num2Input.classList.add('error');
        this.resultDisplay.classList.add('error');
        this.resultDisplay.classList.remove('success');
    }

    /**
     * Очищает стили ошибки
     * @param {HTMLElement} element - Элемент для очистки (опционально)
     */
    clearErrorStyle(element) {
        if (element) {
            element.classList.remove('error');
        } else {
            this.num1Input.classList.remove('error');
            this.num2Input.classList.remove('error');
            this.resultDisplay.classList.remove('error');
            this.resultDisplay.classList.remove('success');
        }
    }

    /**
     * Устанавливает стиль успешного выполнения
     * @param {string} value - Результат
     */
    showSuccessStyle(value) {
        this.resultDisplay.classList.remove('error');
        this.resultDisplay.classList.add('success');
        this.num1Input.classList.remove('error');
        this.num2Input.classList.remove('error');
    }
}

// Экспортируем для использования в других файлах
window.UI = UI;