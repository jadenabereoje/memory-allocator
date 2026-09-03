#include <stdio.h>
#include <string.h>
#include "mymalloc.h"

static int tests_run = 0;
static int tests_passed = 0;

void report_test(const char *name, int passed) {
    tests_run++;
    if (passed) {
        tests_passed++;
        printf("[PASS] %s\n", name);
    } else {
        printf("[FAIL] %s\n", name);
    }
}

void test_malloc_zero() {
    void *ptr = my_malloc(0);
    report_test("my_malloc(0) returns NULL", ptr == NULL);
}

void test_basic_malloc() {
    int *arr = (int *) my_malloc(5 * sizeof(int));
    int passed = 1;

    if (arr == NULL) {
        passed = 0;
    } else {
        for (int i = 0; i < 5; i++) {
            arr[i] = i * 10;
        }

        for (int i = 0; i < 5; i++) {
            if (arr[i] != i * 10) {
                passed = 0;
                break;
            }
        }
    }

    report_test("basic my_malloc allocation and write", passed);
}

void test_multiple_allocations() {
    int *a = (int *) my_malloc(sizeof(int));
    int *b = (int *) my_malloc(sizeof(int));

    int passed = (a != NULL && b != NULL && a != b);

    if (a) *a = 111;
    if (b) *b = 222;

    if (a && b) {
        if (*a != 111 || *b != 222) {
            passed = 0;
        }
    }

    report_test("multiple allocations return different blocks", passed);
}

void test_free_null() {
    my_free(NULL);
    report_test("my_free(NULL) does nothing", 1);
}

void test_free_basic() {
    int *ptr = (int *) my_malloc(sizeof(int) * 3);
    int passed = (ptr != NULL);

    if (ptr != NULL) {
        ptr[0] = 7;
        ptr[1] = 8;
        ptr[2] = 9;
        my_free(ptr);
    }

    report_test("basic my_free does not crash", passed);
}

void test_reuse_after_free() {
    void *a = my_malloc(32);
    void *b = NULL;
    int passed = 0;

    if (a != NULL) {
        my_free(a);
        b = my_malloc(32);

        if (b == a) {
            passed = 1;
        }
    }

    report_test("freed block gets reused", passed);
}

void test_calloc_basic() {
    int *arr = (int *) my_calloc(5, sizeof(int));
    int passed = 1;

    if (arr == NULL) {
        passed = 0;
    } else {
        for (int i = 0; i < 5; i++) {
            if (arr[i] != 0) {
                passed = 0;
                break;
            }
        }
    }

    report_test("my_calloc initializes memory to zero", passed);
}

void test_realloc_grow() {
    int *arr = (int *) my_malloc(3 * sizeof(int));
    int passed = 1;

    if (arr == NULL) {
        passed = 0;
    } else {
        arr[0] = 1;
        arr[1] = 2;
        arr[2] = 3;

        int *new_arr = (int *) my_realloc(arr, 6 * sizeof(int));

        if (new_arr == NULL) {
            passed = 0;
        } else {
            if (new_arr[0] != 1 || new_arr[1] != 2 || new_arr[2] != 3) {
                passed = 0;
            }
        }
    }

    report_test("my_realloc preserves old data when growing", passed);
}

void test_realloc_null() {
    int *arr = (int *) my_realloc(NULL, 4 * sizeof(int));
    int passed = (arr != NULL);

    if (arr != NULL) {
        arr[0] = 42;
        if (arr[0] != 42) {
            passed = 0;
        }
    }

    report_test("my_realloc(NULL, size) behaves like malloc", passed);
}

void test_realloc_zero() {
    int *arr = (int *) my_malloc(sizeof(int) * 2);
    int passed = (arr != NULL);

    if (arr != NULL) {
        void *result = my_realloc(arr, 0);
        if (result != NULL) {
            passed = 0;
        }
    }

    report_test("my_realloc(ptr, 0) returns NULL", passed);
}

int main() {
    printf("Running mymalloc tests...\n\n");

    test_malloc_zero();
    test_basic_malloc();
    test_multiple_allocations();

    test_free_null();
    test_free_basic();
    test_reuse_after_free();

    test_calloc_basic();

    test_realloc_grow();
    test_realloc_null();
    test_realloc_zero();

    printf("\nTests passed: %d / %d\n", tests_passed, tests_run);

    return 0;
}