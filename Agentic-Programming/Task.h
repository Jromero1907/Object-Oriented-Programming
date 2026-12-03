#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
public:
    Task(int id, const std::string& description);

    int getId() const;
    const std::string& getDescription() const;
    bool isCompleted() const;
    void markCompleted();

private:
    int id_;
    std::string description_;
    bool completed_;
};

#endif  // TASK_H
