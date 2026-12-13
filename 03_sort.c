#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

struct Minmax {unsigned min; unsigned max;};

struct Minmax range_mm(const int *arr, unsigned len_arr) { 
    struct Minmax mm;
    mm.min = 0; mm.max = 0;

    for(unsigned i=0; i<len_arr; i++) {
        if (arr[mm.min] > arr[i]) mm.min = i;
        if (arr[mm.max] < arr[i]) mm.max = i;
    }
    return mm;
}

// Поиск элемета в массиве
unsigned linear_search(const int * arr, unsigned len_arr, int elem) {
    for (unsigned i = 0; i < len_arr; i++) {
        if (arr[i] == elem) return i;
    }
    return len_arr;
}

//Поиск элемента в отсортированном массиве
unsigned binary_search(const int * arr, unsigned len_arr, int elem) {
    unsigned l = 0, r = len_arr - 1;
    while (l <= r) {
        unsigned m = l + (r - l) / 2;
        if (arr[m] == elem) return m;
        if (arr[m] < elem ) l = m + 1;
        if (arr[m] > elem) r = m - 1;
    }
    return len_arr;
}

/* Обобщенный бинарный поиск с компаратором для своих типов*/
typedef int (*cmp_t)(const void * lhs, const void * rhs);

int cmp(const void * lhs, const void * rhs) {
    const int *l = lhs, *r = rhs;
    if (*l > *r) return 1;
    if (*l < *r) return -1;
    return 0;
}

void * cb_search(void const *key, void const *arr, unsigned len_arr, size_t size_item, cmp_t cmp) {
    unsigned l = 0, r = len_arr - 1;
    char * ar = arr;
    char * k = key;
    while (l <= r) {
        unsigned m = l + (r - l) / 2;
        if (cmp(ar + m * size_item, key) == 0) return (ar + m * size_item);
        if (cmp(ar + m * size_item, key) == -1) l = m + 1;
        if (cmp(ar + m * size_item, key) == 1) r = m - 1;
    }
    return 0;
}


/* Наведение беспорядка - перемешивание массивов */
/* Алгоритм Фишера-Йетса для пермешивания массива */
void fy_unsort(int *arr, unsigned len_arr) {

    unsigned finish = len_arr;

    srand(time(NULL));
    
    while(finish > 1) {
        unsigned idx = rand() % finish--;
        int temp = arr[finish]; arr[finish] = arr[idx]; arr[idx] = temp;
    }
}

/* Случайные попарные перестановки. Для создания слабо сортированных массивов */
void swap_unsort (int * arr, unsigned len_arr, unsigned num_swap) {

    srand(time(NULL));

    for (unsigned n = 0; n < num_swap; n++) {
        unsigned first = rand() % len_arr;
        unsigned second = len_arr - first - 1;
        int temp = arr[first]; arr[first] = arr[second]; arr[second] = temp;
    }
}

/* Наведение порядка - сортировка массивов */
/* Сортировка вставками */
unsigned moveright(int *arr, int key, unsigned last) {
    unsigned pos = last;
    while (pos > 0) {
        if (key < arr[pos-1]) { arr[pos] = arr[pos - 1]; pos -= 1; }
        else break;
    }
    return pos;
}

void ins_sort(int *arr, unsigned len_arr) {

    if (len_arr < 2) return;

    for(unsigned i=1; i<len_arr; i++) {
        int key = arr[i];
        unsigned pos = moveright(arr, key, i);
        arr[pos] = key;
    }
}

/* Сортировка выбором (минимального лемента) */
void sel_sort(int *arr, unsigned len_arr) {

    if (len_arr < 2) return;

    for(unsigned start = 0; start < len_arr; start++) {
        unsigned pmin = start;
        for(unsigned i = start; i < len_arr; i++) {
            if (arr[pmin] > arr[i]) pmin = i;
        }
        int vtemp = arr[pmin]; arr[pmin] = arr[start]; arr[start] = vtemp;
    }
}


/* Алгоритм быстрой сортировки */
// Деление массива на две части относительно опорного элемента
unsigned partition(int * arr, unsigned l_index, unsigned r_index) {
    unsigned l = l_index + 1, r = r_index, p = l_index;
    int temp;

    while (l <= r) {
        if (arr[p] >= arr[l]) {
            l += 1; continue;
        }
        if (arr[p] <= arr[r])  {
            r -= 1; continue;
        }
        temp = arr[r]; arr[r] = arr[l]; arr[l] = temp;
        r -= 1; l += 1;
    }
    temp = arr[r]; arr[r] = arr[p]; arr[p] = temp;
    return r;
}

// Основная функция быстрой сортировки. Использует (partition) для разбиения массива
void quick_sort_impl(int * arr, unsigned l_index, unsigned r_index) {
    if (l_index >= r_index) return;

    unsigned p_index = partition(arr, l_index, r_index);
    if (p_index > l_index) quick_sort_impl(arr, l_index, p_index - 1);
    quick_sort_impl(arr, p_index + 1, r_index);
}

// Оболочка функции быстрой сортировки
void quick_sort(int * arr, unsigned len_arr) {
    
    if (len_arr < 2) return;
    
    int ord = 0;
    for (unsigned i = 0; i < (len_arr - 1); i++) {
        if (arr[i] > arr[i + 1]) ord += 1;
    }
    if (ord == 0) return;

#if 1
    if (ord * 100 / len_arr < 5) {
        fy_unsort(arr, len_arr);
    }
#endif
    quick_sort_impl(arr, 0u, len_arr - 1);
}

/* Сортировка слиянием без выделения дополнительной памяти (in place) (очень медленно) */
void merge(int * arr, unsigned l, unsigned m, unsigned r) {

    unsigned li = l, ri = m + 1, l_len = m + 1, r_len = r, len = r - l + 1;
    int temp;

    if (len == 2) {
        if (arr[li] > arr[ri]) {
            temp = arr[li]; arr[li] = arr[ri]; arr[ri] = temp;
            return;
        }
    }

    while (li < ri) {
        if (arr[li] <= arr[ri]) {
            li += 1; continue;
        }
        temp = arr[li]; arr[li] = arr[ri]; arr[ri] = temp;
        li += 1;
        for (unsigned i = ri; i < r; i++) {
            if (arr[i] > arr[i + 1]) {
                temp = arr[i]; arr[i] = arr[i + 1]; arr[i + 1] = temp;
            }
        }
    }
}

void merge_sort_impl (int * arr, unsigned l, unsigned r) {
    unsigned len = r - l + 1;
    if (len == 1) return;
    
    unsigned m = (l + r) / 2;

    merge_sort_impl(arr, l, m);
    merge_sort_impl(arr, m + 1, r);
    merge(arr, l, m, r);
}

void merge_sort (int * arr, unsigned len_arr) {
    if (len_arr < 2u) return;
    merge_sort_impl(arr, 0u, len_arr - 1);
}

/* 
Сортировка слиянием стандартная (с выделением дополнительной памяти O(N)).
Этот код сгенерирован Gemini 2.5. 
*/
// --- Функция слияния двух отсортированных подмассивов ---
// Объяснение:
// Эта функция берет два уже отсортированных подмассива:
// 1. arr[low...mid]
// 2. arr[mid+1...high]
// и сливает их в один отсортированный подмассив, сохраняя результат в arr[low...high].
// Для этого используется временный массив.
void merge_gemini(int arr[], unsigned low, unsigned mid, unsigned high) {
    unsigned i, j, k;
    unsigned n1 = mid - low + 1;    // Размер левого подмассива
    unsigned n2 = high - mid;       // Размер правого подмассива

    // Создаем временные массивы (динамически, чтобы избежать переполнения стека для больших данных)
    // Важно: размер temp_arr должен быть high - low + 1, так как он будет содержать все элементы
    // от low до high.
    int *temp_arr = (int *)malloc((high - low + 1) * sizeof(int));
    if (temp_arr == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for temporary array.\n");
        exit(EXIT_FAILURE); // Завершаем программу в случае ошибки
    }

    i = low;   // Начальный индекс левого подмассива
    j = mid + 1; // Начальный индекс правого подмассива
    k = 0;     // Начальный индекс временного массива

    // Сравниваем элементы из обоих подмассивов и копируем меньший во временный массив
    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j]) {
            temp_arr[k++] = arr[i++];
        } else {
            temp_arr[k++] = arr[j++];
        }
    }

    // Копируем оставшиеся элементы левого подмассива, если они есть
    while (i <= mid) {
        temp_arr[k++] = arr[i++];
    }

    // Копируем оставшиеся элементы правого подмассива, если они есть
    while (j <= high) {
        temp_arr[k++] = arr[j++];
    }

    // Копируем отсортированные элементы из временного массива обратно в исходный
    for (i = 0; i < k; i++) {
        arr[low + i] = temp_arr[i];
    }

    // Освобождаем выделенную память
    free(temp_arr);
}

// --- Основная функция сортировки слиянием ---
// Объяснение:
// Это рекурсивная функция. Она делит массив на две половины,
// рекурсивно вызывает себя для каждой половины, а затем сливает их.
void merge_sort_impl_gemini(int arr[], unsigned low, unsigned high) {
    if (low < high) { // Базовый случай: если low >= high, подмассив состоит из 0 или 1 элемента, он уже отсортирован
        unsigned mid = low + (high - low) / 2; // Избегаем переполнения для очень больших low/high

        merge_sort_impl_gemini(arr, low, mid);       // Сортируем левую половину
        merge_sort_impl_gemini(arr, mid + 1, high);  // Сортируем правую половину

        merge_gemini(arr, low, mid, high);      // Сливаем две отсортированные половины
    }
}

void merge_sort_gemini(int *arr, unsigned len_arr) {
    merge_sort_impl_gemini(arr, 0, len_arr - 1);
}

// --- Вспомогательная функция для печати массива ---
void print_array(int arr[], unsigned size) {
    for (unsigned i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}


/* 
Функция-компаратор (пример для int) для использования с функцией быстрой сортировки
из стандартной библиотеки (qsort).
*/
int comparator_int(const void * lhs, const void *rhs) {
    const int *l = lhs, *r = rhs;
    if (*l > *r) return 1;
    if (*l < *r) return -1;
    return 0;
}


/*
Определить есть ли в массиве элемент, который встречается более len/2 раз. 
Найти этот элемент.
*/

int majority_element(const int * arr, unsigned len_arr) {
    if (len_arr < 2) return arr[0];

    char * buf = calloc(len_arr, sizeof(char));
    if (buf == 0) {
        fprintf(stderr, "Error: Failed to allocate memory for temporary array.\n");
        exit(EXIT_FAILURE);
    }

    // Ищем несовпадающие элементы и вычеркиваем парами из массива.
    // Признаки храним во временном массиве
    unsigned i, j, idx;
    int me = INT_MIN;
    for (i = 0; i < len_arr - 1; i++) {
        if (buf[i] == 1) continue; //пара уже найдена
        buf[i] = 2; //признак: ищем несовпадающую пару
        for (j = i + 1; j < len_arr; j++) {
            if (buf[j] == 1) continue;
            if (arr[i] != arr[j]) {
                buf[i] = 1; buf[j] = 1; //нашли пару, вычеркнули
                break;
            }
        }
        // Если пару не нашли, значит все оставшиеся элементы одинаковые
        if (buf[i] == 2) {
            idx = i;
            me = arr[idx];
            break;
        }
    }
    free(buf);

    // Сейчас в buf есть единственный элемент со значением "2", элемент с таким же индексом
    // в массиве arr - кандидат в majority elemetnt (ME). 
    // Подсчитаем количество значений.
    unsigned count = 0;
    if (me == INT_MIN) return INT_MIN;
    for (i = 0; i < len_arr; i++) {
        if (arr[i] == me) count += 1;
    }
    if (count > len_arr / 2) return me; // Сравним с len/2
    return INT_MIN;
}

// Поиск большинства без выделения доп. памяти
int majority_element_q (int * arr, unsigned len_arr) {
    int me = arr[0];
    unsigned cnt = 0;

    if (len_arr < 2) return me;

    for (unsigned i = 1; i < len_arr; i++) {
        if (arr[i] == me) { cnt++; continue;}
        if (cnt == 0) me = arr[i];
        else cnt--;
    }

    // me - кандидат, проверяем...
    unsigned count = 0;
    for (unsigned i = 0; i < len_arr; i++) if (arr[i] == me) count++;
    if (count > len_arr / 2) return me;
    return INT_MIN;
}


/*
Тесты
*/

int main() {
#if 1 //unit tests
    const int len_arr = 10;
    int arr[10] = {2, 2, 2, 12, 2, 1, 12, 2, 1, 2};
    print_array(arr, len_arr);
    
    struct Minmax arr_mm = range_mm(arr, len_arr);
    printf("min: %i\nmax: %i\n", arr[arr_mm.min], arr[arr_mm.max]);
    printf("\n");

    printf("Swap unsort:\n");
    print_array(arr, len_arr);
    swap_unsort(arr, len_arr, 3);
    print_array(arr, len_arr);

#endif
    //time tests

    int *ar;
    unsigned const len_ar = 100000, d = 1000;
    unsigned const  elem = 5, major = 51;
    unsigned const base = 0, np = 100;
    int v;

    printf("Create array:\n1 - random\n2 - majority\n0 - exit\n");
    if (scanf("%i", &v) == 0) return EXIT_FAILURE;
    if (v == 0) return EXIT_SUCCESS;

    ar = calloc(len_ar, sizeof(int));
    if (ar == 0) return EXIT_FAILURE;

    clock_t start, finish;
    srand(time(NULL));

    if (v == 1) {
        for (unsigned i = 0; i < len_ar; i++) ar[i] = rand() % d;
    } else if (v == 2) {
        unsigned k = len_ar * major / 100;
        for (unsigned i = 0; i < k; i++) ar[i] = elem;
        for (unsigned i = k; i < len_ar; i++) ar[i] = rand() % d;
        fy_unsort(ar, len_ar);
    }

    printf("Source array:\n");
    for (unsigned i = base; i < ((len_ar > (np + base) ? np + base : len_ar)); i++) printf("%d ", ar[i]);
    printf("\n");


    printf("Majority element:\n");
    start = clock();
    int me1 = majority_element(ar, len_ar);
    finish = clock();
    printf("time (mcs): %d\n", finish - start);
    if (me1 == INT_MIN) {
        printf("There is no majority in the array!\n");
    } else {
        printf("majority_element = %i\n", me1);
    }

    printf("Majority element compact:\n");
    start = clock();
    int me2 = majority_element_q(ar, len_ar);
    finish = clock();
    printf("time (mcs): %d\n", finish - start);
    if (me2 == INT_MIN) {
        printf("There is no majority in the array!\n");
    } else {
        printf("majority_element = %i\n", me2);
    }

#if 0 // Сортировки с локальным принятием решения (выбором и вставками)
    printf("Insert sort\n");

    start = clock();
    ins_sort(ar, len_ar);
    finish = clock();
    printf("s: %d\nf: %d\np: %d\n", start, finish, finish - start);
    for (unsigned i = base; i < ((len_ar > (np + base) ? np + base : len_ar)); i++) printf("%d ", ar[i]);
    printf("\n");

    fy_unsort(ar, len_ar);

    printf("Select sort\n");
    start = clock();
    sel_sort(ar, len_ar);
    finish = clock();
    printf("s: %d\nf: %d\np: %d\n", start, finish, finish - start);
    for (unsigned i = base; i < ((len_ar > (np + base) ? np + base : len_ar)); i++) printf("%d ", ar[i]);
    printf("\n");

    fy_unsort(ar, len_ar);
#endif
#if 0 //Быстрая сортировка (std vs my)
    printf("stdlib::Quick sort\n");
    start = clock();
    qsort(ar, len_ar, sizeof(int), comparator_int);
    finish = clock();
    printf("s: %d\nf: %d\np: %d\n", start, finish, finish - start);
    for (unsigned i = base; i < ((len_ar > (np + base) ? np + base : len_ar)); i++) printf("%d ", ar[i]);
    printf("\n");

    fy_unsort(ar, len_ar);

    printf("My::Quick sort\n");
    start = clock();
    quick_sort(ar, len_ar);
    finish = clock();
    printf("s: %d\nf: %d\np: %d\n", start, finish, finish - start);
    for (unsigned i = base; i < ((len_ar > (np + base) ? np + base : len_ar)); i++) printf("%d ", ar[i]);
    printf("\n");
#endif
#if 0 //Сортировка слиянием in_place
    fy_unsort(ar, len_ar);    

    printf("Merge sort\n");
    start = clock();
    merge_sort(ar, len_ar);
    finish = clock();
    printf("s: %d\nf: %d\np: %d\n", start, finish, finish - start);
    for (unsigned i = base; i < ((len_ar > (np + base) ? np + base : len_ar)); i++) printf("%d ", ar[i]);
    printf("\n");
#endif
#if 0 //Сортировка слиянием
    fy_unsort(ar, len_ar);

    printf("Gemini::Merge sort\n");
    start = clock();
    merge_sort_gemini(ar, len_ar);
    finish = clock();
    printf("s: %d\nf: %d\np: %d\n", start, finish, finish - start);
    for (unsigned i = base; i < ((len_ar > (np + base) ? np + base : len_ar)); i++) printf("%d ", ar[i]);
    printf("\n");
#endif

#if 0 //поиск
    int elem = 17;
    unsigned pls = linear_search(ar, len_ar, elem);
    unsigned pbs = binary_search(ar, len_ar, elem);
    int * pcbs = cb_search(&elem, ar, len_ar, sizeof(int), cmp);
    printf("Linear search: %u, value: %i\n", pls, ar[pls]);
    printf("Binary search: %u, value: %i\n", pbs, ar[pbs]);
    printf("Common binary search: %u, value: %i\n", pcbs, *pcbs);
#endif

    free(ar);
}