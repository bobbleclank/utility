add_library(bcutility INTERFACE)
target_sources(bcutility
  INTERFACE
    FILE_SET HEADERS
    FILES
      bc/utility/integer.h
)
target_compile_features(bcutility
  INTERFACE
    cxx_std_23
)
