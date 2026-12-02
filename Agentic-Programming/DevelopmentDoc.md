# Agnetic Programming Lab
## C++ Task Manager Application

### 1. Project Purpose

The purpose of this project is to develop a task managment application using C++ and Object-Oriented Programming (OOP) principles.

The application will allow users to organize and manage their daily tasks through a simple menu-driven interface.

### Main Features

- Add new tasks
- View all exsisting tasks 
- Mark tasks as complete
- Delete tasks
- Exsit the application safely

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
