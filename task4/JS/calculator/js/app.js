/**
 * Главный файл приложения
 * Инициализация и управление приложением
 */
(function() {
    'use strict';

    /**
     * Класс приложения
     */
    class App {
        constructor() {
            this.ui = null;
            this.init();
        }

        /**
         * Инициализация приложения
         */
        init() {
            console.log('🚀 Калькулятор инициализирован');
            
            // Создаем экземпляр UI
            this.ui = new UI();

            // Добавляем обработку ошибок
            window.addEventListener('error', (e) => {
                console.error('❌ Ошибка приложения:', e.message);
                this.handleError(e.message);
            });

            // Логируем успешную инициализацию
            console.log('✅ Приложение успешно загружено');
        }

        /**
         * Обработка глобальных ошибок
         * @param {string} message - Сообщение об ошибке
         */
        handleError(message) {
            if (this.ui) {
                this.ui.showError('Произошла ошибка: ' + message);
                this.ui.applyErrorStyle();
            }
        }
    }

    // Создаем экземпляр приложения при загрузке DOM
    document.addEventListener('DOMContentLoaded', () => {
        const app = new App();
        // Делаем доступным глобально для отладки
        window.app = app;
    });

})();