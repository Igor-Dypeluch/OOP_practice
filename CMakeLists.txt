cmake_minimum_required(VERSION 3.28)
project(PR_1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_executable(PR_1
        main.cpp
        Apartment.cpp
        Apartment.h
        HotelRoom.h
        HotelRoom.cpp
        Accommodation.h
        Accommodation.cpp
        Vector.h
)