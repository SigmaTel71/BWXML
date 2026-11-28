add_library(bwxml-pyd SHARED pythonModule.cpp)

set_target_properties(bwxml-pyd PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
                                           ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
target_include_directories(bwxml-pyd PRIVATE ../bwxml-lib)
target_link_libraries(bwxml-pyd PRIVATE libbwxml Python::Module)

set_target_properties(bwxml-pyd PROPERTIES OUTPUT_NAME "bwxml" SUFFIX ".pyd")