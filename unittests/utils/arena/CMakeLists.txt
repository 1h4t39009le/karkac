add_executable(test_arena arena.c)
target_link_libraries(test_arena 
    PRIVATE 
        karkac::arena 
        Check::check
)
add_test(NAME ArenaTest COMMAND test_arena)
