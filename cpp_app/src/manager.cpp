#include "manager.hpp"
#include "validator.hpp"

namespace taskflow {

std::pair<bool, std::string> TaskManager::add_task(
    const std::string& title,
    int priority,
    const std::vector<std::string>& tags) {
    auto vr = validate_task_data(title, priority, tags);
    if (!vr.ok) return {false, vr.message};

    Task t;
    t.id = next_id_++;
    t.title = title;
    t.priority = static_cast<Priority>(priority);
    t.tags = tags;
    tasks_[t.id] = t;
    return {true, "Задача добавлена"};
}

std::pair<bool, std::string> TaskManager::complete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end())
        return {false, "Задача с id=" + std::to_string(task_id) + " не найдена"};
    it->second.is_done = true;
    it->second.status = Status::DONE;
    return {true, "Задача выполнена"};
}

std::pair<bool, std::string> TaskManager::delete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end())
        return {false, "Задача с id=" + std::to_string(task_id) + " не найдена"};
    tasks_.erase(it);
    return {true, "Задача удалена"};
}

std::vector<Task> TaskManager::get_all_tasks() const {
    std::vector<Task> out;
    for (const auto& [id, t] : tasks_) out.push_back(t);
    return out;
}

std::vector<Task> TaskManager::get_by_priority(int priority) const {
    std::vector<Task> out;
    for (const auto& [id, t] : tasks_) {
        if (static_cast<int>(t.priority) == priority) out.push_back(t);
    }
    return out;
}

std::optional<Task> TaskManager::get_by_id(int task_id) const {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end()) return std::nullopt;
    return it->second;
}

}  // namespace taskflow
