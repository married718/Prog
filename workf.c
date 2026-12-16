#include <stdio.h>

#define MAX_N 10

double determinant(int n, double a[MAX_N][MAX_N]) {
    if (n == 1) return a[0][0];
    if (n == 2) return a[0][0] * a[1][1] - a[0][1] * a[1][0];

    double det = 0;
    double minor[MAX_N][MAX_N];

    for (int j = 0; j < n; j++) {
        for (int r = 1; r < n; r++) {
            int mc = 0;
            for (int c = 0; c < n; c++) {
                if (c == j) continue;
                minor[r - 1][mc++] = a[r][c];
            }
        }
        double sign = (j % 2 == 0) ? 1.0 : -1.0;
        det += sign * a[0][j] * determinant(n - 1, minor);
    }
    return det;
}

void solve_cramer(int n, double A[MAX_N][MAX_N], double B[MAX_N]) {
    double detA = determinant(n, A);

    if (detA == 0) {
        printf("Нет единственного решения (detA = 0)\n");
        return;
    }

    double X[MAX_N];

    for (int i = 0; i < n; i++) {
        double Ai[MAX_N][MAX_N];
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++)
                Ai[r][c] = A[r][c];

        for (int r = 0; r < n; r++)
            Ai[r][i] = B[r];

        double detAi = determinant(n, Ai);
        X[i] = detAi / detA;
    }

    printf("Решение системы:\n");
    for (int i = 0; i < n; i++)
        printf("x%d = %.2f\n", i + 1, X[i]);
}

int main(void) {
    int n;
    printf("Введите размер системы N (2..%d): ", MAX_N);
    scanf("%d", &n);

    if (n < 2 || n > MAX_N) {
        printf("Размер должен быть от 2 до %d\n", MAX_N);
        return 1;
    }

    double A[MAX_N][MAX_N];
    double B[MAX_N];

    printf("Введите матрицу коэффициентов %dx%d:\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%lf", &A[i][j]);

    printf("Введите вектор свободных членов (%d):\n", n);
    for (int i = 0; i < n; i++)
        scanf("%lf", &B[i]);

    solve_cramer(n, A, B);

    return 0;
}