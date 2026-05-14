# Device Manager Client Template

Qt6 Widgets template for a Linux device/driver manager client. The app uses a simple in-process C++ backend interface that the UI calls directly. Real driver calls, `/etc` writes, and service control are intentionally isolated behind replaceable services and mock-safe by default.

## What is included
- `device-manager-client` Qt executable
- `DeviceManagerCore` library with UI, backend, services, storage, and domain models
- Mock C++ backend demonstrating event-driven status/progress updates
- Installer workflow skeleton for dependency checks, build/install steps, config staging, and service enabling
- Profile preset system with bundled JSON presets
- Template extension points for real driver interface code
- Qt Test coverage for presets, profile application, backend events, and app metadata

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
- `./scripts/install_dev_deps.sh` - install Qt/CMake dev dependencies on Debian/Ubuntu

## Quick start
```sh
./scripts/configure.sh
./scripts/build.sh
./scripts/run.sh
```

## Project layout
- `include/DeviceManager/domain/` simple data models such as profiles, device status, dependency state, service status, and operation results
- `include/DeviceManager/backend/` direct C++ backend facade and mock driver interface
- `include/DeviceManager/services/` installer, dependency, profile, system config, and service-control workflows
- `include/DeviceManager/storage/` preset loading and active profile persistence
- `include/DeviceManager/ui/` Qt Widgets pages
- `resources/presets/` bundled JSON profile presets
- `resources/schemas/` profile schema example
- `tests/` Qt Test coverage

## Backend model
The UI talks to `DeviceBackend`, not directly to shell commands, `/etc`, systemd, or the kernel driver. The template uses `MockDeviceBackend` and `MockDriverInterface`.

Replace these later:
- `MockDriverInterface` with a real ioctl/sysfs/device-node adapter
- `SystemConfigService` with a privileged helper-backed implementation for `/etc` writes
- `ServiceControlService` with a safe service manager implementation
- `InstallerService` with the real driver build/install workflow

## Profiles
Bundled presets live under `resources/presets/`. Applying a profile writes the selected preset to the user config location through `FileProfileStore`. The future system target is shown as `/etc/device-manager-client/profiles/active.json`, but the template does not write to `/etc`.
