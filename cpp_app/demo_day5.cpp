#include <filesystem>
#include <fstream>
#include <iostream>
#include <windows.h>
#include "exceptions.hpp"
#include "logger.hpp"
#include "manager.hpp"
#include "storage.hpp"

using namespace taskflow;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Logger logger;
    const std::string path = "data/demo_tasks.csv";
    std::remove(path.c_str());

    CsvStorage storage(path);
    TaskManager mgr(&logger, &storage);
    mgr.add_task("Купить хлеб", 2, {"быт"});
    mgr.add_task("Сделать лабу", 4, {"учёба"});
    mgr.add_task("Позвонить маме", 3, {"семья"});
    std::cout << "Сохранено: " << mgr.get_all_tasks().size() << "\n";

    CsvStorage storage2(path);
    TaskManager mgr2(&logger, &storage2);
    std::cout << "После перезапуска: " << mgr2.get_all_tasks().size() << "\n";
    auto nt = mgr2.add_task("Новая задача", 1);
    std::cout << "Новый id: " << nt.id << " (ожидается 4)\n";

    {
        std::ofstream bad(path);
        bad << "это;не;валидный\n";
    }
    try {
        CsvStorage broken(path);
        broken.load_all();
        std::cout << "[FAIL] StorageError не выброшен\n";
    } catch (const StorageError& e) {
        std::cout << "[OK] StorageError: " << e.what() << "\n";
    }

    std::cout << "Бэкап существует: " << std::filesystem::exists("data/demo_tasks.bak") << "\n";
    return 0;
}
