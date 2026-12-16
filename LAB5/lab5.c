#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8

void print_matrix(const int a[N][N], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", a[i][j]);
        }
        printf("\n");
    }
}

void print_skew_diagonal(const int a[N][N], int n) {
    printf("Побічна діагональ ([%d][0] -> [0][%d]): ", n - 1, n - 1);
    for (int k = 0; k < n; k++) {
        printf("%d ", a[n - 1 - k][k]);
    }
    printf("\n");
}

void fill_matrix(int a[N][N], int n, int mode) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = rand() % 90 + 10;
        }
    }

    for (int k = 0; k < n; k++) {
        if (mode == 1) {
            a[n - 1 - k][k] = (k + 1) * 5;
        } else if (mode == 2) {
            a[n - 1 - k][k] = rand() % 90 + 10;
        } else {
            a[n - 1 - k][k] = (n - k) * 5;
        }
    }
}

void insertion_sort_skew_left(int a[N][N], int n, int *comparisons, int *shifts) {
    int comp = 0;
    int moves = 0;

    for (int i = 1; i < n; i++) {
        int x = a[n - 1 - i][i];
        int j = 0;

        while (j < i) {
            comp++;
            if (a[n - 1 - j][j] <= x) {
                j++;
            } else {
                break;
            }
        }

        if (j < i) {
            for (int k = i; k > j; k--) {
                a[n - 1 - k][k] = a[n - 1 - (k - 1)][k - 1];
                moves++;
            }
            a[n - 1 - j][j] = x;
        }
    }

    if (comparisons != NULL) {
        *comparisons = comp;
    }
    if (shifts != NULL) {
        *shifts = moves;
    }
}

void run_test(const char *title, int mode) {
    int a[N][N];
    int comp = 0;
    int shifts = 0;

    fill_matrix(a, N, mode);

    printf("=== %s ===\n", title);
    printf("До сортування:\n");
    print_matrix(a, N);
    print_skew_diagonal(a, N);

    insertion_sort_skew_left(a, N, &comp, &shifts);

    printf("\nПісля сортування:\n");
    print_matrix(a, N);
    print_skew_diagonal(a, N);
    printf("Порівнянь: %d, зсувів: %d\n\n", comp, shifts);
}

int main(void) {
    srand((unsigned)time(NULL));

    run_test("Випадок 1: Вже відсортована побічна діагональ", 1);
    run_test("Випадок 2: Випадкові числа", 2);
    run_test("Випадок 3: Обернено відсортована побічна діагональ", 3);

    return 0;
}

