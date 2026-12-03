#ifndef ITASK_WRITER_H
#define ITASK_WRITER_H

#include <string>

class ITaskWriter {
public:
    virtual ~ITaskWriter() = default;

    virtual int addTask(const std::string& description) = 0;
    virtual bool completeTask(int id) = 0;
    virtual bool deleteTask(int id) = 0;
};

#endif  // ITASK_WRITER_H
