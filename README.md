# Sudoku Solver

A full-stack Sudoku solver with a **C++ backtracking engine** exposed via a REST API and a dark-themed interactive web frontend with step-by-step animation.

Built for SRM University — CCC End Term Project, 2nd Year 2nd Semester.

Repository: https://github.com/AnkurSaini200/Sudoku-Solver

---

## Project Structure

```
sudoku-solver/
├── CMakeLists.txt              # Build configuration
├── README.md
├── backend/
│   ├── main.cpp                # HTTP server (cpp-httplib) + API routes
│   ├── solver.h                # SudokuSolver class declaration
│   ├── solver.cpp              # Backtracking solver implementation
│   ├── httplib.h               # Header-only HTTP server (cpp-httplib)
│   └── json.hpp                # Header-only JSON (nlohmann/json)
└── frontend/
    └── index.html              # Full UI (HTML + CSS + JS, single file)
```

---

## Algorithms Used

| Algorithm | Where Used |
|---|---|
| **Backtracking** | Core solver — tries numbers 1–9, backtracks on failure |
| **Constraint Checking** | `isValid()` — checks row, column, and 3x3 box |
| **Greedy (first-empty-cell)** | Picks the next empty cell in order |

The solver records every placement and backtrack as a `Step`, enabling the frontend to replay the entire solving process frame-by-frame.

---

## Build & Run

### Prerequisites

```bash
# Ubuntu
sudo apt install cmake g++ libssl-dev

# Arch
sudo pacman -S cmake gcc openssl
```

### Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### Run

```bash
# From build/ directory
./sudoku-server
# Server running at http://localhost:8080
```

### Open Frontend

Open `frontend/index.html` in your browser. No npm or build step needed.

---

## API Endpoints

### `POST /solve`

Solve a puzzle and return the solution instantly.

**Request:**
```json
{
  "board": [[5,3,0,...], ...]
}
```

`0` represents an empty cell. The board must be a 9x9 array.

**Response:**
```json
{
  "solved": true,
  "board": [[5,3,4,...], ...],
  "difficulty": "Easy"
}
```

---

### `POST /solve-steps`

Solve and return every backtracking step for animation.

**Response:**
```json
{
  "solved": true,
  "board": [[...]],
  "difficulty": "Medium",
  "steps": [
    { "row": 0, "col": 2, "value": 4, "backtrack": false },
    { "row": 0, "col": 2, "value": 0, "backtrack": true }
  ]
}
```

---

### `GET /health`

```json
{ "status": "ok" }
```

---

## Features

- **Instant Solve** — sends puzzle to C++ backend, gets solution in under 1ms
- **Animated Steps** — watch backtracking happen cell by cell
- **Speed Control** — from slow-motion to fast
- **Live Stats** — step count, backtracks, solve time
- **3 Preset Puzzles** — Easy, Medium, Hard
- **Manual Input** — type your own puzzle with arrow key navigation
- **Conflict Detection** — highlights duplicate numbers in real-time
- **Difficulty Rating** — based on number of empty cells

---

## Tech Stack

| Layer | Tech |
|---|---|
| Solver Engine | C++17 |
| HTTP Server | [cpp-httplib](https://github.com/yhirose/cpp-httplib) (header-only) |
| JSON | [nlohmann/json](https://github.com/nlohmann/json) (header-only) |
| Frontend | Vanilla HTML / CSS / JS |
| Build | CMake |