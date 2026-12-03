#include "Task.h"

Task::Task(int id, const std::string& description)
    : id_(id), description_(description), completed_(false) {}

int Task::getId() const {
    return id_;
}

const std::string& Task::getDescription() const {
    return description_;
}

bool Task::isCompleted() const {
    return completed_;
}

void Task::markCompleted() {
    completed_ = true;
}
