add_executable(test_arena arena.c)
target_link_libraries(test_arena 
    PRIVATE 
        karkac::util_arena 
        Check::check
)
add_test(NAME ArenaTest COMMAND test_arena)
