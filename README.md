# Qt Starter App (Qt6 Widgets)

Small, clean Qt6 Widgets sample app meant to be a starting point for desktop projects.

## What is included
- CMake + C++17 project setup
- `MyProjectCore` static library for reusable app code
- Main window with menu bar, status bar, sidebar, stacked pages, and details panel
- Two demo sections: counter widget and app-info widget
- Minimal Qt Test suite for public API helpers

## Requirements
- CMake 3.16+
- Qt 6 (`Widgets`, `Test`)
- C++17 compiler

## Scripts
- `./scripts/configure.sh [Debug|Release]` - configure into `build/`
- `./scripts/build.sh` - build (auto-configures if needed)
- `./scripts/run.sh` - build and launch the app
- `./scripts/test.sh` - build and run tests
- `./scripts/clean.sh` - remove generated build artifacts

## Quick start
```sh
./scripts/configure.sh
./scripts/build.sh
./scripts/run.sh
```

## Project layout
- `src/` implementation files
- `include/MyProject/` public headers
- `tests/` Qt Test files
- `scripts/` helper scripts

## Extend it
- Add new widgets/views in `src/` + `include/MyProject/`
- Add navigation items and pages in `MainWindow`
- Add domain logic in `ApplicationController` or new modules
