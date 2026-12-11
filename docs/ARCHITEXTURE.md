# Multi-Sport_Analytics-Engine Architecture

This document describes the planned repository layout, current C++ modules, and how components fit together.

## Directory Structure

```text
Multi-Sport_Analytics-Engine/
├── CMakeLists.txt             # Root C++ build configuration
├── Dockerfile                 # Container build and runtime image definition
├── .gitignore                 # C++, build artifact, and Python ignore rules
├── README.md                  # Project overview and documentation index
├── docs/
│   ├── PROJECT_ROADMAP.md     # Six-phase plan and working methodology
│   └── ARCHITECTURE.md        # System layout, interfaces, and module roles
├── include/                   # Public C++ headers and engine interfaces
│   ├── Player.hpp             # Player entity definition (current)
│   ├── DataParser.hpp         # CSV parsing interface (current)
│   ├── RosterManager.hpp      # Roster storage, duplicate checks, and queries (current)
│   ├── SportsEngine.hpp       # Shared base engine interface (planned)
│   ├── FootballEngine.hpp     # Football rule engine interface (planned)
│   ├── HockeyEngine.hpp       # Hockey rule engine interface (planned)
│   ├── SoccerEngine.hpp       # Soccer rule engine interface (planned)
│   └── BaseballEngine.hpp     # Baseball rule engine interface (planned)
├── src/                       # C++ implementation files
│   ├── main.cpp               # Application entry point and test runner
│   ├── DataParser.cpp         # CSV parsing implementation (current)
│   ├── RosterManager.cpp      # Roster management implementation (current)
│   ├── SportsEngine.cpp       # Shared base engine logic (planned)
│   ├── FootballEngine.cpp     # Football state machine and rules (planned)
│   ├── HockeyEngine.cpp       # Hockey state machine and rules (planned)
│   ├── SoccerEngine.cpp       # Soccer state machine and rules (planned)
│   └── BaseballEngine.cpp     # Baseball state machine and rules (planned)
├── tests/                     # Automated unit and integration tests
│   ├── test_main.cpp
│   ├── test_football.cpp
│   └── test_hockey.cpp
└── analytics/                 # Python data processing and visualization scripts
    ├── __init__.py
    └── metrics.py