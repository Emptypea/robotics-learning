#include <stdio.h>

size_t longest_consecutive_ones(const int *arr, size_t n){
    size_t counter = 0, max_count = 0;
    for(size_t i = 0; i < n; i++){
        if(arr[i] != 1){
            counter = 0;
            continue;
        }
        counter++;
        max_count = max_count > counter ? max_count : counter;
    }

    return max_count;
}

int check(const char* label, size_t got, size_t expected){
    if(got != expected){
        printf("FAIL %s: got %zu expected %zu\n", label, got, expected);
        return 1;
    }
    printf("ok %s\n", label);
    return 0;
}

int main(void){
    typedef struct test_case{
        const char* label;
        const int* arr;
        size_t n;
        size_t expected;
    }Test_Case;

    const Test_Case tests[] = {
        {"empty",           (const int[]){0},           0, 0},
        {"single_zero",     (const int[]){0},           1, 0},
        {"single_one",      (const int[]){1},           1, 1},
        {"all_zeros",       (const int[]){0,0,0,0},     4, 0},
        {"all_ones",        (const int[]){1,1,1,1},     4, 4},
        {"longest_last",    (const int[]){1,1,0,1,1,1}, 6, 3},
        {"longest_first",   (const int[]){1,1,1,0,1},   5, 3},
        {"one_at_end",      (const int[]){0,0,0,1},     4, 1}
    };

    int total = (int)(sizeof(tests)/sizeof(tests[0]));
    int fails = 0;

    for(size_t i = 0; i < (size_t)total; i++){
        size_t len_ones = longest_consecutive_ones(tests[i].arr, tests[i].n);
        fails += check(tests[i].label, len_ones, tests[i].expected);
    }

    printf("%d/%d passed\n", total - fails, total);
    return fails != 0;
}
