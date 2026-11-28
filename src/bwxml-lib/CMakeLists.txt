add_library(libbwxml Base64.cpp
                     BWCommon.cpp
                     BWReader.cpp
                     BWWriter.cpp
                     DataStream.cpp)

set_target_properties(libbwxml PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON
                                          LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
                                          ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
target_include_directories(libbwxml PRIVATE "${tlbase64_SOURCE_DIR}/include")
target_link_libraries(libbwxml pugixml::pugixml)

install(TARGETS libbwxml ARCHIVE DESTINATION lib)