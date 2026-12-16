"""Модуль конфигурации TaskFlow (Python)."""

APP_NAME = "TaskFlow CLI"
VERSION = "0.1.0"

PRIORITY_LEVELS = {
    "LOW": 1,
    "MEDIUM": 2,
    "HIGH": 3,
    "CRITICAL": 4,
}

def get_banner() -> str:
    return f"{APP_NAME} v{VERSION} — Модульный трекер задач"

def is_valid_priority(level: int) -> bool:
    return level in PRIORITY_LEVELS.values()

def get_priority_by_name(name: str) -> int | None:
    return PRIORITY_LEVELS.get(name.upper())
