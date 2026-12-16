# TaskFlow — Спецификация контрактов (День 2)

## Модель Task
| Поле | Тип | По умолчанию |
|------|-----|--------------|
| id | int | — |
| title | str / string | — |
| priority | Priority | MEDIUM |
| is_done | bool | false |
| status | Status | TODO |
| tags | list[str] / vector<string> | [] |

## IStorage
- save_all(tasks) -> bool
- load_all() -> list[Task]
- find_by_id(task_id) -> Task | None

## ITaskManager
- create_task(title, priority, tags) -> Task
- get_task(task_id) -> Task | None
- list_tasks() -> list[Task]
- update_task(task_id, title?, priority?, is_done?, tags?) -> Task | None
- delete_task(task_id) -> bool
- filter_by_priority(priority) -> list[Task]
- filter_by_status(is_done) -> list[Task]
- filter_by_tag(tag) -> list[Task]
