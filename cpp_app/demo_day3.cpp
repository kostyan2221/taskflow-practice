#include <iostream>
#include <windows.h>
#include "manager.hpp"

using namespace taskflow;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    TaskManager mgr;
    auto r1 = mgr.add_task("Купить хлеб", 2, {"быт"});
    auto r2 = mgr.add_task("Сделать лабу", 4, {"учёба"});
    auto r3 = mgr.add_task("ab", 2);
    auto r4 = mgr.add_task("Позвонить", 99);
    for (const auto& r : {r1, r2, r3, r4})
        std::cout << "ok=" << r.first << " | " << r.second << "\n";
    auto c = mgr.complete_task(1);
    std::cout << "complete: " << c.second << "\n";
    auto d = mgr.delete_task(2);
    std::cout << "delete: " << d.second << "\n";
    return 0;
}
