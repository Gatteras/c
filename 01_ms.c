#include "stdio.h"
#include "stdlib.h"


void print_converted(unsigned long long n, unsigned long long base) {
/*
Печать десятичного числа в другой системе счисления (основание от 2 до 10)
*/
    if (n >= base) print_converted(n / base, base);
    printf("%lld", n % base);
}

unsigned fact(unsigned n) {

    unsigned f = 1;

    if (n == 0) return 1;
    if (n == 1) return 1;

    while (n > 1) f *= n--;

    return f;
}

void print_fs(unsigned n) {
/*
Печать натурального числа в факториальной системе счисления.
*/
    unsigned basef, maxf;
    unsigned *af, *mf, f, i, np;
 
    // Определям количество цифр в факториальном представлении числа.
    // Для этого последовательно вычисляем факториалы и сравниваем с n
    i = 1; f = fact(i);
    while (f <= n) f = fact(++i);
    maxf = i - 1;
    
    // Выделяем память для записи факториалов и цифр
    af = calloc(maxf, sizeof(unsigned int));

    // Начинаем заполнять массив со старших разрядов
    i = 0; basef = maxf; np = n;
    while (i < maxf) {
        f = fact(basef--);
        af[i++] = np / f;
        np %= f;
    }

    // Печатаем цифры
    printf("(%u)10 = (", n);
    i = 0;
    while (i < maxf) {
        printf("%u.", af[i++]);
    }
    printf(")!\n");

    // Освобождаем память
    free(af);
   
}

unsigned ms(unsigned n, unsigned k, unsigned m) {
/*
Крестьянское умножение по модулю: (n * k) mod m
*/
    unsigned prod = 0;
    unsigned mult = n % m;

    while (k > 0) {
        if (k % 2 == 1) {
            prod =((prod % m) + (mult % m)) % m;
            k -= 1;
        }
        mult = ((mult % m) + (mult % m)) % m;
        k /= 2;
    }
    return prod;
}

unsigned ps(unsigned n, unsigned k, unsigned m) {
/*
Возведение в степень по модулю: (n**k) mod m
если m == 0, простое возведение в степень
*/
    unsigned prod = 1;
    unsigned mult = n % m;

    while (k > 0) {
        if (k % 2 == 1) {
            prod = ((prod % m) * (mult % m)) % m;
            //prod = ms(prod, mult, m);
            k -= 1;
        }
        mult = ((mult % m) * (mult % m)) % m;
        //mult = ms(mult, mult, m);
        k /= 2;
    }
    return prod;
}

unsigned rps(unsigned n, unsigned k, unsigned m) {
/*
Возведение в сверхстепень по модулю: (n !! k) mod m
(n !! 0 == 1, n !! 1 == n, n !! 2 == n**n и т.д.)
*/
    if (k == 0) return 1;
    if (k == 1) return n % m;

    unsigned prod = ps(n, n, m);

    while (k > 2) {
        prod = ps(n, prod, m);
        k -= 1;
    }
    return prod;
}

int test_print_converted() {
    unsigned long long n, base;

    printf("Converted NUBER from decimal number system to another\n(with a BASE from 2 to 10).\nInput NUMBER and BASE:\n");
    scanf("%lld %lld", &n, &base);
    if ((n < 1) || (base < 2) || (base > 10)) return 255;

    printf("(%lld)10 = (", n);
    print_converted(n, base);
    printf(")%lld\n", base);
}

void test_ms() {
    unsigned n, k, m;

    printf("Input n, k, mod:\n");
    scanf("%u %u %u", &n, &k, &m);
    printf("(%u * %u) mod %u = %u\n", n, k, m, ms(n, k, m));
}

void test_ps() {
    unsigned n, k, m;

    printf("Input n, k, mod:\n");
    scanf("%u %u %u", &n, &k, &m);
    printf("(%u ** %u) mod %u = %u\n", n, k, m, ps(n, k, m));
}

void test_rps() {
    unsigned n, k, m;

    printf("Input n, k, mod:\n");
    scanf("%u %u %u", &n, &k, &m);
    printf("(%u !! %u) mod %u = %u\n", n, k, m, rps(n, k, m));
}

void test_print_fs() {
    unsigned n;

    printf("Input natural NUMBER:\n");
    scanf("%u", &n);
    print_fs(n);
}

int main() {

    test_print_converted();
    //test_ms();
    //test_ps();
    //test_rps();
    test_print_fs();
 
    return 0;
}