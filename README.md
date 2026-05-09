# Game Leaderboard System

A simple Windows console-based tournament management system written in C++.

## Overview

This application manages teams, schedules matches, simulates match outcomes, and displays a leaderboard. It uses a linked list for team storage, a queue for upcoming match schedules, and a stack for activity logs.

## Features

- Register new teams
- Schedule matches on available dates
- View upcoming matches
- Simulate the next scheduled match
- Track match results and update team statistics
- Display a sorted leaderboard by team points
- Store recent activity in a log stack
- Save and load system state using text files

## Files

- `Gameleaderboardsystem.cpp` - Main application source code.
- `teams.txt` - Saved team data (created at runtime).
- `matches.txt` - Saved match schedule data (created at runtime).

## Build Instructions

### Using g++

```bash
g++ -std=c++17 -Wall -Wextra Gameleaderboardsystem.cpp -o Gameleaderboardsystem.exe
```

### Using Visual Studio

1. Open Visual Studio.
2. Create a new Console Application project.
3. Add `Gameleaderboardsystem.cpp` to the project.
4. Build and run the project.

## Run Instructions

1. Run the compiled executable: `Gameleaderboardsystem.exe`
2. Use the menu options to register teams, schedule matches, simulate games, and view the leaderboard.
3. Choose `Save & Exit` from the menu to persist data to `teams.txt` and `matches.txt`.

## Notes

- This program is designed for Windows and uses `windows.h` for console color control and `system("cls")` for screen clearing.
- If no saved data exists, the program seeds default teams and matches on first run.
- Matches are simulated with random outcomes.

## License

This project is provided as-is with no warranty.
