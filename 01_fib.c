#include "stdio.h"
#include "stdlib.h"
#include "assert.h"
#include "math.h"
#include "time.h"
#include <assert.h>

unsigned long long ms(unsigned long long n, unsigned long long k, unsigned long long m) {
/*
Крестьянское умножение по модулю: (n * k) mod m
*/
    unsigned long long prod = 0;
    unsigned long long mult = n % m;

    while (k > 0ull) {
        if (k % 2ull == 1ull) {
            prod =((prod % m) + (mult % m)) % m;
            k -= 1;
        }
        mult = ((mult % m) + (mult % m)) % m;
        k /= 2ull;
    }
    return prod;
}


unsigned long long fib_mod_matrix(unsigned long long n, unsigned long long m) {
/*
Вычисление n-го числа Фибоначчи через возведение
матрицы 2x2 в степень по модулю m
*/
    assert(m > 0 && "Error! Modul incorrect!");

    if (n == 0ull) return 0ull;
    if ((n == 1ull) || (n == 2)) return 1ull;
    if (m == 1ull) return 0ull;

    unsigned long long a0, a1, a2;
    
#if 0
    unsigned k = n - 2;
    unsigned long long res[2][2] = {{1ull, 1ull}, {1ull, 0ull}};
    unsigned long long prod[2][2] = {{1ull, 1ull}, {1ull, 0ull}};
    while (k > 0) {
        a2 = res[1][0];
        a1 = res[0][0];
        a0 = (ms(res[0][0], prod[0][0], m) + ms(res[0][1], prod[1][0], m)) % m;
        res[0][0] = a0;
        res[0][1] = a1;
        res[1][0] = a1;
        res[1][1] = a2;
        k -= 1;
    }
#endif
#if 1
    unsigned long long k = n - 1ull;
    unsigned long long res[2][2] = {{1ull, 0ull}, {0ull, 1ull}};
    unsigned long long prod[2][2] = {{1ull, 1ull}, {1ull, 0ull}};
    while (k > 0ull) {
        if (k % 2 == 1ull) {
            a2 = (ms(res[1][0], prod[0][1], m) + ms(res[1][1], prod[1][1], m)) % m;
            a1 = (ms(res[0][0], prod[0][1], m) + ms(res[0][1], prod[1][1], m)) % m;
            a0 = (ms(res[0][0], prod[0][0], m) + ms(res[0][1], prod[1][0], m)) % m;
            res[0][0] = a0;
            res[0][1] = a1;
            res[1][0] = a1;
            res[1][1] = a2;
            k -= 1ull;
        }
        a2 = (ms(prod[1][0], prod[0][1], m) + ms(prod[1][1], prod[1][1], m)) % m;
        a1 = (ms(prod[0][0], prod[0][1], m) + ms(prod[0][1], prod[1][1], m)) % m;
        a0 = (ms(prod[0][0], prod[0][0], m) + ms(prod[0][1], prod[1][0], m)) % m;
        prod[0][0] = a0;
        prod[0][1] = a1;
        prod[1][0] = a1;
        prod[1][1] = a2;
        k /= 2ull;
    }
#endif
    printf("|%llu %llu|\n|%llu %llu|\n\n", res[0][0], res[0][1], res[1][0], res[1][1]);
    return res[0][0];
}


unsigned long long fact(unsigned n) {
/*
Вычисляет факториал от n
*/

    unsigned f = 1;

    if (n == 0) return 1;
    if (n == 1) return 1;

    while (n > 1) f *= n--;

    return f;
}

unsigned long long fib(unsigned n) {
/*
Вычисляет n-ое число Фибоначчи
*/
    unsigned long long first = 0ull, second = 1ull, i, tmp;
    
    if (n == 0) return 0ull;
    if (n == 1) return 1ull;

    for (i = 2; i <= n; i++) {
        tmp = second;
        second = second + first;
        first = tmp; 
    }
    return second;
}

unsigned long long fib_mod(unsigned long long n, unsigned long long m) {
/*
Вычисляет n-ое число Фибоначчи по модулю m
*/
    assert(m > 0);
    unsigned long long first = 0ull, second = 1ull, tmp;
    unsigned long long i;

    if (n == 0) return 0ull;
    if (n == 1) return 1ull % m;

    for (i = 2ull; i <= n; ++i) {
        tmp = second;
        second = ((second % m) + (first % m)) % m;
        first = tmp;
    }
    return second;
}

unsigned long long get_pp(unsigned long long m) {
/*
Вычисляет период Пизано в последовательности чисел Фибоначчи
по модулю m > 1
*/
    assert(m > 0 && "Incorrect modul m");
    if (m == 1ull) return 1ull;

    unsigned long long pp = 0ull;
    unsigned long long first = 0ull, second = 1ull, tmp;

    for (;;) {
        tmp = second;
        second = (second + first) % m;
        first = tmp;
        pp += 1ull;
        // Ищем начало повторяющейся последовательности (0, 1) 
        if ((first == 0ull) && (second == 1ull)) {
            return pp;
        }
    }
}

unsigned long long fib_mod_pp(unsigned long long n, unsigned long long m) {
/*
Вычисляет n-ое число Фибоначчи по модулю m с использованием периода Пизано
*/
    assert(m > 1);
    unsigned long long first = 0ull, second = 1ull, pp, tmp;
    unsigned long long i;
// Вычисляем период Пизано и уменьшаем n
    pp = get_pp(m);
    n = n % pp;
// Вычисляем n-ое число Фибоначчи
    if (n == 0ull) return 0ull;
    if (n == 1ull) return 1ull % m;

    for (i = 2ull; i <= n; i++) {
        tmp = second;
        second = ((second % m) + (first % m)) % m;
        first = tmp; 
    }
    return second;
}

void print_sf(unsigned n) {
/*
Печать натурального числа в системе счисления чисел Фибоначчи.
Коэффициенты - 0, 1; {11}f == {100} - две 1 не могут быть рядом.
*/
    unsigned long long f;
    unsigned basef, maxf, i, np,  *af, *mf;
 
    // Определям количество цифр в представлении числа.
    // Для этого последовательно вычисляем fib() и сравниваем с n
    assert(n > 0);
    i = 1; f = fib(i);
    while (f <= n) f = fib(++i);
    maxf = i - 1;
    
    // Выделяем память для записи цифр числа
    af = calloc(maxf, sizeof(unsigned int));

    // Начинаем заполнять массив со старших разрядов
    i = 0; basef = maxf; np = n;
    while (i < maxf) {
        f = fib(basef);
        if (f <= np) {
            af[i++] = 1;
            np -= f;
            basef -= 1;
        }
        af[i++] = 0;
        basef -= 1;
    }

    // Печатаем цифры
    printf("maxf = %u, ", maxf);
    printf("(%u)10 = {", n);
    i = 0;
    while (i < (maxf-1)) {
        printf("%u", af[i++]);
    }
    printf("}f\n");

    // Освобождаем память
    free(af);
}

void test_print_sf(void) {
    unsigned n, err;

    for (n = 1; n < 30; n++) {
        print_sf(n);
    }
    printf("Input number: \n");
    err = scanf("%u", &n);
    assert(err == 1);
    printf("\n");
    print_sf(n);
}

void test_fib_mod(void) {
    unsigned m, n, pp;
    for (m = 1; m <= 13; m++) {
        //pp = get_pp(m);
        printf("m = %u; pp = \n", m);
        for (n = 0; n <= 35; n++) {
            printf("%llu ", fib_mod(n, m));
        }
        printf("\n");
    }
    printf("(fib(200)) mod 100 = %llu\n", fib_mod(200, 100));
    printf("fib(2816213588) mod 30524 = %llu\n", fib_mod_pp(2816213588, 30524));
    printf("fib(28162135889) mod 3052471 = %llu, pp = %llu\n", fib_mod_pp(8162135889, 3052471), get_pp(3052471));
}

void test_fib_mod_matrix() {
#if 0
    while (m < 10) {
        n = 3;
        while (n < 12) {
            printf("n = %llu, %llu, m = %u, %u\n", n, fib(n), m, fib_mod(n, m));
            fib_mod_matrix(n++, m);
        }
        m += 1;
    }
#endif
    clock_t start, finish;
    unsigned long long n, m, fp = 1ull, fm = 1ull;

#if 0
    n = 0ull; m = 0ull;
    while (fp == fm) {
        n += 99999999; m += 100000;

        start = clock();
        fp = fib_mod_pp(n, m);
        finish = clock() - start;    
        printf("Pisano = %llu, n = %llu, m = %llu, time: %lu ms\n", fp, n, m, finish);

        start = clock();
        fm = fib_mod_matrix(n, m);
        finish = clock() - start;    
        printf("Matrix = %llu, n = %llu, m = %llu, time: %lu ms\n", fp, n, m, finish);
    }
    printf("Pisano = %llu, n = %llu, m = %llu\n", fp, n, m);
    printf("Matrix = %llu, n = %llu, m = %llu\n", fp, n, m);
#else
    scanf("%llu %llu", &n, &m);

    start = clock();
    fp = fib_mod(n, m);
    finish = clock() - start;    
    printf("Standart = %llu, n = %llu, m = %llu, time: %lu ms\n", fp, n, m, finish);
    
    start = clock();
    fp = fib_mod_pp(n, m);
    finish = clock() - start;    
    printf("Pisano = %llu, n = %llu, m = %llu, time: %lu ms\n", fp, n, m, finish);

    start = clock();
    fm = fib_mod_matrix(n, m);
    finish = clock() - start;    
    printf("Matrix = %llu, n = %llu, m = %llu, time: %lu ms\n", fp, n, m, finish);
#endif
}
 int main() {
    test_fib_mod_matrix();
 }
