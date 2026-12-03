#ifndef TASK_UI_H
#define TASK_UI_H

#include "ITaskReader.h"
#include "ITaskWriter.h"

class TaskUI {
public:
    TaskUI(ITaskReader& reader, ITaskWriter& writer);

    void run();

private:
    void displayMenu() const;
    void addTask();
    void displayTasks() const;
    void completeTask();
    void deleteTask();

    ITaskReader& reader_;
    ITaskWriter& writer_;
};

#endif  // TASK_UI_H
