target_sources(kac 
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/parser.c
)
target_include_directories(kac 
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
