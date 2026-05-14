cmake_minimum_required(VERSION 3.16)

project(
    DeviceManagerClient
    VERSION 0.1.0
    DESCRIPTION "Qt client template for managing a Linux device driver"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

include(CTest)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(DeviceManagerCore STATIC
    resources/resources.qrc

    include/DeviceManager/ApplicationController.hpp
    include/DeviceManager/app/AppInfo.hpp
    include/DeviceManager/backend/DeviceBackend.hpp
    include/DeviceManager/backend/DriverInterface.hpp
    include/DeviceManager/backend/MockDeviceBackend.hpp
    include/DeviceManager/backend/MockDriverInterface.hpp
    include/DeviceManager/domain/Dependency.hpp
    include/DeviceManager/domain/DeviceCommand.hpp
    include/DeviceManager/domain/DeviceStatus.hpp
    include/DeviceManager/domain/InstallStep.hpp
    include/DeviceManager/domain/OperationResult.hpp
    include/DeviceManager/domain/Profile.hpp
    include/DeviceManager/domain/ServiceStatus.hpp
    include/DeviceManager/services/DependencyService.hpp
    include/DeviceManager/services/InstallerService.hpp
    include/DeviceManager/services/ProfileService.hpp
    include/DeviceManager/services/ServiceControlService.hpp
    include/DeviceManager/services/SystemConfigService.hpp
    include/DeviceManager/storage/FileProfileStore.hpp
    include/DeviceManager/storage/PresetRepository.hpp
    include/DeviceManager/storage/ProfileStore.hpp
    include/DeviceManager/ui/DevicePage.hpp
    include/DeviceManager/ui/EventLogWidget.hpp
    include/DeviceManager/ui/InstallerPage.hpp
    include/DeviceManager/ui/MainWindow.hpp
    include/DeviceManager/ui/OverviewPage.hpp
    include/DeviceManager/ui/ProfilesPage.hpp
    include/DeviceManager/ui/SettingsPage.hpp

    src/app/AppInfo.cpp
    src/app/ApplicationController.cpp
    src/backend/MockDeviceBackend.cpp
    src/backend/MockDriverInterface.cpp
    src/domain/Profile.cpp
    src/services/DependencyService.cpp
    src/services/InstallerService.cpp
    src/services/ProfileService.cpp
    src/services/ServiceControlService.cpp
    src/services/SystemConfigService.cpp
    src/storage/FileProfileStore.cpp
    src/storage/PresetRepository.cpp
    src/ui/DevicePage.cpp
    src/ui/EventLogWidget.cpp
    src/ui/InstallerPage.cpp
    src/ui/MainWindow.cpp
    src/ui/OverviewPage.cpp
    src/ui/ProfilesPage.cpp
    src/ui/SettingsPage.cpp
)

target_include_directories(DeviceManagerCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(DeviceManagerCore
    PUBLIC
        Qt6::Widgets
)

target_compile_features(DeviceManagerCore
    PUBLIC
        cxx_std_17
)

add_executable(device-manager-client
    src/main.cpp
)

target_link_libraries(device-manager-client
    PRIVATE
        DeviceManagerCore
)

if(BUILD_TESTING)
    find_package(Qt6 REQUIRED COMPONENTS Test)

    add_executable(DeviceManagerTests
        tests/test_template_architecture.cpp
    )

    target_link_libraries(DeviceManagerTests
        PRIVATE
            DeviceManagerCore
            Qt6::Test
    )

    add_test(
        NAME DeviceManagerTests
        COMMAND DeviceManagerTests
    )
endif()
