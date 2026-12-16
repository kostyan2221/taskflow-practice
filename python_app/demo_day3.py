"""Демонстрация работы TaskManager и Validator (Python)."""
from taskflow.manager import TaskManager

def main() -> None:
    mgr = TaskManager()
    res = [
        mgr.add_task("Купить хлеб", 2, ["быт"]),
        mgr.add_task("Сделать лабу", 4, ["учёба"]),
        mgr.add_task("ab", 2),
        mgr.add_task("Позвонить", 99),
    ]
    for ok, msg, task in res:
        print(f"ok={ok} | {msg} | {task}")
    print("complete:", mgr.complete_task(1))
    print("delete:", mgr.delete_task(2))
    print("all:", mgr.get_all_tasks())

if __name__ == "__main__":
    main()
