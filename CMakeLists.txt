cmake_minimum_required(VERSION 3.16)
project(ParkingLotSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-Wall -Wextra)

include_directories(include)

set(CORE_SOURCES
    src/Vehicle.cpp
    src/ParkingSpot.cpp
    src/ParkingTicket.cpp
    src/FeeStrategy.cpp
    src/DisplayBoard.cpp
    src/ParkingLot.cpp
)

# Core logic as a static library so both the app and the test binary
# link against the exact same compiled objects.
add_library(parking_core STATIC ${CORE_SOURCES})
target_include_directories(parking_core PUBLIC include)

add_executable(parking_lot_demo src/main.cpp)
target_link_libraries(parking_lot_demo PRIVATE parking_core)

enable_testing()
add_subdirectory(tests)
