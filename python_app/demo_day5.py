"""Проверка сохранения/загрузки и битых файлов (Python)."""
from pathlib import Path
from taskflow.exceptions import StorageError
from taskflow.manager import TaskManager
from taskflow.storage import JsonStorage


def main() -> None:
    path = "data/demo_tasks.json"
    p = Path(path)
    if p.exists():
        p.unlink()

    storage = JsonStorage(path)
    mgr = TaskManager(storage=storage)
    mgr.add_task("Купить хлеб", 2, ["быт"])
    mgr.add_task("Сделать лабу", 4, ["учёба"])
    mgr.add_task("Позвонить маме", 3, ["семья"])
    print("Сохранено:", len(mgr.get_all_tasks()))

    mgr2 = TaskManager(storage=JsonStorage(path))
    print("После перезапуска:", len(mgr2.get_all_tasks()))
    nt = mgr2.add_task("Новая задача", 1)
    print("Новый id:", nt.id, "(ожидается 4)")

    p.write_text("{ это не json", encoding="utf-8")
    try:
        JsonStorage(path).load_all()
        print("[FAIL] StorageError не выброшен")
    except StorageError as e:
        print("[OK] StorageError:", e)

    backup = p.with_suffix(".bak")
    print("Бэкап существует:", backup.exists())

    if p.exists():
        p.unlink()
    if backup.exists():
        backup.unlink()


if __name__ == "__main__":
    main()
