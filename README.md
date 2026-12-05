# Advanced Programming (C++) — University of Tehran

Coursework and software engineering projects developed for the **Advanced Programming (ECE)** course at the University of Tehran. The repository progresses from foundational C++ logic and CSV data processing to object-oriented systems, a 2D game loop, and a full-featured web server application.

## Technical Highlights
- **Modern C++:** Modular `.hpp`/`.cpp` separation, STL containers, file/CSV parsing, and `Makefile` build workflows.
- **Object-Oriented Architecture:** Encapsulation, domain modeling, and state management (e.g., `UTBank` and 2D game entities).
- **End-to-End Application Design:** Command/request handling, data models, and web server integration in the capstone project (`UTCook`).

## Repository Structure

| Directory | Focus / Project | Key Contents & Structure |
| :--- | :--- | :--- |
| `A0/` | Warmup & Judge Setup | `src/main.cpp`, `tests/`, and `judge.sh` automated test runner. |
| `A1/` | Core C++ Logic & I/O | `src/main.cpp`, multi-case `tests/`, and `judge.sh`. |
| `A2/` | CSV Data Processing | `src/main.cpp`, `csv/songs.csv`, `csv/users.csv`, `tests/`, and `judge.sh`. |
| `A3/` | Multi-Problem Modularity | Independent solutions (`src/Q1.cpp`, `src/Q2.cpp`, `src/Q3.cpp`) with per-question `tests/`. |
| `A4/` | **UTBank** (OOP Banking System) | `Account`, `Customer`, `Loan`, and `UTBank` classes (`.hpp`/`.cpp`), `csv/` data, `Makefile`, and `tests/`. |
| `A5/` | **2D Farming Simulation** | `Game`, `Map`, and `Crops` modules, 2D sprite assets (crops, tools, terrain, characters), and `Makefile`. |
| `A6/` | **UTCook** (Recipe & Fridge Web Server) | Capstone C++ backend and web server for recipe, ingredient/fridge, and user workflows. |

## Build & Run
Projects with a `Makefile` (such as `A4` and `A5`) can be built directly with `make`:

```bash
cd A4
make
