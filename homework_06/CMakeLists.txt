add_library(ballistics src/ballistics.cpp)
target_include_directories(ballistics PUBLIC include)

add_executable(ballistics_cli src/main.cpp)
target_link_libraries(ballistics_cli PRIVATE ballistics)

enable_testing()
find_package(GTest REQUIRED)

add_executable(ballistics_tests test/ballistics_tests.cpp)
target_link_libraries(ballistics_tests PRIVATE ballistics GTest::GTest GTest::Main)

add_test(NAME BallisticsTests COMMAND ballistics_tests)