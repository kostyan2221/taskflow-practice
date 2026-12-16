#include <chrono>
#include <iostream>
#include <optional>
#include <vector>
#include "events.hpp"
#include "manager.hpp"

using namespace taskflow;

class BenchStorage : public IStorage {
public:
    int saves = 0;
    bool save_all(const std::vector<Task>&) override { ++saves; return true; }
    std::vector<Task> load_all() override { return {}; }
    std::optional<Task> find_by_id(int) override { return std::nullopt; }
};

double run(bool optimized, int n = 20000) {
    BenchStorage st;
    EventBus bus;
    TaskManager mgr(&st, &bus, !optimized);

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 1; i <= n; ++i)
        mgr.add_task("Task #" + std::to_string(i), (i % 4) + 1);
    for (int i = 1; i <= n; i += 2)
        mgr.complete_task(i);
    if (optimized) mgr.flush();
    auto end = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double>(end - start).count();
}

int main() {
    double before = run(false);
    double after = run(true);
    std::cout << "DO:    " << before << " s\n";
    std::cout << "POSLE: " << after << " s\n";
    std::cout << "Uskorenie: x" << (before / after) << "\n";
    return 0;
}
