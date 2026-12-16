from taskflow.analytics import Analytics
from taskflow.cli import CLIController
from taskflow.events import EventBus
from taskflow.logger import Logger
from taskflow.manager import TaskManager
from taskflow.storage import JsonStorage


def main() -> None:
    storage = JsonStorage("data/tasks.json")
    bus = EventBus()
    logger = Logger("logs/taskflow.log")
    logger.subscribe(bus)

    analytics = Analytics()
    bus.subscribe("task_added", analytics.on_created)
    bus.subscribe("task_completed", analytics.on_completed)
    bus.subscribe("task_deleted", analytics.on_deleted)

    manager = TaskManager(storage=storage, bus=bus)

    def persist(_payload: object) -> None:
        storage.save_all(manager.get_all_tasks())

    for event in ("task_added", "task_completed", "task_deleted", "task_restored"):
        bus.subscribe(event, persist)

    cli = CLIController(manager)
    cli.run()


if __name__ == "__main__":
    main()
