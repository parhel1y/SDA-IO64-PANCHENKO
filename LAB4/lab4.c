#include <stdio.h>

#define ROWS 7
#define COLS 8

void print_matrix(const double a[ROWS][COLS], int m, int n) {
    printf("Матриця A[%d][%d]:\n", m, n);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%6.1f ", a[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int search_last_row(const double a[ROWS][COLS], int m, int n, double x, int *steps) {
    int left = 0;
    int right = n - 1;
    int count = 0;

    while (left <= right) {
        int mid = (left + right) / 2;
        count++;

        if (a[m - 1][mid] == x) {
            if (steps != NULL) {
                *steps = count;
            }
            return mid;
        }
        if (x < a[m - 1][mid]) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    if (steps != NULL) {
        *steps = count;
    }
    return -1;
}

int search_first_col(const double a[ROWS][COLS], int m, double x, int *steps) {
    int left = 0;
    int right = m - 1;
    int count = 0;

    while (left <= right) {
        int mid = (left + right) / 2;
        count++;

        if (a[mid][0] == x) {
            if (steps != NULL) {
                *steps = count;
            }
            return mid;
        }
        if (x < a[mid][0]) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    if (steps != NULL) {
        *steps = count;
    }
    return -1;
}

void test_search(const double a[ROWS][COLS], int m, int n, double x) {
    int row_steps = 0;
    int col_steps = 0;

    int col_idx = search_last_row(a, m, n, x, &row_steps);
    int row_idx = search_first_col(a, m, x, &col_steps);

    printf("Пошук X = %.1f:\n", x);

    if (col_idx != -1) {
        printf("  Останній рядок: знайдено на [%d][%d] (кроків: %d)\n",
               m - 1, col_idx, row_steps);
    } else {
        printf("  Останній рядок: не знайдено (кроків: %d)\n", row_steps);
    }

    if (row_idx != -1) {
        printf("  Перший стовпчик: знайдено на [%d][0] (кроків: %d)\n\n",
               row_idx, col_steps);
    } else {
        printf("  Перший стовпчик: не знайдено (кроків: %d)\n\n", col_steps);
    }
}

int main(void) {
    double a[ROWS][COLS] = {
        {-3.5,  1.0,  2.0,  3.0,  4.0,  5.0,  6.0,  7.0},
        {-1.2,  8.1,  0.5, -2.3,  4.4,  1.1,  9.2,  3.3},
        {-1.2,  5.5,  6.6,  7.7,  8.8,  9.9,  0.1,  2.2},
        { 0.5, -4.0,  3.1,  2.7,  1.6,  0.0,  5.4,  6.8},
        { 2.0,  9.1,  8.2,  7.3,  6.4,  5.5,  4.6,  3.7},
        { 2.0,  1.2,  2.3,  3.4,  4.5,  5.6,  6.7,  7.8},
        { 4.5,  4.5,  5.5,  7.2,  7.2,  7.2,  9.0, 12.4}
    };

    double targets[] = {7.2, -3.5, 4.5, 12.4, 2.0, 3.0};
    int k = sizeof(targets) / sizeof(targets[0]);

    print_matrix(a, ROWS, COLS);

    for (int i = 0; i < k; i++) {
        test_search(a, ROWS, COLS, targets[i]);
    }

    return 0;
}
