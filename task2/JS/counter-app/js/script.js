(function() {
  'use strict';

  const resultDisplay = document.getElementById('resultDisplay');
  const incrementBtn = document.getElementById('incrementBtn');
  const decrementBtn = document.getElementById('decrementBtn');
  const extremeMessage = document.getElementById('extremeMessage');

  let counter = 0;
  const MIN = -10;
  const MAX = 10;

  function updateUI() {
    // Отображение числа
    resultDisplay.textContent = counter;

    // Цвет фона результата
    if (counter === 0) {
      resultDisplay.style.backgroundColor = '#ff4d4d'; // красный
    } else if (counter > 0) {
      resultDisplay.style.backgroundColor = '#ffd93d'; // жёлтый
    } else {
      resultDisplay.style.backgroundColor = '#6bcb77'; // зелёный
    }

    // Блокировка кнопок
    incrementBtn.disabled = (counter >= MAX);
    decrementBtn.disabled = (counter <= MIN);

    // Экстремальное сообщение (появляется при достижении экстремальных значений)
    if (counter === MAX || counter === MIN) {
      extremeMessage.classList.remove('hidden');
      extremeMessage.classList.add('visible');
    } else {
      extremeMessage.classList.remove('visible');
      extremeMessage.classList.add('hidden');
    }
  }

  incrementBtn.addEventListener('click', function() {
    if (counter < MAX) {
      counter++;
      updateUI();
    }
  });

  decrementBtn.addEventListener('click', function() {
    if (counter > MIN) {
      counter--;
      updateUI();
    }
  });

  // Стартовая инициализация
  updateUI();
})();