cmake_minimum_required(VERSION 3.18)
project(karkac)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(KARKAC_INCLUDE_DIR
    ${CMAKE_SOURCE_DIR}/include CACHE INTERNAL ""
)
macro(add_karkac_library name)
    cmake_parse_arguments(ARG "STATIC;SHARED" "" "LINK_LIBS;PUBLIC_INCLUDES;PRIVATE_INCLUDES" ${ARGN})
    if(ARG_SHARED)
        set(LIB_TYPE SHARED)
    elseif(ARG_STATIC)
        set(LIB_TYPE STATIC)
    else()
        set(LIB_TYPE STATIC) 
    endif()
    add_library(${name} ${LIB_TYPE} ${ARG_UNPARSED_ARGUMENTS})
    target_include_directories(${name} 
        PUBLIC 
            ${KARKAC_INCLUDE_DIR} 
            ${ARG_PUBLIC_INCLUDES} 
        PRIVATE 
            ${CMAKE_CURRENT_SOURCE_DIR} 
            ${ARG_PRIVATE_INCLUDES}
    )
    if(ARG_LINK_LIBS)
        target_link_libraries(${name} PRIVATE ${ARG_LINK_LIBS})
    endif()
    add_library(karkac::${name} ALIAS ${name})
endmacro()
add_subdirectory(lib/utils/common)
add_subdirectory(lib/utils/arena)
add_subdirectory(lib/lex)
add_subdirectory(lib/parse)
add_subdirectory(tools/kac)

option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(unittests)
endif()
