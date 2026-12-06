cmake_minimum_required(VERSION 3.30)
project(threadSafeBST C)

set(CMAKE_C_STANDARD 11)

add_executable(threadSafeBST main.c
        bstTest.c
        bstTest.h
        bst.c
        bst.h)
