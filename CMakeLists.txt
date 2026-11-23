cmake_minimum_required(VERSION 4.3)
project(load_balancer C)

set(CMAKE_C_STANDARD 11)

add_compile_options(-Wall -Werror -pthread)

add_executable(load_balancer main.c
        feautures/simulation/algorithms.c
        feautures/simulation/algorithms.h
        feautures/file_manager/file_manager.c
        feautures/data.h
        feautures/simulation/simulator.c
        feautures/simulation/simulator.h
        feautures/file_manager/file_manager.h
        feautures/viewer/viewer.h
        feautures/viewer/viewer.c
        feautures/simulation_source/simulation_source_creator.c
        feautures/simulation_source/simulation_source_creator.h
        feautures/data/data_manager.c
        feautures/data/data_manager.h)
