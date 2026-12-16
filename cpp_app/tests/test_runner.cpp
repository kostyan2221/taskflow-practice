#include <cassert>
#include <filesystem>
#include <functional>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "events.hpp"
#include "exceptions.hpp"
#include "manager.hpp"
#include "storage.hpp"
#include "validator.hpp"

using namespace taskflow;

class MockStorage : public IStorage {
public:
    std::vector<Task> mem;
    bool fail_on_save = false;

    bool save_all(const std::vector<Task>& tasks) override {
        if (fail_on_save) throw StorageError("Disk full");
        mem = tasks;
        return true;
    }
    std::vector<Task> load_all() override { return mem; }
    std::optional<Task> find_by_id(int id) override {
        for (const auto& t : mem) if (t.id == id) return t;
        return std::nullopt;
    }
};

static int failed = 0;

#define CHECK(cond) do { \
    if (!(cond)) { ++failed; std::cerr << "FAIL: " << #cond << " line " << __LINE__ << "\n"; } \
} while (0)

template <typename Ex>
bool throws_exception(std::function<void()> fn) {
    try { fn(); return false; }
    catch (const Ex&) { return true; }
    catch (...) { return false; }
}

int main() {
    CHECK(throws_exception<ValidationError>([] { validate_title(""); }));
    CHECK(throws_exception<ValidationError>([] { validate_title("ab"); }));
    CHECK(throws_exception<ValidationError>([] { validate_priority(99); }));
    CHECK(throws_exception<ValidationError>([] { validate_priority(0); }));
    CHECK(throws_exception<ValidationError>([] { validate_tags({"x", "x"}); }));

    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        auto t1 = mgr.add_task("Первая задача", 2);
        auto t2 = mgr.add_task("Вторая задача", 3);
        CHECK(t1.id == 1 && t2.id == 2);
    }
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        auto t = mgr.add_task("Сделать", 3);
        mgr.complete_task(t.id);
        auto got = mgr.get_by_id(t.id);
        CHECK(got.has_value() && got->is_done);
    }
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        CHECK(throws_exception<TaskNotFoundError>([&] { mgr.complete_task(999); }));
        CHECK(throws_exception<TaskNotFoundError>([&] { mgr.delete_task(999); }));
    }
    {
        MockStorage st;
        st.fail_on_save = true;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        bus.subscribe("task_added", [&](const std::string&) { st.save_all(mgr.get_all_tasks()); });
        CHECK(throws_exception<StorageError>([&] { mgr.add_task("Задача", 2); }));
    }
    {
        auto tmp = std::filesystem::temp_directory_path() / "taskflow_day7_tasks.csv";
        std::filesystem::remove(tmp);
        CsvStorage storage(tmp.string());
        EventBus bus;
        TaskManager mgr(&storage, &bus);
        auto persist = [&](const std::string&) { storage.save_all(mgr.get_all_tasks()); };
        for (const char* ev : {"task_added", "task_completed", "task_deleted", "task_restored"})
            bus.subscribe(ev, persist);
        auto a = mgr.add_task("Купить хлеб", 2, {"быт"});
        mgr.add_task("Сделать лабу", 4, {"учёба"});
        mgr.complete_task(a.id);
        CsvStorage storage2(tmp.string());
        EventBus bus2;
        TaskManager mgr2(&storage2, &bus2);
        auto tasks = mgr2.get_all_tasks();
        CHECK(tasks.size() == 2);
        CHECK(tasks[0].is_done);
        std::filesystem::remove(tmp);
    }

    std::cout << "Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
