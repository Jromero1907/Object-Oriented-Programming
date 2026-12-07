#include "TaskManager.h"

#include <algorithm>
#include <cctype>
#include <limits>
#include <unordered_set>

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

    if (nextId_ == std::numeric_limits<int>::max()) {
        return -1;
    }

    const int taskId = nextId_++;
    tasks_.emplace_back(taskId, description);
    return taskId;
}

bool TaskManager::restoreTasks(const std::vector<Task>& restoredTasks,
                               int nextTaskId) {
    std::unordered_set<int> ids;
    int largestId = 0;

    for (const Task& task : restoredTasks) {
        if (task.getId() <= 0 || isWhitespaceOnly(task.getDescription()) ||
            !ids.insert(task.getId()).second) {
            return false;
        }

        largestId = std::max(largestId, task.getId());
    }

    if (nextTaskId < 0) {
        if (largestId == std::numeric_limits<int>::max()) {
            return false;
        }
        nextTaskId = largestId + 1;
    }

    if (nextTaskId <= largestId ||
        nextTaskId >= std::numeric_limits<int>::max()) {
        return false;
    }

    tasks_ = restoredTasks;
    nextId_ = nextTaskId;
    return true;
}

int TaskManager::getNextId() const {
    return nextId_;
}

const std::vector<Task>& TaskManager::getTasks() const {
    return tasks_;
}

bool TaskManager::completeTask(int id) {
    return setTaskCompleted(id, true);
}

bool TaskManager::setTaskCompleted(int id, bool completed) {
    const auto task = std::find_if(
        tasks_.begin(), tasks_.end(),
        [id](const Task& candidate) { return candidate.getId() == id; });

    if (task == tasks_.end()) {
        return false;
    }

    task->setCompleted(completed);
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
