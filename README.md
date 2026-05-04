# USM Campus Navigation System

**Author:** Sagun Ghimire, Saimon Thapa, Sujan Gautam
**Course:** CSC 307 — Data Structures and Algorithm Analysis
**Semester:** Spring 2026

---

## 1. Prerequisites & Environment

Before running this project, ensure your system meets the following requirements:

* **Operating System:** Windows 10 / Windows 11
* **Compiler:** GCC 11.0+ (MinGW-w64 recommended for Windows) or any C++11-compatible compiler
* **Build System:** `g++` via command line, or the provided `build.bat` script

### Required Libraries

This project uses only the **C++ Standard Library** — no external libraries are required.

* **`<iostream>`, `<string>`, `<vector>`, `<unordered_map>`, `<utility>`**: Core data structures and I/O
* **`<queue>`, `<climits>`**: Used internally by Dijkstra's Algorithm (min-heap priority queue)
* **`<fstream>`, `<sstream>`**: CSV file parsing for persistent storage
* **`<windows.h>`** *(Windows only)*: Enables ANSI escape code support for colored terminal output

---

## 2. Installation & Setup

1. **Install a C++ Compiler:**
   * Download and install [MinGW-w64](https://www.mingw-w64.org/) (includes `g++`).
   * During installation, select architecture `x86_64` and add it to your system `PATH`.

2. **Verify Installation:**
   ```bash
   g++ --version
   ```
   You should see a version number (e.g., `g++ 11.x.x`).

3. **Obtain the Project Files:**
   * Either download the project ZIP and extract it, or clone the repository:
     ```bash
     git clone [URL]
     ```

4. **Ensure Data Files Are Present:**
   * Confirm that `buildings.csv` and `paths.csv` are in the **same directory** as the executable. These files provide the default campus dataset loaded at startup.

---

## 3. Build Instructions

**Using the Provided Batch Script (Recommended on Windows):**

Double-click `build.bat`, or run it from a terminal:
```bash
build.bat
```
This will compile the project and automatically launch `campus_nav.exe`.

**Using Command Line Manually:**
```bash
g++ -std=c++11 -Wall -o campus_nav.exe main.cpp Graph.cpp
```

**Using an IDE (e.g., Visual Studio / VS Code):**
* Open the project folder in VS Code with the C/C++ extension installed.
* Use the integrated terminal and run the manual command above.
* Alternatively, configure a `tasks.json` build task pointing to `g++`.

---

## 4. Execution Guide

* **Executable Name:** `campus_nav.exe`
* **How to Run:**
  ```bash
  .\campus_nav.exe
  ```
* **No command-line arguments are required.** The program launches an interactive menu-driven CLI.
* **Assets / Working Directory:** The executable **must be run from the same directory** as `buildings.csv` and `paths.csv`. These files are loaded automatically on startup. Running from a different directory will result in an empty graph.

**Menu Options at a Glance:**

| Option | Action |
|--------|--------|
| 1 | Add a new building (vertex) |
| 2 | Add a path between two buildings (edge + distance) |
| 3 | View all buildings |
| 4 | View all paths |
| 5 | Find the shortest path (Dijkstra's Algorithm) |
| 6 | Update the distance of an existing path |
| 7 | Remove a specific path |
| 8 | Remove a building and all its connected paths |
| 9 | Save current data to `buildings.csv` / `paths.csv` |
| 10 | Load data from `buildings.csv` / `paths.csv` |
| 11 | View a building's location on the ASCII campus map |
| 12 | Exit the application |

---

## 5. Troubleshooting / Known Issues

* **`'g++' is not recognized`:** Ensure MinGW-w64 is correctly installed and its `bin` folder is added to your system `PATH` environment variable. Restart your terminal after updating `PATH`.
* **`buildings.csv` / `paths.csv` not found:** Make sure you run `campus_nav.exe` from the project root directory (where the CSV files are located), not from a subdirectory.
* **ANSI colors not displaying correctly:** The program automatically enables Virtual Terminal Processing on Windows. If colors still appear as raw escape codes, try running in **Windows Terminal** or **PowerShell** instead of the legacy Command Prompt (`cmd.exe`).
* **`No path found` when one should exist:** Verify the building names are spelled and capitalized exactly as stored. Building names are case-sensitive.
* **Data not persisting between sessions:** Remember to use **Option 9 (Save Data)** before exiting. Changes are held in memory only until saved.
