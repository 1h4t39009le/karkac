project(karkac)

set(CMAKE_C_STANDARD 99)
set(CMKAE_C_STANDARD_REQUIRED ON)

set(KARKAC_INCLUDE_DIR
    ${CMAKE_CURRENT_SOURCE_DIR}/include CACHE INTERNAL ""
)
add_subdirectory(lib/arena)
add_subdirectory(tools/kac)
