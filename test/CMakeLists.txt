FetchContent_MakeAvailable(googletest)

add_executable(test_bcutility)
target_sources(test_bcutility
  PRIVATE
    fixed_decimal_test.cpp
    inplace_string_test.cpp
    integer_test.cpp
    padded_string_test.cpp
  PRIVATE
    FILE_SET HEADERS
    FILES
      operator_concepts.h
)
target_link_libraries(test_bcutility
  PRIVATE
    bcutility_warnings
    bcutility
    GTest::gtest_main
    GTest::gtest
)
target_compile_features(test_bcutility
  PRIVATE
    cxx_std_23
)

add_test(
  NAME test_bcutility
  COMMAND test_bcutility
)
