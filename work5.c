#include <stdio.h>
#include <math.h>

#define MAX_N 100 

double determinant(int n, double a[MAX_N][MAX_N]) {
    if (n == 1) return a[0][0];
    if (n == 2) return a[0][0] * a[1][1] - a[0][1] * a[1][0];

    double det = 0;
    double b[MAX_N][MAX_N];

    for (int j = 0; j < n; j++) {
        for (int r = 1; r < n; r++) {
            int mc = 0;
            for (int c = 0; c < n; c++) {
                if (c == j) continue;
                b[r - 1][mc++] = a[r][c];
            }
        }
        double sign = (j % 2 == 0) ? 1.0 : -1.0;
        det += sign * a[0][j] * determinant(n - 1, b);
    }
    return det;
}

void cramer(int n, double A[MAX_N][MAX_N], double B[MAX_N]) {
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
    
    printf("Решение системы (Метод Крамера):\n");
    for (int i = 0; i < n; i++) {
        printf("x%d = %.2f\n", i + 1, X[i]);
    }
}

int gauss(int n, double A[MAX_N][MAX_N], double B[MAX_N], double X[MAX_N]) {
    for (int i = 0; i < n; i++) {
        int pivot = i;
        for (int r = i + 1; r < n; r++) {
            if (fabs(A[r][i]) > fabs(A[pivot][i])) {
                pivot = r;
            }
        }

        if (fabs(A[pivot][i]) < 1e-12) return 0;

        if (pivot != i) {
            for (int c = 0; c < n; c++) {
                double tmp = A[i][c];
                A[i][c] = A[pivot][c];
                A[pivot][c] = tmp;
            }
            double t = B[i]; B[i] = B[pivot]; B[pivot] = t;
        }

        for (int r = i + 1; r < n; r++) {
            double factor = A[r][i] / A[i][i];
            for (int c = i; c < n; c++) {
                A[r][c] -= factor * A[i][c];
            }
            B[r] -= factor * B[i];
        }
    }

    for (int i = n - 1; i >= 0; i--) {
        double sum = B[i];
        for (int j = i + 1; j < n; j++) {
            sum -= A[i][j] * X[j];
        }
        X[i] = sum / A[i][i];
    }
    return 1;
}

int main(void) {
    int n;
    printf("Задайте размер матрицы N: ");
    scanf("%d", &n);

    if (n < 2 || n > MAX_N) {
        printf("Размер должен быть от 2 до %d\n", MAX_N);
        return 1;
    }

    double A[MAX_N][MAX_N];
    double B[MAX_N];
    double X[MAX_N];

    printf("Введите матрицу коэффициентов %dx%d:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%lf", &A[i][j]);
        }
    }

    printf("Введите свободные члены:\n");
    for (int i = 0; i < n; i++) {
        scanf("%lf", &B[i]);
    }

    if (n <= 10) {
        cramer(n, A, B);
    } else {
        printf("Используется метод Гаусса.\n");
        if (gauss(n, A, B, X)) {
            printf("Решение системы:\n");
            for (int i = 0; i < n; i++) {
                printf("x%d = %.2f\n", i + 1, X[i]);
            }
        } else {
            printf("Нет единственного решения (матрица вырождена)\n");
        }
    }

    return 0;
}