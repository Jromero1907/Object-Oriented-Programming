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
    bool setTaskCompleted(int id, bool completed);
    bool deleteTask(int id) override;

    // Replaces the in-memory tasks when restoring a validated planner record.
    // The original reader/writer interface remains unchanged.
    bool restoreTasks(const std::vector<Task>& restoredTasks,
                      int nextTaskId = -1);
    int getNextId() const;

private:
    std::vector<Task> tasks_;
    int nextId_ = 1;
};

#endif  // TASK_MANAGER_H
