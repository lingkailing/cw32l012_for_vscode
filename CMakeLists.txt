cmake_minimum_required(VERSION 3.20)

project(bldc_motor LANGUAGES C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE "Debug")
endif()

message(STATUS "Build Type is ${CMAKE_BUILD_TYPE}")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${PROJECT_NAME})

add_subdirectory(Libraries)

target_sources(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/startup/startup_cw32l012.s"
    "${CMAKE_SOURCE_DIR}/user/src/main.c"
    "${CMAKE_SOURCE_DIR}/user/src/syscalls.c"
    "${CMAKE_SOURCE_DIR}/user/src/list.c"
    "${CMAKE_SOURCE_DIR}/RTT/SEGGER_RTT.c"
    "${CMAKE_SOURCE_DIR}/RTT/SEGGER_RTT_printf.c"
    

)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/user/inc/"
    "${CMAKE_SOURCE_DIR}/RTT/"
)

target_link_libraries(${PROJECT_NAME}
    Libraries
)

# ------------------------------------------------------------
# probe-rs
# ------------------------------------------------------------

include(cmake/probe-rs.cmake)

add_probe_rs_targets(
    TARGET ${PROJECT_NAME}
)