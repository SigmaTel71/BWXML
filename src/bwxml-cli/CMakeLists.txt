include_directories(${args_SOURCE_DIR})

add_executable(bwxml args.cpp
                     main.cpp
                     progress.cpp)

set_target_properties(bwxml PROPERTIES CXX_STANDARD 20
                                       RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CLANG_VERSION_MAJOR VERSION_LESS 20)
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fexperimental-library")
endif()

target_include_directories(bwxml PRIVATE ../bwxml-lib)
target_link_libraries(bwxml libbwxml)

if (CMAKE_SYSTEM_NAME MATCHES "FreeBSD")
	target_link_libraries(bwxml pthread)
elseif(CMAKE_SYSTEM_NAME MATCHES "Windows")
    target_compile_definitions(bwxml PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
endif()

install(TARGETS bwxml RUNTIME DESTINATION bin)