#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>

struct square_matrix_t {
    unsigned long long **data;
    unsigned size;
};

//Крестьянское умножение по модулю: (n * k) mod m
unsigned long long ms(unsigned long long n, unsigned long long k, unsigned long long m) {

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


/* ----
Операции с квадратными матрицами 
---- */

int print_square_matrix(struct square_matrix_t * matrix) {
    assert((matrix->size > 0 && "print_square_matrix: Incorrect parameter!"));
    
    unsigned n = matrix->size;
    unsigned long long ** d = matrix->data;
    for (unsigned i = 0; i < n; i++) {
         for (unsigned j = 0; j < n; j++) {
            printf("%llu ", *(*(d + i) + j));
        }
        printf("\n");
    }
    printf("\n");

    return 0;
}


int set_rand_square_matrix(struct square_matrix_t * matrix, const unsigned long long m) {

    srand(time(NULL));

    unsigned n = matrix->size;
    unsigned long long ** mtx = matrix->data;

    for (unsigned i = 0; i < n; i++) {
        for (unsigned j = 0; j < n; j++) {
            *(*(mtx + i) + j) = rand() % m;
        }
    }
    return 0;
}

int set_triangle_square_matrix(struct square_matrix_t * matrix, const unsigned long long value) {

    unsigned n = matrix->size;
    unsigned long long **mtx = matrix->data;

    for (unsigned i = 0; i < n; i++) {
        for (unsigned j = i; j < n; j++) mtx[i][j] = value; 
    }
    return 0;
}

int set_sym_square_matrix(struct square_matrix_t *matrix, const unsigned long long value) {

    unsigned n = matrix->size;
    unsigned long long **mtx = matrix->data;

    for (unsigned i = 0; i < n; i++) {
        for (unsigned j = 0; j < (n - i); j++) *(*(mtx + i) + j) = value;
    }
    return 0;
}

int transpose_square_matrix(struct square_matrix_t *matrix) {

    unsigned n = matrix->size;
    unsigned long long **mtx = matrix->data;
    
    for (unsigned i = 0; i < n; i++) {
        for (unsigned j = i; j < n; j++) {
            unsigned long long temp = mtx[i][j];
            mtx[i][j] = mtx[j][i];
            mtx[j][i] = temp;
        }
    }
    return 0;
}

struct square_matrix_t * new_square_matrix(unsigned n) {
    if (n == 0) return NULL;

    struct square_matrix_t * res = calloc(1, sizeof(struct square_matrix_t));

    res->size = n;
    res->data = calloc(n, sizeof(unsigned long long));

    if (res->data == 0) return NULL;
    for (unsigned i = 0; i < n; i++) {
        *(res->data + i) = calloc(n, sizeof(unsigned long long));
        if (*((*res).data + i) == 0) return NULL;
    }

    return res;
}
struct square_matrix_t * new_unit_square_matrix(const unsigned n) {
    if (n == 0) return NULL;

    struct square_matrix_t * res = new_square_matrix(n);
    if (res == NULL) return NULL;

    for (unsigned i = 0; i < n; i++) (*res).data[i][i] = 1;
    
    return res;
}


int copy_square_matrix(struct square_matrix_t * dst, struct square_matrix_t * src) {

    if (dst->size != src->size) return 1; //Размер матриц не совпадает.
    unsigned n = dst->size;

    for (unsigned i = 0; i < n; i++) {
        for (unsigned j = 0; j < n; j++) {
            *(*((*dst).data + i) + j) = *(*((*src).data + i) + j);
        }
    }
    return 0;
}

struct square_matrix_t * clone_square_matrix(struct square_matrix_t * matrix) {

    struct square_matrix_t * res = new_square_matrix(matrix->size); 
    if (res == NULL) return NULL;

    copy_square_matrix(res, matrix);

    return res;
}

int free_square_matrix(struct square_matrix_t * matrix) {

    for (unsigned i = 0; i < matrix->size; i++) free(*((*matrix).data + i));
    free((*matrix).data);
    free(matrix);

    return 0;
}

int mult_ms_square_matrix(struct square_matrix_t * m1, struct square_matrix_t * m2, const unsigned long long m) {

    assert((m > 0) && "mult_sm: Invalid parameter!");

    if (m1->size != m2->size) return 1; //Размер матриц не совпадает.
    unsigned n = m1->size;

    struct square_matrix_t * tmp = new_square_matrix(n);
    if (tmp == NULL) return 2; //Недостаточно памяти
 
    for (unsigned i = 0; i < n; i++) {
        for (unsigned j = 0; j < n; j++) {  
            for (unsigned l = 0; l < n; l++) {
                *(*((*tmp).data + i) + j) += ms(*(*((*m1).data + i) + l), *(*((*m2).data + l) + j), m);
                *(*((*tmp).data + i) + j) %= m;
            }
        }
    }
    copy_square_matrix(m1, tmp);
    free_square_matrix(tmp);
    return 0;
}

int pow_ms_square_matrix(struct square_matrix_t * matrix, unsigned long long k, unsigned long long m) {

    assert(((m > 0) && (k > 0)) && "pow_sm: Invalid parameter!");

    unsigned n = matrix->size;
    struct square_matrix_t * tmp = new_unit_square_matrix(n);
    if (tmp == NULL) return 2; //Недостаточно памяти
 
    unsigned long long p = k;
    while (p > 1ull) {
        if (p % 2ull == 1ull) {
            mult_ms_square_matrix(tmp, matrix, m);
            p -= 1ull;
        }
        mult_ms_square_matrix(tmp, tmp, m);
        p /= 2ull;
        
    }
    copy_square_matrix(matrix, tmp);
    free_square_matrix(tmp);
    return 0;
}
