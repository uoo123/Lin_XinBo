cmake_minimum_required(VERSION 3.10)
project(VTP)
set(SOURCES
    include/vector.h
    include/timer.h
    src/Vector.cpp  
    src/Timer.cpp 
    main.cpp
    )
include_directories(include)
add_executable(vectortest ${SOURCES})