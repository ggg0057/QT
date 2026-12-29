cmake_minimum_required(VERSION 3.23)
project(QtNetworkLab VERSION 0.1 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Network Qml Quick QuickControls2)
qt_standard_project_setup(REQUIRES 6.5)
qt_add_executable(QtNetworkLab src/main.cpp)
target_compile_features(QtNetworkLab PRIVATE cxx_std_17)
target_link_libraries(QtNetworkLab PRIVATE
    Qt6::Core Qt6::Gui Qt6::Network Qt6::Qml Qt6::Quick Qt6::QuickControls2)
qt_add_resources(QtNetworkLab ui PREFIX "/" FILES src/Main.qml)

enable_testing()
add_test(NAME qt_network_smoke COMMAND QtNetworkLab --check)
set_tests_properties(qt_network_smoke PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software"
    TIMEOUT 20)
