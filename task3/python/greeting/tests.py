from django.test import TestCase, Client
from django.urls import reverse
from .models import UserName
from .forms import NameForm

class GreetingTests(TestCase):
    def setUp(self):
        self.client = Client()

    def test_index_get(self):
        """GET-запрос возвращает форму и статус 200"""
        response = self.client.get(reverse('greeting:index'))
        self.assertEqual(response.status_code, 200)
        self.assertContains(response, 'Введите ваше имя')
        self.assertContains(response, 'csrfmiddlewaretoken')

    def test_post_valid_name(self):
        """POST с корректным именем сохраняет его и показывает приветствие"""
        data = {'name': 'Иван'}
        response = self.client.post(reverse('greeting:index'), data)
        self.assertEqual(response.status_code, 200)
        self.assertContains(response, 'Привет, Иван!')
        # Проверяем, что запись появилась в БД
        self.assertTrue(UserName.objects.filter(name='Иван').exists())

    def test_post_empty_name(self):
        """POST с пустым именем вызывает ошибку валидации"""
        data = {'name': ''}
        response = self.client.post(reverse('greeting:index'), data)
        self.assertEqual(response.status_code, 200)
        self.assertContains(response, 'Поле имени не может быть пустым')
        self.assertEqual(UserName.objects.count(), 0)  # ничего не сохранено

    def test_form_validation(self):
        """Проверка работы формы через form.is_valid()"""
        form = NameForm(data={'name': '  '})
        self.assertFalse(form.is_valid())
        self.assertIn('name', form.errors)
        form = NameForm(data={'name': 'Алексей'})
        self.assertTrue(form.is_valid())