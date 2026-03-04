<!DOCTYPE html>
<html>
<head>
    <title>Password Generator README</title>
    <meta charset="utf-8">
</head>
<body>
    <h1>Password Generator</h1>
    <p>Консольный генератор паролей на C++ с возможностью сохранения в файл.</p>

    <h2>Функции</h2>
    <ul>
        <li>Генерация паролей с настройками (длина, типы символов)</li>
        <li>Сохранение паролей в файл</li>
        <li>Просмотр всех сохраненных паролей</li>
        <li>Поиск по названию сервиса</li>
        <li>Удаление паролей</li>
    </ul>

    <h2>Файлы</h2>
    <ul>
        <li><code>main.cpp</code> - точка входа</li>
        <li><code>menu.h</code>, <code>menu.cpp</code> - меню и ввод</li>
        <li><code>generator.h</code>, <code>generator.cpp</code> - генерация паролей</li>
        <li><code>file_manager.h</code>, <code>file_manager.cpp</code> - работа с файлами</li>
        <li><code>passwords.txt</code> - файл с паролями (создается автоматически)</li>
    </ul>

    <h2>Компиляция</h2>
    <pre>cd password_generator
    g++ -o password_generator main.o menu.o generator.o file_manager.o</pre>

    <p>Или одной командой:</p>
    <pre>g++ -o password_generator main.cpp menu.cpp generator.cpp file_manager.cpp</pre>

    <p>Для Windows (чтобы не требовались DLL):</p>
    <pre>g++ -static -o password_generator.exe main.cpp menu.cpp generator.cpp file_manager.cpp</pre>

    <h2>Запуск</h2>
    <pre>./password_generator</pre>

    <h2>Формат файла</h2>
    <p>Пароли сохраняются в <code>passwords.txt</code> в формате:</p>
    <pre>название_сервиса|пароль</pre>

    <h2>Поддержка linux/win10/11</h2>
</body>
</html>