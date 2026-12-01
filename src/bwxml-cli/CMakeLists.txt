include_directories(${Boost_INCLUDE_DIRS} ${args_SOURCE_DIR})

add_executable(bwxml args.cpp
                     main.cpp)

set_target_properties(bwxml PROPERTIES CXX_STANDARD 20
                                       RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
target_include_directories(bwxml PRIVATE ../bwxml-lib)
target_link_libraries(bwxml ${Boost_LIBRARIES} libbwxml)

install(TARGETS bwxml RUNTIME DESTINATION bin)