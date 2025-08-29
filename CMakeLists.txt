cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

project(cross-http LANGUAGES C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB C_FILES 
                "main.c"
                "src/*.c")

if(WIN32)
    link_libraries(ws2_32)
endif()

add_executable(${PROJECT_NAME} ${C_FILES})
target_include_directories(${PROJECT_NAME} PRIVATE "include")
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}
)

