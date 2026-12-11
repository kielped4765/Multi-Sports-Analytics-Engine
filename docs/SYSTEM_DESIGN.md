# Multi-Sport-Analytics-Engine System Design

This document describes how Multi-Sport-Analytics-Engine processes data, enforces rules and state transitions, exposes queries and analytics, and runs across local and containerized environments.

## System Overview

Multi-Sport-Analytics-Engine is a modular C++17 engine structured into layered components so data ingestion, roster storage, sport rule validation, and analytics remain decoupled:

1. **Ingestion & Parsing Layer (`DataParser`):** Reads raw input sources (starting with CSV roster files), validates row structure and field types, converts valid rows into domain models (`Player`), and collects non-fatal parse diagnostics without crashing batch loads.
2. **Roster & State Management Layer (`RosterManager` and Sport State Engines):** Stores validated records in memory, enforces business invariants (such as case-sensitive `name` + `team` uniqueness), and validates state transitions for sport rules and game flow.
3. **Query & Analytics Layer (`RosterManager` queries & `analytics/`):** Serves lookups and filtered views (`std::optional<Player>` for single hits, `std::vector<Player>` for collections, totals/counts) and pairs with Python utilities (`analytics/metrics.py`) for downstream metric calculation and visualization.
4. **Execution & Delivery Layer (`main.cpp`, `CMakeLists.txt`, `Dockerfile`):** Drives local verification in WSL/Linux (`g++` / CMake) and packages the application into a container image for deployment (such as Azure Container Apps).

## Data Flow & Component Interactions

### 1. Roster Ingestion & Query Flow

```text
CSV File -> DataParser::parsePlayersFromCsv() -> std::vector<Player> + parseErrors
                                                      |
                                                      v
                                        RosterManager::loadFromCsv()
                                                      |
                                     +----------------+----------------+
                                     |                                 |
                              isDuplicate()                       !isDuplicate()
                           (name + team match)                         |
                                     |                                 v
                              Append error                     Store in players_
                                                                       |
                                                                       v
                                        Queries: findPlayerByName / getPlayersByTeam /
                                                 getPlayersByLeague / findPlayers /
                                                 playerCount / totalSalary

## Runtime Data Flow

### 1. Current Roster Ingestion & Query Flow
* **`DataParser` isolation:** Isolates file I/O and field parsing from roster business rules, returning parsed `Player` records alongside line-level parse errors.
* **`RosterManager::loadFromCsv()` batch flow:** Forwards line-level parse errors, attempts `addPlayer()` for each parsed `Player`, and records duplicate rejections (`"player already on roster"`) while continuing through the remaining records.
* **`const` query guarantees:** Read methods are `const` so callers can query state without mutating the roster.

### 2. Planned Engine & Event Flow (Phases 2–5)
* **Rule & State Validation:** Sport-specific engines (`FootballEngine`, `HockeyEngine`, `SoccerEngine`, `BaseballEngine` behind `SportsEngine`) evaluate proposed state changes against sport rules and reject invalid transitions explicitly.
* **Event Streams & Analytics:** Simulated or ingested play-by-play events update game/roster state and feed analytical queries or Python scripts in `analytics/` for higher-level metrics.
* **Service Boundary:** Once core domain logic and tests stabilize, an API layer can wrap engine operations over HTTP inside a container image.

## Error Handling & Boundaries

* **Non-Destructive Batch Loading:** Malformed rows or duplicate entries are reported via error collections/messages rather than aborting valid rows in the same load pass.
* **Explicit Missing-Value Semantics:** Single-record lookups return `std::optional<Player>` (`std::nullopt` when absent) rather than sentinel structs or exceptions for normal misses.
* **Overflow Safety:** Salary aggregation uses `long long` so combined totals do not overflow 32-bit integers.
* **Environment Portability:** Standard C++17 and relative paths are used so builds in WSL/Linux (`g++` / CMake) translate cleanly into container images.

## Deployment & Runtime Model

* **Local Development:** Compiled and executed in Linux/WSL using C++17 (`-Wall -Wextra`) against project headers (`-Iinclude`).
* **Containerized Runtime:** Built via `Dockerfile` into a lean runtime image containing the compiled binary and any required data files, suitable for serverless container hosting such as Azure Container Apps with scale-to-zero when idle.

## Post-File Documentation Updates

After each code file is completed, update this document whenever runtime data flow, module boundaries, error behavior, or deployment assumptions change.