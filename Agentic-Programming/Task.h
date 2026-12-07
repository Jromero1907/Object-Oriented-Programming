#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
public:
    Task(int id, const std::string& description, bool completed = false);

    int getId() const;
    const std::string& getDescription() const;
    bool isCompleted() const;
    void markCompleted();
    void setCompleted(bool completed);

private:
    int id_;
    std::string description_;
    bool completed_;
};

#endif  // TASK_H
