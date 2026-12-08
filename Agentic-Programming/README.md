
# Little Steps

### A daily planner for a busy mind

*Simple steps. Less overwhelm. More focus.*

## Project Overview

Little Steps is an interactive daily planner developed
for the Agentic Programming Lab in ECE 2310.

The project originally began as a console-based C++
Task Manager. Following instructor feedback, it was
expanded into a graphical, web-based daily planner
while preserving the original C++ application.

The purpose of Little Steps is to help users organize
daily responsibilities, prioritize tasks, track habits,
and reflect on their accomplishments in a calming
and visually organized environment.

## Website Preview

![Little Steps Website](images/Little-Steps-Final-Design.png)

## Application Features

- Morning Check-In
- Top Three Priorities
- Must Do Today
- Tasks and To-Do List
- Brain Dump
- Quick Wins
- Movement Tracker
- Evening Reset
- Task completion progress indicator
- Date-specific planner records
- Responsive pastel website design
- Local JSON storage
- Original console Task Manager mode

## Technologies Used

- C++17
- HTML
- CSS
- JavaScript
- JSON
- HTTP REST API
- Visual Studio Code
- OpenAI Codex
- Git and GitHub

## Object-Oriented Programming Principles

### Single Responsibility Principle (SRP)

Each class has a specific primary responsibility.

| Class | Responsibility |
| --- | --- |
| Task | Stores individual task information |
| TaskManager | Manages task operations |
| TaskUI | Handles console interaction |
| DailyPlanner | Coordinates daily planner records |
| PlannerRecord | Stores information for one date |
| HabitTracker | Manages habit information |
| Journal | Manages notes and reflections |
| DataStorage | Saves and restores JSON data |
| PlannerApi | Handles API requests |
| WebServer | Manages the local HTTP server |
| ApplicationPaths | Resolves application file paths |

### Interface Segregation Principle (ISP)

The application uses two focused task interfaces:

- ITaskReader: Retrieves task information.
- ITaskWriter: Handles task modification operations.

TaskManager implements both interfaces, allowing
task retrieval and modification responsibilities
to remain separated.

## AI Coding Agents

Three specialized AI agents assisted throughout
the development process using OpenAI Codex.

| Agent | Responsibility |
| --- | --- |
| Developer | Implements and corrects application code |
| Evaluator | Reviews requirements, design, and code |
| Tester | Compiles and tests application functionality |

### Agent Specifications

- [Developer Agent](Agents/Developer.md)
- [Evaluator Agent](Agents/Evaluator.md)
- [Tester Agent](Agents/Tester.md)

### Human Programmer in the Loop

The human programmer directed the project architecture,
defined requirements, approved implementation plans,
reviewed evaluation and testing reports, approved
corrections, and performed manual application testing.

The development process followed an iterative workflow:

Developer -> Evaluator -> Tester -> Human Review
-> Corrections -> Reevaluation -> Retesting

## Development Documentation

The complete development process, original requirements,
instructor feedback, design decisions, testing results,
and application revisions are documented in:

[Development Document](DevelopmentDoc.md)

[Original Website Design Reference](images/Planner-Design-Reference.pdf)

## Compilation Instructions

From the Object-Oriented-Programming repository root,
compile the application using:

```bash
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -pthread -I Agentic-Programming/third_party Agentic-Programming/*.cpp -o Agentic-Programming/task_manager
```

## Running the Application

### Website Mode

```bash
./Agentic-Programming/task_manager --web
```

Open the following address in a web browser:

http://127.0.0.1:8080

The terminal must remain running while using the website.

Press Control + C to stop the server.

### Console Mode

```bash
./Agentic-Programming/task_manager
```

The original console application supports adding,
viewing, completing, and deleting tasks.

### Custom Port

```bash
./Agentic-Programming/task_manager --web --port 18080
```

Open:

http://127.0.0.1:18080

## Original Console Application

![Console Demonstration 1](images/TaskManager-Output1.png)

![Console Demonstration 2](images/TaskManager-Output2.png)

## Testing Results

During independent testing following the major
reliability corrections, the Tester Agent reported:

| Test Category | Passed | Failed |
| --- | --- | --- |
| Original Task Manager | 17 | 0 |
| Backend and Storage | 12 | 0 |
| HTTP API | 8 | 0 |
| Total Executed Tests | 37 | 0 |

All 37 executed tests passed during this testing round.

Browser-based testing was performed separately by
the human programmer.

Additional corrections were implemented after this
testing round and require further verification.

## Known Limitations

Browser-based automatic saving and restoration
remain inconsistent despite successful independent
backend and HTTP persistence tests.

The remaining browser revision conflict is currently
under investigation.

The Water Tracker was removed from the graphical
interface following manual testing. Backend water
fields were retained for compatibility with
existing saved records.

## Future Improvements

- Resolve remaining browser persistence issues.
- Improve frontend revision synchronization.
- Expand automated browser testing.
- Improve recovery of unsaved information.


## Model Context Protocol (MCP) and OOP

### How does MCP relate to Object-Oriented Programming?

Model Context Protocol (MCP) is a standardized
protocol that allows AI applications to communicate
with external tools, resources, and services.

MCP relates to Object-Oriented Programming because
both emphasize modularity, abstraction, clearly
defined interfaces, and separation of responsibilities.

### Single Responsibility Principle (SRP)

MCP allows tools to provide specific functionality,
similar to how OOP classes are designed to have
one primary responsibility.

In Little Steps, the Developer, Evaluator, and
Tester agents each have a specialized responsibility.

### Interface Segregation Principle (ISP)

MCP allows AI applications to discover and access
specific tools through defined interfaces.

This is similar to the ITaskReader and ITaskWriter
interfaces in Little Steps, which separate task
retrieval from task modification.

### Abstraction and Encapsulation

MCP allows an AI application to interact with tools
without needing to understand every internal
implementation detail.

Similarly, OOP classes expose methods through
interfaces while hiding internal implementation
details.

Although Little Steps does not directly implement
MCP, its modular architecture and specialized AI
agent responsibilities demonstrate related
software design principles.

### Reference

- [Model Context Protocol](https://modelcontextprotocol.io/)

## External Libraries and References

### External Libraries

- [cpp-httplib](https://github.com/yhirose/cpp-httplib)
  - Version: 0.69.0
  - License: MIT
  - Used for the local C++ HTTP server.

- [nlohmann/json](https://github.com/nlohmann/json)
  - Version: 3.12.0
  - License: MIT
  - Used for JSON serialization and persistent storage.

Library documentation and license notices are
included in the third_party directory.

### Online References

- [OpenAI Codex](https://developers.openai.com/codex/)
- [Visual Studio Code Documentation](https://code.visualstudio.com/docs)
- [C++ Reference](https://en.cppreference.com/)
- [MDN HTML Documentation](https://developer.mozilla.org/en-US/docs/Web/HTML)
- [MDN CSS Documentation](https://developer.mozilla.org/en-US/docs/Web/CSS)
- [MDN JavaScript Documentation](https://developer.mozilla.org/en-US/docs/Web/JavaScript)
- [MDN Fetch API](https://developer.mozilla.org/en-US/docs/Web/API/Fetch_API)
- [GitHub Documentation](https://docs.github.com/)

---

**Little Steps**

*A daily planner for a busy mind.*

Simple steps. Less overwhelm. More focus.

**Progress, not perfection.**
