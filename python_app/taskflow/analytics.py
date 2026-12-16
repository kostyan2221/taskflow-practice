from typing import Dict


class Analytics:
    def __init__(self) -> None:
        self.created = 0
        self.completed = 0
        self.deleted = 0

    def on_created(self, _payload: object) -> None:
        self.created += 1

    def on_completed(self, _payload: object) -> None:
        self.completed += 1

    def on_deleted(self, _payload: object) -> None:
        self.deleted += 1

    def summary(self) -> Dict[str, int]:
        return {
            "created": self.created,
            "completed": self.completed,
            "deleted": self.deleted,
        }
