cmake_minimum_required(VERSION 3.18) # Version à adapter si besoin

project(Puissance4 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED) # QWidget

add_executable(${PROJECT_NAME} main.cpp case.h case.cpp plateau.h plateau.cpp puissance4.cpp puissance4.h ia.cpp ia.h Individu.h Individu.cc population.h population.cc p4.cc p4.h images.qrc)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)
