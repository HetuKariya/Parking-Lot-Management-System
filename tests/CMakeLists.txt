add_executable(run_tests
    TestMain.cpp
    FeeStrategyTests.cpp
    ParkingSpotTests.cpp
    ParkingLotTests.cpp
)

target_link_libraries(run_tests PRIVATE parking_core)
target_include_directories(run_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ../include)

add_test(NAME UnitTests COMMAND run_tests)
