#include "TaskManager.h"

#include <algorithm>
#include <cctype>

namespace {

bool isWhitespaceOnly(const std::string& text) {
    return text.empty() || std::all_of(
        text.begin(), text.end(), [](unsigned char character) {
            return std::isspace(character) != 0;
        });
}

}  // namespace

int TaskManager::addTask(const std::string& description) {
    if (isWhitespaceOnly(description)) {
        return -1;
    }

    const int taskId = nextId_++;
    tasks_.emplace_back(taskId, description);
    return taskId;
}

const std::vector<Task>& TaskManager::getTasks() const {
    return tasks_;
}

bool TaskManager::completeTask(int id) {
    const auto task = std::find_if(
        tasks_.begin(), tasks_.end(),
        [id](const Task& candidate) { return candidate.getId() == id; });

    if (task == tasks_.end()) {
        return false;
    }

    task->markCompleted();
    return true;
}

bool TaskManager::deleteTask(int id) {
    const auto task = std::find_if(
        tasks_.begin(), tasks_.end(),
        [id](const Task& candidate) { return candidate.getId() == id; });

    if (task == tasks_.end()) {
        return false;
    }

    tasks_.erase(task);
    return true;
}
