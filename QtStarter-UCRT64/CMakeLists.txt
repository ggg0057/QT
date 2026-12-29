cmake_minimum_required(VERSION 3.23)
project(HelloQt LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2)
qt_standard_project_setup()

qt_add_executable(app main.cpp)
qt_add_resources(app ui PREFIX "/" FILES Main.qml)
target_link_libraries(app PRIVATE Qt6::Quick Qt6::QuickControls2)
