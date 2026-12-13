#include "stdio.h"
#include "stdlib.h"
#include "assert.h"

/*
Генераторы простых чисел. Решето Эратосфена.
*/
struct sieve_t {
    unsigned size;
    unsigned char *sieve;
};

struct sieve_t init_sieve(unsigned n) {

    unsigned start, base, i;

    struct sieve_t s = {s.size = 0, s.sieve = 0};
    if (n < 2) return s;
    s.sieve = calloc(n, sizeof(char));
    assert(s.sieve > 0 && "Not enough memory! Too large number!");
    s.size = n;
    s.sieve[0] = 1; s.sieve[1] = 1;

    base = 2;//текущее простое число
    start = 4;//индекс, с которого проставляем 1

    while (start < n) {
        //Помечаем все числа, кратные текущему простому
        for (i = start; i < n; i += base) {
            s.sieve[i] = 1;
        }
        //Ищем ближайшее простое (не помеченное) число после текущего простого
        while (s.sieve[++base] == 1);
        start = base * base;
    }
    return s;
}

void free_sieve(struct sieve_t *s) {
    free((*s).sieve);
    (*s).size = 0;
    (*s).sieve = 0;
}

int is_prime(struct sieve_t s, unsigned n) {
    if (n < 2) return 1;
    if (n >= s.size) return -1;
    return (s.sieve[n] == 0) ? 1 : 0;
}

int is_prime_p(unsigned n) {
/*
проверка числа на простоту, используем факт, что любое простое = 6k+-1
*/
    if ((n == 2) || (n == 3)) return 1;
    if ((n < 2) || (n % 2 == 0) || (n % 3 == 0)) return 0;

    for (unsigned j = 5; j * j < n; j += 6) {
        if ((n % j == 0) || (n % (j + 2) == 0)) return 0;
    }
    return 1;
}

int test_sieve() {
    int i, j, n;
    struct sieve_t s;
    for (;;) {
        printf("\nInput sieve\'s size: ");
        if (scanf("%d", &n) == 0) return 0;
        s = init_sieve(n);
        for (i = 0; i < s.size; i++) {
            printf("%d", s.sieve[i]);
        }
        printf("\nInput number: ");
        n = 1;
        while (n >= 0) {
            i = scanf("%d", &n);
            if (i == 0) break;
            i = is_prime_p(n);
            if (i == -1) {
                printf("Too large number: %d\nMax number: %u\nInput number: ", n, s.size);
                continue;
            }
            printf("%d - %s\n", n, ((i == 1) ? "is Prime" : "not is Prime"));
        }
        free_sieve(&s);
    }
}
int main() {
    test_sieve();
}