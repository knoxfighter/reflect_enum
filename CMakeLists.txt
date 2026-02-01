cmake_minimum_required(VERSION 4.1)

project(reflect_enum)

#set(CMAKE_VERBOSE_MAKEFILE on)

add_library(reflect_enum STATIC
		reflect_enum.hpp
		reflect_enum_flags.hpp
		reflect_enum_general.hpp
)
target_compile_features(reflect_enum INTERFACE cxx_std_26)
set_target_properties(reflect_enum PROPERTIES LINKER_LANGUAGE CXX)
target_compile_options(reflect_enum INTERFACE -freflection)


include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests test.cpp test_flags.cpp)

target_link_libraries(tests PRIVATE GTest::gtest_main)
target_link_libraries(tests PRIVATE reflect_enum)

include(GoogleTest)
gtest_discover_tests(tests)
