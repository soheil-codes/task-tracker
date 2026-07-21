<div align="center">

# UT-Board Todo

**A terminal-based task management app built in C**

Organize your work into Boards, Lists, and Tasks — all from the command line.

</div>

---

## What is this?

UT-Board Todo is a simple, file-based todo manager inspired by Trello's board-list-task hierarchy. It stores everything as CSV files so your data persists between sessions. Sign up, log in, create boards, and start organizing.

## How It Works

```
Board (e.g. "Work Project")
  └── List (e.g. "Backlog", "In Progress", "Done")
        └── Task (name, deadline, priority 1–10)
```

You navigate through numbered menus using `0` to go back at any level.

## Getting Started

### Prerequisites

- A C compiler (GCC, Clang, or MSVC)
- No external libraries needed — just the C standard library

### Compile & Run

```bash
# Linux / macOS
gcc -o utboard main.c main_funcs.c linked_lists.c
./utboard

# Windows (MSVC)
cl main.c main_funcs.c linked_lists.c
utboard.exe
```

## Menu Walkthrough

### 1. Main Menu

| Option | Action |
|--------|--------|
| `1` | Sign up — creates a new user account and a `user_<name>/` folder |
| `2` | Log in — enter your credentials to access your boards |
| `0` | Exit the program |

### 2. Board Menu (after login)

| Option | Action |
|--------|--------|
| `1` | View Boards — lists all your boards, then type a board name to open it |
| `2` | Create New Board — enter a name for your new board |
| `3` | Delete Board — enter the name of a board to remove it |
| `0` | Log out |

### 3. Lists Menu (inside a Board)

| Option | Action |
|--------|--------|
| `1` | View Lists — lists all lists in the board, type a name to open it |
| `2` | Create New List — add a list (e.g. "To Do", "In Progress") |
| `3` | Delete List — remove a list and its tasks |
| `0` | Go back to Board Menu |

### 4. Tasks Menu (inside a List)

| Option | Action |
|--------|--------|
| `1` | View Tasks — shows all tasks with due dates and priorities |
| `2` | Add Task — enter name, deadline (`DD MM YYYY`), and priority (`1–10`) |
| `3` | Edit Task — update a task's name, deadline, or priority |
| `4` | Delete Task — remove a task by name |
| `5` | Move Task — move a task to another list in the same board |
| `6` | Sort by Priority — reorder tasks (highest priority first) |
| `7` | Sort by Deadline — reorder tasks (earliest due date first) |
| `0` | Go back to Lists Menu |

## Features

- **User accounts** — each user gets their own isolated data folder
- **Board / List / Task hierarchy** — organize work exactly like Trello
- **Deadline reminders** — on login, tasks due within 3 days are displayed automatically
- **Priority system** — rate tasks from 1 (low) to 10 (critical)
- **Sorting** — sort any list by priority or deadline with one command
- **Move tasks** — transfer tasks between lists without recreating them
- **Persistent storage** — everything saves to CSV files, so nothing is lost on exit
- **Cross-platform** — works on Windows, Linux, and macOS

## File Structure

All data lives inside your user folder (`user_<username>/`) as CSV files:

```
user_<username>/
  boards.csv                    # list of board names
  <BoardName>.csv               # list names in that board
  <BoardName>_<ListName>.csv    # tasks in that list (name, date, priority)
```

## Quick Example

```
Welcome to your UT-Board Todo program

1. Sign up
2. Login
0. Exit
> 1
Enter <username> and <password> separated by space:
alice mypassword
Sign up successful! Please login.

> 2
Enter <username> <password> separated by space:
alice mypassword
Login successful!
Enter today's date (DD MM YYYY): 21 7 2026

--- Board Menu ---
1. View Boards
2. Create New Board
3. Delete Board
0. Go Back
> 2
Enter new board name: University

--- Lists Menu ---
2. Create New List
> 2
Enter new list name: Assignments

--- Tasks Menu ---
2. Add Task
> 2
Enter Task name: Math Homework
Enter Deadline (DD MM YYYY): 25 7 2026
Enter Priority (1-10): 8
Task added successfully!
```

---

<div align="center">

Built as a systems programming project — no frameworks, no dependencies, just C.

</div>
