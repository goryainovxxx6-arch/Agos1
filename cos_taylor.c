#include <stdio.h>
#include <math.h>
#include "cos_taylor.h"
// вычесление косинуса
double my_cos(double x, double epsilon) {
    
    double pi = 3.14159265358979323846;
    x = fmod(x, 2 * pi);

    double term = 1.0;     
    double result = 0.0;   
    int n = 0;             

    // Ряд Тейлора
    while (fabs(term) > epsilon) {
        result += term;
        n++;
       
        term *= (-x * x) / ((2.0 * n - 1.0) * (2.0 * n));
    }

    return result;
}


int test_my_cos(void) {
 // Тестирование
    struct TestCase {
        double x;
        double epsilon;
        double expected;
    };


    struct TestCase tests[] = {
 
        {0.0, 0.000001, 1.0},           
        {3.14159265358979323846, 0.000001, -1.0}, 
        {3.14159265358979323846 / 2, 0.000001, 0.0}, 
        {3.14159265358979323846 / 3, 0.000001, 0.5}, 


        {1.0, 0.1, cos(1.0)},          
        {1.0, 0.000001, cos(1.0)},     
        {1.0, 0.00000001, cos(1.0)},   


        {10.0, 0.000001, cos(10.0)},
        {100.0, 0.000001, cos(100.0)},


        {-1.0, 0.000001, cos(-1.0)},   
        {0.001, 0.000001, cos(0.001)}, 
    };

    int num_tests = sizeof(tests) / sizeof(tests[0]);
    int passed_tests = 0;

    printf("Запуск тестов my_cos()...\n");
    printf("===========================\n");
    // проверка
    for (int i = 0; i < num_tests; i++) {
        double calculated = my_cos(tests[i].x, tests[i].epsilon);
        double error = fabs(calculated - tests[i].expected);
        double tolerance = tests[i].epsilon * 10; 

        printf("Тест %d: cos(%lf) с точностью %lf\n", i + 1, tests[i].x, tests[i].epsilon);
        printf("  Ожидаемый: %.10lf\n", tests[i].expected);
        printf("  Полученный: %.10lf\n", calculated);
        printf("  Погрешность: %.10lf\n", error);
        printf("  Допуск: %.10lf\n", tolerance);

        if (error <= tolerance) {
            printf("  ✓ ПРОЙДЕН\n");
            passed_tests++;
        }
        else {
            printf("  ✗ НЕ ПРОЙДЕН\n");
        }
        printf("\n");
    }

    printf("===========================\n");
    printf("Итог: %d/%d тестов пройдено\n", passed_tests, num_tests);
    printf("===========================\n");
    // неверный тест
    printf("Заведомо неверный тест (должен завершиться ошибкой):\n");
    double wrong_calc = my_cos(0.0, 0.000001);
    if (fabs(wrong_calc - 0.0) < 0.000001) { 
        printf("  ✗ ЭТОТ ТЕСТ ДОЛЖЕН БЫТЬ НЕ ПРОЙДЕН!\n");
        return -1; 
    }

    return (passed_tests == num_tests) ? 0 : -1;
}
