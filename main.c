#include <stdio.h>
#include "cos_taylor.h"

int main(void) {
    printf("Программа для вычисления косинуса с помощью ряда Тейлора\n");
    printf("=======================================================\n\n");

    int test_result = test_my_cos();

    printf("\n");
    printf("Результат тестирования: %s\n",
        test_result == 0 ? "ВСЕ ТЕСТЫ ПРОЙДЕНЫ" : "ЕСТЬ НЕПРОЙДЕННЫЕ ТЕСТЫ");
    printf("Код возврата: %d\n", test_result);

    return test_result;
}
