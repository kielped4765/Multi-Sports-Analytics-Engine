# Multi-Sports-Analytics-Engine

A modular C++17 sports roster ingestion, validation, and query engine designed for local Linux/WSL execution and eventual containerized deployment.

## 1. Prerequisites & Workspace Layout

Before building or running the program, verify your toolchain and repository layout:

* **Compiler & Standard:** `g++` with C++17 support (`-std=c++17`) and compiler warnings enabled (`-Wall -Wextra`).
* **Working Directory:** Execute all commands from the repository root (`~/Multi-Sports-Analytics-Engine`) so relative paths to `include/`, `src/`, and `data/` resolve properly.
* **Directory Structure:**
```text
Multi-Sports-Analytics-Engine/
├── include/
│ ├── Player.hpp # Core player data model
│ ├── DataParser.hpp # CSV parser interface
│ └── RosterManager.hpp # Roster storage, duplicate checks, and query interface
├── src/
│ ├── DataParser.cpp # CSV file reading and row validation
│ ├── RosterManager.cpp # Duplicate enforcement, aggregations, and queries
│ └── main.cpp # Application entry point and integration test harness
├── data/
│ ├── st_louis_city_sc_2026_roster.csv
│ ├── st_louis_cardinals_2026_roster.csv
│ ├── chicago_bears_2026_roster.csv
│ └── st_louis_blues_2026_27_roster.csv
└── docs/
├── PROJECT_ROADMAP.md
├── ARCHITECTURE.md
├── SYSTEM_DESIGN.md
└── TECHNICAL_DECISIONS.md

## 2. Step-by-Step Build & Execution

```bash
cd ~/Multi-Sports-Analytics-Engine
pwd
```
* **What this does:** Moves into the root directory containing `include/`, `src/`, and `data/` and prints the current path so you can verify relative file paths will resolve.

### Step 2: Verify Source and CSV Data Files
```bash
ls -la include src data
```
* **What this does:** Confirms that all `.hpp` headers, `.cpp` source files, and `.csv` roster datasets exist before compiling.

### Step 3: Compile and Link the Executable
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/DataParser.cpp src/RosterManager.cpp src/main.cpp -o roster_app
```
* **What this does:** Compiles each `.cpp` file into machine code and links them into a single binary named `roster_app`:
* `-std=c++17` — Enables C++17 language and library features (`std::optional`, `std::string_view`).
* `-Wall -Wextra` — Turns on compiler warnings to catch unused variables, type mismatches, or sign issues early.
* `-Iinclude` — Adds `include/` to the header search path so `#include "RosterManager.hpp"` resolves cleanly.
* `-o roster_app` — Writes the compiled executable to `./roster_app`.

### Step 4: Run the Application
```bash
./roster_app
```
* **What this does:** Executes the compiled binary and runs the end-to-end ingestion, validation, and query workflow defined in `src/main.cpp`.

### Step 5: Optional Compile-and-Run Shortcut
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/DataParser.cpp src/RosterManager.cpp src/main.cpp -o roster_app && ./roster_app
```
* **What this does:** Compiles and immediately launches `./roster_app` only if compilation and linking succeed with zero errors (`&&`).

### Step 6: Clean Up Build Artifacts (Optional)
```bash
rm -f roster_app
```
* **What this does:** Removes the compiled binary after testing so build artifacts stay out of your source tree.

## 3. Execution Pipeline & Internal Process

When `./roster_app` runs, execution moves through four sequential stages:

1. **Multi-File CSV Ingestion (`DataParser`):**
* `src/main.cpp` passes each path in `data/*.csv` to `RosterManager::loadFromCsv()`.
* `DataParser` opens each CSV file, skips the header row, splits columns (`name,jerseyNumber,position,salary,rosterStatus,league,team`), validates column counts and numeric fields, and returns parsed `Player` structs alongside line-level error messages.
* Missing files or malformed rows are recorded in the `errors` vector without aborting valid rows or crashing the run.
2. **Roster Population & Uniqueness Enforcement (`RosterManager`):**
* Each valid `Player` returned by `DataParser` is passed to `RosterManager::addPlayer()`.
* `isDuplicate()` checks whether both `name` and `team` already exist in `players_`. Exact same-team duplicates are rejected (`"Player already on roster"`) and logged to `errors`, while a player sharing a name on a different team is accepted.
3. **Read-Only Queries & Aggregations (`RosterManager`):**
* `playerCount()` returns the total number of loaded players, and `totalSalary()` sums payroll across all rosters using `long long` to prevent 32-bit integer overflow.
* Lookup and filter methods (`findPlayerByName`, `getPlayersByTeam`, `getPlayersByLeague`, `findPlayers`) are marked `const` and accept `std::string_view` parameters to inspect roster state without mutating data or copying strings.
* Single-player lookups return `std::optional<Player>`, yielding `std::nullopt` when no match exists.
4. **Console Verification & Diagnostics (`src/main.cpp`):**
* Prints total loaded players and combined salary.
* Tests manual `addPlayer()` insertion, same-team duplicate rejection, and cross-team insertion.
* Executes single-name lookups (hit and `std::nullopt` miss), team queries, league queries, and multi-field wildcard filters (`findPlayers`).
* Prints all collected parse and duplicate errors at the end of the run for inspection.

## 4. Expected Verification Output

With the sample CSV fixtures in `data/`, running `./roster_app` outputs:

* **Loaded summary:** `8` players loaded across MLS, MLB, NFL, and NHL rosters with a combined salary of `$81,470,000`.
* **Mutation checks:** Confirms `[Added]`, `[Duplicate Rejected]`, and `[Different Team Allowed]` behavior.
* **Query checks:** Confirms hit on `"Roman Bürki"`, `std::nullopt` on missing names, team/league counts, and filtered matches.
* **Collected errors (`2`):** Reports the intentional malformed line (`Line 5: expected 7 columns, got 3`) and the duplicate CSV entry (`Player 'Roman Bürki' on team 'St. Louis CITY SC': Player already on roster`).

## 5. Project Documentation

* [Project Roadmap](docs/PROJECT_ROADMAP.md) — Six-phase development plan and collaborative workflow.
* [Architecture](docs/ARCHITECTURE.md) — Repository layout and module responsibilities.
* [System Design](docs/SYSTEM_DESIGN.md) — Runtime data flow, boundaries, and deployment model.
* [Technical Decisions](docs/TECHNICAL_DECISIONS.md) — Key engineering tradeoffs and rationale.