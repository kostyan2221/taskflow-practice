"""Модуль валидации входных данных TaskFlow (Python)."""

from typing import List, Tuple

def validate_title(title: str) -> Tuple[bool, str]:
    clean = title.strip()
    if clean == "":
        return False, "Название задачи не может быть пустым"
    if len(clean) < 3:
        return False, "Название задачи должно содержать минимум 3 символа"
    return True, "OK"

def validate_priority(priority: int) -> Tuple[bool, str]:
    if priority not in (1, 2, 3, 4):
        return False, "Приоритет должен быть числом от 1 до 4"
    return True, "OK"

def validate_tags(tags: List[str]) -> Tuple[bool, str]:
    for tag in tags:
        if not isinstance(tag, str) or tag.strip() == "":
            return False, "Тег не может быть пустым"
        if len(tag) > 20:
            return False, "Тег не может быть длиннее 20 символов"
    if len(tags) != len(set(tags)):
        return False, "Теги не должны повторяться"
    return True, "OK"

def validate_task_data(title: str, priority: int,
                       tags: List[str] | None = None) -> Tuple[bool, str]:
    ok, msg = validate_title(title)
    if not ok:
        return False, msg
    ok, msg = validate_priority(priority)
    if not ok:
        return False, msg
    if tags is not None:
        ok, msg = validate_tags(tags)
        if not ok:
            return False, msg
    return True, "OK"
