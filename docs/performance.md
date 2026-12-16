# Отчёт по производительности (День 8)

## Python (benchmark.py)
- 20 000 add_task + 10 000 complete_task
- ДО (auto_save=True): см. вывод benchmark.py
- ПОСЛЕ (batch + flush): см. вывод benchmark.py
- Ускорение: см. вывод benchmark.py

## C++ (benchmark.cpp)
- 20 000 add_task + 10 000 complete_task
- ДО (auto_save=true): см. вывод benchmark.cpp
- ПОСЛЕ (batch + flush): см. вывод benchmark.cpp
- Ускорение: см. вывод benchmark.cpp

## Что сделано
- dict / std::unordered_map по ID (O(1)).
- Batch-режим: auto_save=False + flush().
- Обратный индекс тегов (tag -> set[int]).
