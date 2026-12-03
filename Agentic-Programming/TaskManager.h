#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include "ITaskReader.h"
#include "ITaskWriter.h"

#include <vector>

class TaskManager : public ITaskReader, public ITaskWriter {
public:
    int addTask(const std::string& description) override;
    const std::vector<Task>& getTasks() const override;
    bool completeTask(int id) override;
    bool deleteTask(int id) override;

private:
    std::vector<Task> tasks_;
    int nextId_ = 1;
};

#endif  // TASK_MANAGER_H
