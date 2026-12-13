#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>

#define RULES "\n Initially, N matches are given.\n \
The first player takes any number of matches, but not all at once.\n \
Now the second can take no more than twice as many as the first.\n \
Then the first takes no more than twice as many as the second. And so on.\n \
The winner is the one who took the last match.\n"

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

unsigned winner(unsigned n, unsigned maxm) {
    unsigned long long f;
    unsigned basef, maxf, i, np, sf, *af;
    unsigned current_move = maxm, minr1;

    //Если можно забрать все - забираем!
    if (maxm >= n) {
        current_move = n;
        return current_move;
    }

    //Представляем n в системе счисления Фибоначчи
    //Определям количество цифр в представлении числа.
    //Для этого последовательно вычисляем fib() и сравниваем с n
    assert(n > 0);
    i = 1; f = fib(i);
    while (f <= n) f = fib(++i);
    maxf = i - 1; //fib(maxf) - максимальное слагаемое
    
    // Выделяем память для записи цифр числа
    af = calloc(maxf, sizeof(unsigned int));

    //Начинаем заполнять массив со старших разрядов
    //Заполняем массив слагаемых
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

#if 0 //Отладочная печать
    i = 0;
    printf("\n");
    while (i < maxf) {
        printf("%u %llu\n", af[i], mf[i]);
        i += 1;
    }
    printf("----\n");
#endif   

    //Проверяем является ли n числом Фибоначчи (sf == 1)
    i = 0; sf = 0;
    while (i < (maxf-1)) { 
        sf += af[i++];
    }
    assert(sf > 0 && "The sum of the digits cannot be 0!");

    //Ищем младший разряд 
    i = maxf-1; minr1 = 0;
    while (i > 0) {
        minr1 = maxf - i + 1;
        if (af[--i] == 1) break;
    }
    
    // Освобождаем память
    free(af);

    //Если n НЕ число Фибоначчи берем младшее слагаемое 
    //Если превышаем ограничение сверху, ,берем максимальное число
    current_move = (fib(minr1) > maxm) ? maxm : fib(minr1);
#if 0
    printf("\nfib %llu, mf %llu\n", fib(minr1), mf[i]);
#endif
    //Если n - число Фибоначчи
    if (sf == 1) {
        if (minr1 > 6) {
            //Пытаемся перейти к следующему числу Фибоначчи
            current_move = current_move - fib(minr1 - 1);
            //Берем максимум, если не получается
            if (current_move > maxm) current_move = maxm;
            //Проверяем "ошибку 1-го хода" - слишком большой шаг.
            if (n > current_move) {
                if ((n - current_move) <= (current_move * 2)) {
                    current_move = current_move / 2;
                }
            }
        } else {
            current_move = 1;
        }
    }   
    if (current_move == 0) current_move = 1;
    return current_move;
}


int fib_matches(void) {
    //Определяем кол-во спичек и очередность ходов 
    unsigned n = 0u, first = 0u;
    unsigned minm = 15u, maxm = 100u;
    int count = 0;
    //Вводим начальное число
    printf("\nLet's go...\n");
    for (;;) {
        printf("\nInput N (%u - %u): ", minm, maxm);
        count = scanf("%u", &n);
        if (count == 0) continue;
        if ((n < minm) || (n > maxm)) {
            printf("\nWrong number: %u ...Try again!\n", n);
            continue;
        }
        break;
    }
    //Договариваемся кто ходит первый
    //TODO: можно посчитать кому выгоднее ходить первым
    //Если n - фибоначчи, выигрывает второй, иначе - первый
    for (;;) {
        printf("\nWho goes first? (1 - You): ");
        count = scanf("%u", &first);
        if (count == 0) continue;
        if (first != 1) first = 0;
        break;
    }

    unsigned nm = n, next = first;
    unsigned last_move = 0, current_move = 0, max_move = n - 1; 
    //Главный цикл игры
    for (;;) {
        printf("\nMatchsticks left - %u\n", nm);
        if (next == 1) {
            for (;;) {
                printf("\nYour move (1 - %u): ", max_move);
                count = scanf("%u", &current_move);
                if (count == 0) continue;
                //Проверка корректности значения
                if ((current_move > max_move) || (current_move == 0)) {
                    printf("\nWrong move! Try again!");
                    continue;
                }
                break;
            }
        } else {
            printf("\nMy move: (1 - %u): ", max_move);
            current_move = winner(nm, max_move);
            printf("%u\n", current_move);
        }

        //Game over?
        if (current_move == nm) {
            if (next == 1) {
                printf("\nYou WIN!!! CONGRATULATION!!!");
            } else {
                printf("\nYou lose, baby...\nXA-XA-XA-XA!!!\n\n");
            }
            break;
        }
        //Пересчитываем переменные состояния;
        last_move = current_move;
        nm -= current_move;
        max_move = ((current_move * 2) < nm) ? (current_move * 2) : nm;
        current_move = 0;
        next = (next == 1) ? 0 : 1;
    }
    return 0;
}

int game(void) {
/*
Игра "Палочки Фибоначчи".
Правила игры:
Изначально дано N спичек.
Первый игрок берет любое кол-во спичек, но не все сразу. Теперь второй может
взять не больше, чем вдвое больше чем первый. Далее первый берет не больше 
чем вдвое больше второго. И так далее.
Выигрывает тот, кто взял последнюю спичку.
*/
    //Приветствие и диалог: 1. Показать правила 2. Начать игру
    printf("\n----Game HFW----\nMy name is Nim. And I'm the best at this game, baby!\n\n");
    unsigned n = 0;
    int count = 0, err;
    for (;;) {
        printf("\n0. Exit\n1. Game Rules.\n2. Start the Game!\nInput number: (0/1/2) ");
        count = scanf("%u", &n);
        if (count == 0) continue;
        if (n == 0) {
            return 0;
        } else if (n == 1) {
            printf(RULES);
        } else if (n == 2) {
            //Start Game
            err = fib_matches();
        }
    }
}

int main() {
    game();
}
