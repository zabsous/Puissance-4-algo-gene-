cmake_minimum_required(VERSION 3.5)

project(puissance4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(puissance4 main.cpp Individu.cc Individu.h population.h population.cc p4.h p4.cc)

install(TARGETS puissance4
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
