add_library(bcutility INTERFACE)
target_sources(bcutility
  INTERFACE
    FILE_SET HEADERS
    FILES
      bc/utility/fixed_decimal.h
      bc/utility/inplace_string.h
      bc/utility/integer.h
      bc/utility/padded_string.h
)
target_compile_features(bcutility
  INTERFACE
    cxx_std_23
)
