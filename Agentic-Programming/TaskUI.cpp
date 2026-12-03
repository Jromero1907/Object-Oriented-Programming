#include "TaskUI.h"

#include <cctype>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

bool readInteger(const std::string& prompt, int& value) {
    std::cout << prompt;
    std::string input;
    if (!std::getline(std::cin, input)) {
        return false;
    }

    try {
        std::size_t parsedCharacters = 0;
        const long long parsedValue = std::stoll(input, &parsedCharacters);

        while (parsedCharacters < input.size() &&
               std::isspace(static_cast<unsigned char>(input[parsedCharacters]))) {
            ++parsedCharacters;
        }

        if (parsedCharacters != input.size() ||
            parsedValue < std::numeric_limits<int>::min() ||
            parsedValue > std::numeric_limits<int>::max()) {
            return false;
        }

        value = static_cast<int>(parsedValue);
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    } catch (const std::out_of_range&) {
        return false;
    }
}

}  // namespace

TaskUI::TaskUI(ITaskReader& reader, ITaskWriter& writer)
    : reader_(reader), writer_(writer) {}

void TaskUI::run() {
    bool running = true;

    while (running) {
        displayMenu();

        int choice = 0;
        if (!readInteger("Select an option: ", choice)) {
            if (std::cin.eof()) {
                std::cout << "\nInput ended. Exiting.\n";
                return;
            }

            std::cout << "Invalid input. Please enter a number from 1 to 5.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addTask();
                break;
            case 2:
                displayTasks();
                break;
            case 3:
                completeTask();
                break;
            case 4:
                deleteTask();
                break;
            case 5:
                running = false;
                std::cout << "Goodbye.\n";
                break;
            default:
                std::cout << "Invalid option. Please select a number from 1 to 5.\n";
                break;
        }

        if (std::cin.eof()) {
            std::cout << "\nInput ended. Exiting.\n";
            return;
        }
    }
}

void TaskUI::displayMenu() const {
    std::cout << "\nTask Manager\n"
              << "1. Add a Task\n"
              << "2. View All Tasks\n"
              << "3. Mark a Task as Completed\n"
              << "4. Delete a Task\n"
              << "5. Exit\n";
}

void TaskUI::addTask() {
    std::cout << "Enter task description: ";
    std::string description;
    if (!std::getline(std::cin, description)) {
        return;
    }

    const int taskId = writer_.addTask(description);
    if (taskId < 0) {
        std::cout << "Task description cannot be empty or whitespace-only.\n";
        return;
    }

    std::cout << "Task added with ID " << taskId << ".\n";
}

void TaskUI::displayTasks() const {
    const std::vector<Task>& tasks = reader_.getTasks();

    if (tasks.empty()) {
        std::cout << "No tasks found.\n";
        return;
    }

    for (const Task& task : tasks) {
        std::cout << task.getId() << ". " << task.getDescription() << " ["
                  << (task.isCompleted() ? "Completed" : "Incomplete") << "]\n";
    }
}

void TaskUI::completeTask() {
    int id = 0;
    if (!readInteger("Enter task ID to complete: ", id)) {
        std::cout << "Invalid task ID.\n";
        return;
    }

    if (writer_.completeTask(id)) {
        std::cout << "Task marked as completed.\n";
    } else {
        std::cout << "Task not found.\n";
    }
}

void TaskUI::deleteTask() {
    int id = 0;
    if (!readInteger("Enter task ID to delete: ", id)) {
        std::cout << "Invalid task ID.\n";
        return;
    }

    if (writer_.deleteTask(id)) {
        std::cout << "Task deleted.\n";
    } else {
        std::cout << "Task not found.\n";
    }
}
