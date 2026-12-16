import time
import tracemalloc
from taskflow.events import EventBus
from taskflow.history import History
from taskflow.manager import TaskManager


class FakeStorage:
    def __init__(self):
        self.saves = 0
    def save_all(self, tasks):
        self.saves += 1
        return True
    def load_all(self):
        return []
    def find_by_id(self, task_id):
        return None


def run(optimized: bool, n: int = 20000):
    storage = FakeStorage()
    bus = EventBus()
    mgr = TaskManager(
        storage=storage, bus=bus, history=History(),
        auto_save=not optimized,
    )

    tracemalloc.start()
    t0 = time.perf_counter()

    for i in range(1, n + 1):
        mgr.add_task(f"Task #{i}", (i % 4) + 1)

    for i in range(1, n + 1, 2):
        mgr.complete_task(i)

    if optimized:
        mgr.flush()

    dt = time.perf_counter() - t0
    _, peak = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    return dt, peak


if __name__ == "__main__":
    dt1, peak1 = run(False)
    print(f"DO:    {dt1:.4f}s | RAM {peak1/1024:.1f}KB")
    dt2, peak2 = run(True)
    print(f"POSLE: {dt2:.4f}s | RAM {peak2/1024:.1f}KB")
    print(f"Uskorenie: x{dt1/dt2:.1f}")
