from django.shortcuts import render
from .forms import NameForm
from .models import UserName

def index(request):
    greeting = None
    form = NameForm()

    if request.method == 'POST':
        form = NameForm(request.POST)
        if form.is_valid():
            # сохраняем имя в БД
            user_name = form.save()
            greeting = f"Привет, {user_name.name}!"
            # можно также передать имя в контекст для отображения
            # форма очищается после успешной отправки (создаём новую)
            form = NameForm()  # сброс формы
        # если форма невалидна, то она останется с ошибками

    context = {
        'form': form,
        'greeting': greeting,
    }
    return render(request, 'greeting/index.html', context)