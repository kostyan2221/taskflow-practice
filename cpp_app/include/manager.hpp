#pragma once

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>
#include "models.hpp"

namespace taskflow {

class TaskManager {
public:
    std::pair<bool, std::string> add_task(
        const std::string& title,
        int priority,
        const std::vector<std::string>& tags = {});
    std::pair<bool, std::string> complete_task(int task_id);
    std::pair<bool, std::string> delete_task(int task_id);

    std::vector<Task> get_all_tasks() const;
    std::vector<Task> get_by_priority(int priority) const;
    std::optional<Task> get_by_id(int task_id) const;

private:
    std::map<int, Task> tasks_;
    int next_id_ = 1;
};

}  // namespace taskflow
