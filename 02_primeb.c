#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Функция для установки бита
void setBit(unsigned char *bitset, int index) {
    bitset[index / 8] |= (1 << (index % 8));
}

// Функция для проверки бита
int checkBit(unsigned char *bitset, int index) {
    return (bitset[index / 8] & (1 << (index % 8))) != 0;
}

// Функция для преобразования числа вида 6k +/- 1 в индекс битового массива
int numberToIndex(int num) {
    if (num % 6 == 1 || num % 6 == 5) {
        if (num % 6 == 5) { // 6k - 1
            return (num - 5) / 6 * 2;
        } else {          // 6k + 1
            return (num - 7) / 6 * 2 + 1;
        }
    }
    return -1; // Числа не вида 6k +/- 1 не индексируются
}

// Функция для преобразования индекса битового массива обратно в число вида 6k +/- 1
int indexToNumber(int index) {
    if (index % 2 == 0) { // Четный индекс -> 6k - 1
        return 6 * (index / 2) + 5;
    } else {             // Нечетный индекс -> 6k + 1
        return 6 * (index / 2) + 7;
    }
}

int main() {
    int n;

    printf("Введите верхнюю границу для поиска простых чисел: ");
    scanf("%d", &n);

    if (n < 2) {
        printf("Простые числа до %d: нет\n", n);
        return 0;
    }

    // Добавляем 2 и 3, так как они не попадают в формулу 6k +/- 1
    printf("Простые числа до %d:\n2 3 ", n);

    // Вычисляем размер битового массива. Учитываем только числа вида 6k +/- 1, начиная с 5 и 7.
    // Приближенная оценка: количество чисел вида 6k +/- 1 до n примерно (n/3).
    // Каждый индекс представляет одно число, поэтому размер в битах ~ n/3. В байтах ~ (n/3) / 8.
    // Оценим точнее: последнее число вида 6k+5 <= n. k <= (n-5)/6.  Для 6k+1 <= n, k <= (n-1)/6.
    // Общее количество k примерно 2 * (n/6) = n/3.  Индекс удваивается для каждого k, так как 2 числа на k.
    int bitsetSizeEstimate = (n / 6) * 2; // Оценка количества индексов
    int size = (bitsetSizeEstimate / 8) + 1;
    unsigned char *bitset = (unsigned char *)malloc(size * sizeof(unsigned char));

    if (bitset == NULL) {
        printf("Error: memory allocation error!\n");
        return 1;
    }

    // Инициализируем битовый массив
    for (int i = 0; i < size; i++) {
        bitset[i] = 0;
    }

    // Решето Эратосфена, начиная с 5
    for (int index_p = 0; ; index_p++) {
        int p = indexToNumber(index_p);
        if (p * p > n) break; // Оптимизация: проверяем до sqrt(n)

        if (!checkBit(bitset, index_p)) { // Если p "простое"
            for (int index_i = 0; ; index_i++) {
                int multiple = p * indexToNumber(index_i);
                if (multiple > n) break;

                if (multiple >= p * p) { // Начинаем помечать с p*p
                    int index_multiple = numberToIndex(multiple);
                    if (index_multiple != -1) { // Убеждаемся, что кратное вида 6k +/- 1
                        setBit(bitset, index_multiple);
                    }
                }
            }
        }
    }

    // Вывод простых чисел из битового массива
    for (int index = 0; ; index++) {
        int num = indexToNumber(index);
        if (num > n) break;

        if (!checkBit(bitset, index)) {
            printf("%d ", num);
        }
    }
    printf("\n");

    free(bitset);
    return 0;
}
