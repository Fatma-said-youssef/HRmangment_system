cmake_minimum_required(VERSION 3.16)

project(HRManagement VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ── Find Qt6 (falls back to Qt5 automatically) ──────────────────────────────
find_package(Qt6 QUIET COMPONENTS Core Widgets)
if(NOT Qt6_FOUND)
    find_package(Qt5 REQUIRED COMPONENTS Core Widgets)
    message(STATUS "Using Qt5")
else()
    message(STATUS "Using Qt6")
endif()

# ── Source files ─────────────────────────────────────────────────────────────
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    loginpage.cpp
    sidebarwidget.cpp
    dashboardpage.cpp
    employeespage.cpp
    documentspage.cpp
    profilepage.cpp
    attendancepage.cpp
    onboardingpage.cpp
    performancepage.cpp
    leavepage.cpp
    newsfeedpage.cpp
    benefitspage.cpp
    recruitmentpage.cpp
)

# ── Header files ─────────────────────────────────────────────────────────────
set(PROJECT_HEADERS
    mainwindow.h
    loginpage.h
    sidebarwidget.h
    dashboardpage.h
    employeespage.h
    documentspage.h
    profilepage.h
    attendancepage.h
    onboardingpage.h
    performancepage.h
    leavepage.h
    newsfeedpage.h
    benefitspage.h
    recruitmentpage.h
)

# ── Executable ───────────────────────────────────────────────────────────────
if(Qt6_FOUND)
    qt_add_executable(HRManagement
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
    )
else()
    add_executable(HRManagement
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
    )
endif()

# ── Link libraries ───────────────────────────────────────────────────────────
if(Qt6_FOUND)
    target_link_libraries(HRManagement PRIVATE Qt6::Core Qt6::Widgets)
else()
    target_link_libraries(HRManagement PRIVATE Qt5::Core Qt5::Widgets)
endif()

# ── Install / deploy ─────────────────────────────────────────────────────────
set_target_properties(HRManagement PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE    TRUE
)

if(Qt6_FOUND)
    qt_finalize_executable(HRManagement)
endif()

# ── Optional: Windows app icon ───────────────────────────────────────────────
# To add an icon, place HRManagement.ico in the project root and uncomment:
# if(WIN32)
#     target_sources(HRManagement PRIVATE resources.rc)
# endif()
