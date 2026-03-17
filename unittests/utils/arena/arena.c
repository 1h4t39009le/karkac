#include <check.h>
#include <karkac/utils/arena.h>
#include <stdint.h>

// Тест инициализации арены
START_TEST(test_arena_init) {
    kac_Arena arena;
    int result = kac_InitArena(&arena, 1024);
    
    ck_assert_int_eq(result, 1);  // true в C обычно 1
    ck_assert_ptr_nonnull(arena.region);
    ck_assert_uint_eq(arena.regsize, 1024);
}
END_TEST

// Тест выделения одного элемента
START_TEST(test_arena_alloc_single) {
    kac_Arena arena;
    kac_InitArena(&arena, 1024);
    
    int *p = kac_ArenaAlloc(&arena, sizeof(int));
    ck_assert_ptr_nonnull(p);
    
    *p = 42;
    ck_assert_int_eq(*p, 42);
}
END_TEST

// Тест выделения нескольких элементов в одной области
START_TEST(test_arena_alloc_multiple_same_region) {
    kac_Arena arena;
    kac_InitArena(&arena, 64);  // Достаточно большая арена
    
    void *p1 = kac_ArenaAlloc(&arena, 16);
    void *p2 = kac_ArenaAlloc(&arena, 16);
    void *p3 = kac_ArenaAlloc(&arena, 16);
    
    ck_assert_ptr_nonnull(p1);
    ck_assert_ptr_nonnull(p2);
    ck_assert_ptr_nonnull(p3);
    
    // Проверяем, что все указатели в одной области (примерно)
    ck_assert((char*)p2 - (char*)p1 >= 16);
    ck_assert((char*)p3 - (char*)p2 >= 16);
}
END_TEST

// Тест создания новой области при нехватке места
START_TEST(test_arena_alloc_new_region) {
    kac_Arena arena;
    kac_InitArena(&arena, 16);  // Маленькая арена
    
    void *p1 = kac_ArenaAlloc(&arena, 8);
    ck_assert_ptr_nonnull(p1);
    
    // Сохраняем указатель на первую область
    kac_ArenaRegion *first_region = arena.region;
    
    // Заполняем первую область
    kac_ArenaAlloc(&arena, 8);  // второе выделение
    
    // Третье выделение должно создать новую область
    void *p3 = kac_ArenaAlloc(&arena, 8);
    ck_assert_ptr_nonnull(p3);
    
    // Проверяем, что указатель из новой области не перекрывается с первой
    ck_assert_ptr_ne(arena.region, first_region);
}
END_TEST

// Тест выделения слишком большого блока
START_TEST(test_arena_alloc_too_big) {
    kac_Arena arena;
    kac_InitArena(&arena, 16);
    
    void *p = kac_ArenaAlloc(&arena, 32);  // больше размера области
    ck_assert_ptr_null(p);
}
END_TEST

// Тест выравнивания памяти
START_TEST(test_arena_alignment) {
    kac_Arena arena;
    kac_InitArena(&arena, 1024);
    
    char *p1 = kac_ArenaAlloc(&arena, 3);  // невыровненный размер
    int *p2 = kac_ArenaAlloc(&arena, sizeof(int));
    double *p3 = kac_ArenaAlloc(&arena, sizeof(double));
    
    ck_assert_ptr_nonnull(p1);
    ck_assert_ptr_nonnull(p2);
    ck_assert_ptr_nonnull(p3);
    
    // Проверяем выравнивание для int (обычно 4 байта)
    ck_assert_uint_eq((uintptr_t)p2 % sizeof(int), 0);
    
    // Проверяем выравнивание для double (обычно 8 байт)
    ck_assert_uint_eq((uintptr_t)p3 % sizeof(double), 0);
}
END_TEST

// Тест последовательного выделения и проверка paddding
START_TEST(test_arena_padding) {
    kac_Arena arena;
    kac_InitArena(&arena, 1024);
    
    // Выделяем блоки разного размера
    char *p1 = kac_ArenaAlloc(&arena, 1);
    char *p2 = kac_ArenaAlloc(&arena, 1);
    char *p3 = kac_ArenaAlloc(&arena, 1);
    
    ck_assert_ptr_nonnull(p1);
    ck_assert_ptr_nonnull(p2);
    ck_assert_ptr_nonnull(p3);
    
    // Из-за padding между блоками может быть расстояние
    ptrdiff_t diff1 = p2 - p1;
    ptrdiff_t diff2 = p3 - p2;
    
    // Проверяем, что расстояние не меньше размера блока
    ck_assert(diff1 >= 1);
    ck_assert(diff2 >= 1);
}
END_TEST

// Тест освобождения арены
START_TEST(test_arena_free) {
    kac_Arena arena;
    kac_InitArena(&arena, 64);
    
    // Создаем несколько областей
    kac_ArenaAlloc(&arena, 32);
    kac_ArenaAlloc(&arena, 32);
    kac_ArenaAlloc(&arena, 32);  // создаст новую область
    
    // Освобождаем арену (просто проверяем что не падает)
    kac_ArenaFree(&arena);
    
    // После free арена должна быть в валидном состоянии для повторной инициализации
    int result = kac_InitArena(&arena, 128);
    ck_assert_int_eq(result, 1);
    ck_assert_ptr_nonnull(arena.region);
    ck_assert_uint_eq(arena.regsize, 128);
}
END_TEST

// Тест на граничные условия (выделение ровно под размер)
START_TEST(test_arena_boundary) {
    kac_Arena arena;
    kac_InitArena(&arena, 16);
    
    // Заполняем область полностью
    void *p1 = kac_ArenaAlloc(&arena, 16);
    ck_assert_ptr_nonnull(p1);
    
    // Следующее выделение должно создать новую область
    void *p2 = kac_ArenaAlloc(&arena, 1);
    ck_assert_ptr_nonnull(p2);
    
    // Проверяем, что указатели из разных областей
    kac_ArenaRegion *region = arena.region;
    ck_assert(region->prev != NULL);  // есть предыдущая область
}
END_TEST

// Создание suite
Suite* arena_suite(void) {
    Suite *s = suite_create("Arena");
    
    // Core test case
    TCase *tc_core = tcase_create("Core");
    tcase_add_test(tc_core, test_arena_init);
    tcase_add_test(tc_core, test_arena_alloc_single);
    tcase_add_test(tc_core, test_arena_alloc_multiple_same_region);
    tcase_add_test(tc_core, test_arena_alloc_new_region);
    tcase_add_test(tc_core, test_arena_alloc_too_big);
    suite_add_tcase(s, tc_core);
    
    // Alignment test case
    TCase *tc_align = tcase_create("Alignment");
    tcase_add_test(tc_align, test_arena_alignment);
    tcase_add_test(tc_align, test_arena_padding);
    tcase_add_test(tc_align, test_arena_boundary);
    suite_add_tcase(s, tc_align);
    
    // Free test case
    TCase *tc_free = tcase_create("Free");
    tcase_add_test(tc_free, test_arena_free);
    suite_add_tcase(s, tc_free);
    
    return s;
}

// Запуск тестов
int main(void) {
    int number_failed;
    Suite *s = arena_suite();
    SRunner *sr = srunner_create(s);
    
    // Запуск всех тестов
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return (number_failed == 0) ? 0 : 1;
}
