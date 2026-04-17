cmake_minimum_required(VERSION 3.16)
project(PostureViewerNext2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

# Tell CMake where Qt is installed
set(CMAKE_PREFIX_PATH "C:/Qt/6.10.2/msvc2022_64/lib/cmake")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(PostureViewerNext2
    main.cpp
    MainWindow.cpp
    MainWindow.h
    GridImageLabel.h
    ImageSlot.cpp
    ImageSlot.h
 "GridImageLabel.cpp" "PatientDataManager.h" "PatientDataManager.cpp")

target_link_libraries(PostureViewerNext2 Qt6::Widgets)

