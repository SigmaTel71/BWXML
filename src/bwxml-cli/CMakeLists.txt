include_directories(${args_SOURCE_DIR})

add_executable(bwxml args.cpp
                     main.cpp
                     progress.cpp)

set_target_properties(bwxml PROPERTIES CXX_STANDARD 20
                                       CXX_STANDARD_REQUIRED ON
                                       RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

target_include_directories(bwxml PRIVATE ../bwxml-lib)
target_link_libraries(bwxml libbwxml)

if(CMAKE_SYSTEM_NAME MATCHES "Windows")
    target_compile_definitions(bwxml PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(bwxml Threads::Threads)
endif()

install(TARGETS bwxml RUNTIME DESTINATION bin)