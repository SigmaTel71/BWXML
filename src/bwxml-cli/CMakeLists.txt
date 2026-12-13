include_directories(${args_SOURCE_DIR})

add_executable(bwxml args.cpp
                     main.cpp
                     progress.cpp)

set_target_properties(bwxml PROPERTIES CXX_STANDARD 20
                                       RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

target_include_directories(bwxml PRIVATE ../bwxml-lib)
target_compile_definitions(bwxml PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(bwxml libbwxml)

install(TARGETS bwxml RUNTIME DESTINATION bin)