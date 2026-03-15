project(karkac_arena)
add_library(${PROJECT_NAME} 
    ${CMAKE_CURRENT_SOURCE_DIR}/arena.c
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${KARKAC_INCLUDE_DIR}
)

add_library(karkac::arena ALIAS ${PROJECT_NAME})
