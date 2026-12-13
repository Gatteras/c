#include <stdio.h>
#include <stdlib.h>
#include "square_matrix.h"


int main(void) {
    const unsigned n = 2; //Размер квадратной матрицы
    const unsigned long long k = 50; //Показатель степени
    const unsigned long long m = 100000; //Модуль
    const unsigned long long v = 1; //Значение для заполнения треугольной матрицы

    struct square_matrix_t * sm = new_square_matrix(n);
    if (sm == NULL) {
        fprintf(stderr, "New: Not enough memory!\n");
        abort();
    }
#if 1
    set_sym_square_matrix(sm, v);
#else
    set_rand_square_matrix(sm, n, m);
#endif
    print_square_matrix(sm);

    pow_ms_square_matrix(sm, k, m);
    print_square_matrix(sm);

    free_square_matrix(sm);

    return 0;
}