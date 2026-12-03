# Agentic Programming Lab
## C++ Task Manager Application

### 1. Project Purpose

The purpose of this project is to develop a task management application using C++ and Object-Oriented Programming (OOP) principles.

The application will allow users to organize and manage their daily tasks through a simple menu-driven interface.

### Main Features

- Add new tasks
- View all existing tasks 
- Mark tasks as complete
- Delete tasks
- Exit the application safely

### OOP Principles

The project will demostrate the Single Responsibility Principle (SRP) by assigning specific responsibilities to different classes.

The Interfere Segregation Principle (ISP) will be applied by separating task operations into focused interfaces where appropriate.

### AI Coding Agents

1. Developer Agent - Implements the C++ code.
2. Evaluator Agent - Reviews the code and OOP design.
3. Tester Agent - Tests the program for errors.

The human programmer will oversee the design, review changes, and approve the implementations.

### 2. Application Design

The Task Manager will be a console-based C++ application
that allows users to manage their daily tasks.

When the program starts, the user will see a menu
with the following options:

1. Add a Task
2. View All Tasks
3. Mark a Task as Completed
4. Delete a Task
5. Exit

### User Inputs

The application will accept:
- A menu selection from 1 to 5.
- A task description when creating a new task.
- A task ID when completing or deleting a task.

### Expected Outputs

The application will display:
- A confirmation when a task is added.
- A list of tasks and their completion status.
- A message when a task is marked as completed.
- A confirmation when a task is deleted.
- An error message for invalid inputs.

### Constraints and Error Handling

- The program must not crash when invalid input is entered.
- Empty task descriptions will not be accepted.
- Each task must have a unique ID.
- Users cannot complete or delete a nonexistent task.
- The program must continue running until the user
  selects Exit.
- Tasks will be stored in memory during execution.
  Saving tasks between sessions is not required.

### Application Priorities

1. Correct functionality and reliable error handling.
2. Clear separation of responsibilities between classes.
3. Simple and easy-to-understand user interaction.
4. Readable, organized, and maintainable C++ code.

### 3. Object-Oriented Programming Class Design

The Task Manager application will use three main C++
classes: Task, TaskManager, and TaskUI.

### Task Class

The Task class represents an individual task.

Responsibilities:
- Store a unique task ID.
- Store the task description.
- Track whether the task is completed.
- Provide methods to access task information.
- Allow the completion status to be updated.

### TaskManager Class

The TaskManager class manages the collection of tasks.

Responsibilities:
- Add new tasks.
- Retrieve and display task information through TaskUI.
- Mark existing tasks as completed.
- Delete tasks using their unique IDs.
- Prevent operations on nonexistent tasks.

### TaskUI Class

The TaskUI class handles interaction with the user.

Responsibilities:
- Display the main menu.
- Receive and validate user input.
- Display task information.
- Display confirmation and error messages.
- Continue the menu until the user selects Exit.

### Single Responsibility Principle (SRP)

Each class will have one primary responsibility.

Task stores information about an individual task.

TaskManager handles task management operations.

TaskUI handles communication with the user.

Separating these responsibilities makes the program
easier to maintain, test, and modify.

### Interface Segregation Principle (ISP)

The application will use focused interfaces to
separate different task operations.

ITaskReader will provide methods for retrieving tasks.

ITaskWriter will provide methods for adding,
completing, and deleting tasks.

TaskManager will implement these interfaces.

This design allows other classes to depend only on
the operations they need instead of requiring
one large interface containing every operation.

### 4. AI Agent Specifications

The development process will use three specialized
AI agents with separate responsibilities.

#### Developer Agent

- Reads the development document.
- Implements the required C++ classes and interfaces.
- Modifies code based on approved feedback.
- Reports changes to the human programmer.

Agent instructions: [Developer Agent](agents/Developer.md)

#### Evaluator Agent

- Reviews the Developer Agent's implementation.
- Verifies that the code follows the requirements.
- Evaluates the use of SRP and ISP.
- Identifies design issues and recommends corrections.

Agent instructions: [Evaluator Agent](agents/Evaluator.md)

#### Tester Agent

- Compiles and executes the application.
- Tests valid and invalid user inputs.
- Compares expected results with actual results.
- Reports successful and failed test cases.

Agent instructions: [Tester Agent](agents/Tester.md)

### 5. Methods of Execution and Validation

The human programmer will act as the software
architect and oversee the development process.

The development workflow will follow these steps:

1. The Developer Agent implements the application.
2. The Evaluator Agent reviews the implementation.
3. The Tester Agent compiles and tests the application.
4. The human programmer reviews the reports.
5. The Developer Agent makes approved corrections.
6. The evaluation and testing process is repeated.

The application will be considered successful when
all required features operate correctly, invalid
inputs are handled safely, and the implementation
follows the documented OOP design.

The human programmer will approve major changes
before they are committed to GitHub.

### 6. Initial Evaluation and Testing Results

The Developer Agent successfully implemented the
initial C++17 Task Manager application.

The Evaluator Agent reviewed the source code and
determined that the application substantially
complies with the documented OOP design, including
SRP and ISP.

The Tester Agent compiled the application without
warnings or errors and executed 17 test cases.

- Total tests: 17
- Passed tests: 12
- Failed tests: 5
- Initial success rate: 70.6%

### Identified Issues

1. Task descriptions containing only spaces are accepted.
2. Malformed numeric inputs such as 3abc are accepted.
3. Decimal inputs such as 2.5 are partially accepted.
4. End-of-file input causes repeated menu prompts.
5. TaskManager accepts empty descriptions directly.

### Revised Application Requirements

Based on the evaluation and testing results, the
following requirements will be enforced:

- Reject empty and whitespace-only task descriptions.
- Validate the entire numeric input before accepting it.
- Reject decimal and mixed alphanumeric menu inputs.
- Handle end-of-file input by exiting safely.
- Enforce task description validation in TaskManager.
- Preserve unique task IDs after deleting tasks.
- Preserve the existing SRP and ISP class design.

### Human Programmer Decision

The human programmer approves the correction of
the five failed test cases.

The Developer Agent will implement the corrections.
The Evaluator Agent will review the updated code,
and the Tester Agent will repeat the original tests
to verify that the corrections are successful.

The target is to pass all 17 test cases without
introducing new errors.

### 7. Second Development Iteration

Following the initial evaluation and testing results,
the human programmer approved five corrections to
improve application reliability and input validation.

The Developer Agent modified two source files:

- TaskManager.cpp
- TaskUI.cpp

### Implemented Corrections

- Empty and whitespace-only descriptions are rejected.
- Malformed numeric inputs are rejected.
- Decimal menu inputs are rejected.
- End-of-file input is handled safely.
- TaskManager validates descriptions directly.
- Invalid task descriptions return -1 without
  creating a new task.

The Evaluator Agent reviewed the updated implementation
and confirmed that the corrections preserve the
original SRP and ISP design.

### 8. Updated Testing Results

The Tester Agent recompiled the updated application
using C++17 with strict compiler warnings enabled.

Compilation completed without warnings or errors.

| Test Results | Initial Version | Updated Version |
| --- | --- | --- |
| Total Tests | 17 | 17 |
| Passed | 12 | 17 |
| Failed | 5 | 0 |
| Success Rate | 70.6% | 100% |

All five previously failed test cases passed during
the second round of testing.

An additional direct API validation test also passed.

### 9. Human Programmer Validation

The human programmer manually compiled and executed
the application in Visual Studio Code.

The following operations were demonstrated successfully:

- Adding multiple tasks.
- Viewing existing tasks.
- Marking a task as completed.
- Deleting a completed task.
- Rejecting malformed numeric input.
- Rejecting decimal input.
- Preserving unique task IDs.
- Exiting the application safely.

The manual demonstration confirmed that all five
main application features operate as intended.

### 10. Known Limitations and Future Improvements

- Tasks are not saved between application sessions.
- Task ID integer overflow protection could be added.
- Duplicate task-search logic could be reduced.
- End-of-file messages could be improved.

These limitations do not prevent the application
from meeting its current functional testing goals.

### 11. Conclusion

The C++ Task Manager demonstrates Object-Oriented
Programming principles and AI-assisted development.

The Developer, Evaluator, and Tester agents worked
together through multiple development iterations
under the supervision of the human programmer.

The application improved from passing 12 out of 17
test cases to passing all 17 original test cases.

This project demonstrates the importance of clear
requirements, separate responsibilities, evaluation,
testing, and human oversight in agentic programming.
