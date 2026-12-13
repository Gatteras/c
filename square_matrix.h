#ifndef SQUARE_MATRIX_H
#define SQUARE_MATRIX_H

struct square_matrix_t;

unsigned long long ms(unsigned long long n, unsigned long long k, unsigned long long m);
int print_square_matrix(struct square_matrix_t * matrix);
int set_rand_square_matrix(struct square_matrix_t * matrix, const unsigned long long m);
int set_triangle_square_matrix(struct square_matrix_t * matrix, const unsigned long long value);
int set_sym_square_matrix(struct square_matrix_t *matrix, const unsigned long long value);
int transpose_square_matrix(struct square_matrix_t *matrix);
struct square_matrix_t * new_square_matrix(unsigned n);
struct square_matrix_t * new_unit_square_matrix(const unsigned n);
int copy_square_matrix(struct square_matrix_t * dst, struct square_matrix_t * src);
struct square_matrix_t * clone_square_matrix(struct square_matrix_t * matrix);
int free_square_matrix(struct square_matrix_t * matrix);
int mult_ms_square_matrix(struct square_matrix_t * m1, struct square_matrix_t * m2, const unsigned long long m);
int pow_ms_square_matrix(struct square_matrix_t * matrix, unsigned long long k, unsigned long long m);

#endif