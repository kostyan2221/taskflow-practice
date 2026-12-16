# Отчёт о тестировании (День 7)

## Python (pytest)
Команда: cd python_app && python -m pytest tests -v
Результат: все тесты зелёные.

Покрыто:
- Валидатор: пустой/короткий заголовок, приоритеты 0/5/-1/100, пустые/длинные/дублирующиеся теги.
- Менеджер: инкремент ID, события, complete/delete (успех и неизвестный ID), фильтры, undo, StorageError.
- Интеграция: JsonStorage в tmp_path, перезапуск.

## C++ (test_runner)
Команда:
cd cpp_app
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_runner.cpp src/events.cpp src/manager.cpp src/validator.cpp src/storage.cpp -o tests/test_runner
.\tests\test_runner

Покрыто: валидация, автоинкремент ID, complete/delete, сбой StorageError, интеграция с CSV во временной папке.
