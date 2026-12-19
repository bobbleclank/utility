cmake_minimum_required(VERSION 3.23)

project(bc_utility
  VERSION 0.1
)

option(BCUTILITY_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0
)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

include(cmake/CompilerWarnings.cmake)

add_subdirectory(include)

if(BCUTILITY_BUILD_TESTS)
  enable_testing()
  add_subdirectory(test)
endif()
