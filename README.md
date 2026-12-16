# TaskFlow Practice

Учебный проект по разработке программных модулей.

## Структура
- docs/ — архитектура, контракты, отчёты тестов и производительности
- python_app/ — реализация на Python
- cpp_app/ — реализация на C++

## Запуск
Python:
    cd python_app
    python main.py

C++:
    cd cpp_app
    cmake -S . -B build
    cmake --build build
    .\build\taskflow_cli.exe
