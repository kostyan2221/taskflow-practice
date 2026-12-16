#include <iostream>
#include <windows.h>
#include "exceptions.hpp"
#include "logger.hpp"
#include "manager.hpp"

using namespace taskflow;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Logger logger;
    TaskManager mgr(&logger);

    auto t = mgr.add_task("Сделать отчёт", 3, {"работа"});
    std::cout << "Добавлено: id=" << t.id << " " << t.title << "\n";

    auto check = [](const std::string& name, auto&& fn) {
        try {
            fn();
            std::cout << "[FAIL] " << name << ": исключения не было!\n";
        } catch (const TaskFlowError& e) {
            std::cout << "[OK] " << name << ": " << e.what() << "\n";
        }
    };

    check("пустое имя", [&] { mgr.add_task("", 2); });
    check("короткое имя", [&] { mgr.add_task("ab", 2); });
    check("приоритет -5", [&] { mgr.add_task("Тест", -5); });
    check("приоритет 99", [&] { mgr.add_task("Тест", 99); });
    check("complete(999)", [&] { mgr.complete_task(999); });
    check("delete(999)", [&] { mgr.delete_task(999); });
    return 0;
}
