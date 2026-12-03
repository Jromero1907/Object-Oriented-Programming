#ifndef ITASK_READER_H
#define ITASK_READER_H

#include "Task.h"

#include <vector>

class ITaskReader {
public:
    virtual ~ITaskReader() = default;

    virtual const std::vector<Task>& getTasks() const = 0;
};

#endif  // ITASK_READER_H
