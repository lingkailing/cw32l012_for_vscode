cmake_minimum_required(VERSION 3.20)

aux_source_directory(src Libraries_dir)


add_library(Libraries OBJECT
    ${Libraries_dir}
)
target_include_directories( Libraries PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/inc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../CMSIS/Include"
)

set_target_properties(${PROJECT_NAME} PROPERTIES ADDITIONAL_CLEAN_FILES ${PROJECT_NAME}.map)


if((CMAKE_C_STANDARD EQUAL 90) OR (CMAKE_C_STANDARD EQUAL 99))
    message(ERROR "Generated code requires C11 or higher")
endif()
