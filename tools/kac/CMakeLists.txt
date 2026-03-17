project(kac)
add_executable(${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${KARKAC_INCLUDE_DIR}
)
target_sources(${PROJECT_NAME}
    PRIVATE 
        kac.c
)
target_link_libraries(${PROJECT_NAME} 
    PRIVATE 
        karkac::util_arena 
        #karkac::parser 
        karkac::lex
)



