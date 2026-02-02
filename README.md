# CLITodo

A robust, color-coded CLI Task Manager for developers.

## Features

- **Add Tasks**: Quickly add tasks with descriptions, due dates, and priorities.
- **Edit & Delete**: Manage your task life cycle easily.
- **Persistent Storage**: Tasks are saved to `~/Documents/.todo_tasks.txt`.
- **Color Coded UI**:
  - Priority 1 (High) -> Red
  - Priority 2 (Medium) -> Yellow
  - Priority 3 (Low) -> Cyan
- **Mark as Done**: Keep track of completed tasks (In Progress).

## Installation

Requires a C++ compiler supporting C++17.

```bash
g++ -std=c++17 main.cpp task.cpp -o todo
```

## Usage

Run the tool:

```bash
./todo
```

### Commands

- **add (a)**: Add a new task.
- **list (l)**: View all tasks.
- **edit (e)**: Edit an existing task's details.
- **delete (d)**: Remove a task permanently.
- **complete (c)**: (Coming Soon) Mark a task as finished.
- **exit**: Close the application.

## priorities

- **1**: Critical (Red)
- **2**: Important (Yellow)
- **3**: Normal (Cyan)

## Project Structure

- `main.cpp`: Main application loop and command processing.
- `task.cpp/h`: Task logic, file persistence, and data structure.
- `colors.h`: ANSI color definitions.
