#include <stdio.h>
#include <stdbool.h>

#define MAX_N 10
#define RANGE_MIN 0.0
#define RANGE_MAX 5.0

void print_matrix(double A[MAX_N][MAX_N], int n) {
    printf("\nEntered matrix A[%d][%d]:\n", n, n);
    printf("     ");
    for (int j = 0; j < n; j++) {
        printf(" col%-3d", j);
    }
    printf("\n     ");
    for (int j = 0; j < n; j++) {
        printf("-------");
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("r%-2d |", i);
        for (int j = 0; j < n; j++) {
            printf("%6.2f ", A[i][j]);
        }
        printf("\n");
    }
}

bool binary_search_skew_diag(double A[MAX_N][MAX_N], int n,
                             int *out_row, int *out_col, int *out_k, int *out_steps) {
    int L = 0;
    int R = n - 1;
    int steps = 0;

    printf("\n=== Binary Search (Algorithm #1) on Skew Diagonal ===\n");
    printf("Target range: [%.1f, %.1f]\n", RANGE_MIN, RANGE_MAX);

    while (L <= R) {
        int mid = L + (R - L) / 2;
        int row = n - 1 - mid;
        int col = mid;
        double val = A[row][col];
        steps++;

        printf("Step %d: L=%d, R=%d, mid=%d -> A[%d][%d] = %.2f ",
               steps, L, R, mid, row, col, val);

        if (val >= RANGE_MIN && val <= RANGE_MAX) {
            printf("(in [%.1f, %.1f] -> FOUND!)\n", RANGE_MIN, RANGE_MAX);
            *out_row = row;
            *out_col = col;
            *out_k = mid;
            *out_steps = steps;
            return true;
        } else if (val > RANGE_MAX) {
            printf("(> %.1f -> move right, L = %d)\n", RANGE_MAX, mid + 1);
            L = mid + 1;
        } else {
            printf("(< %.1f -> move left, R = %d)\n", RANGE_MIN, mid - 1);
            R = mid - 1;
        }
    }

    *out_steps = steps;
    return false;
}

int main(void) {
    int n;
    double A[MAX_N][MAX_N];

    printf("Enter matrix size n (recommended 7..10, max %d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("Input error: n must be an integer between 1 and %d.\n", MAX_N);
        return 1;
    }

    printf("Enter %d x %d real numbers (skew diagonal must be non-increasing from bottom-left to top-right):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%lf", &A[i][j]) != 1) {
                printf("Input error at A[%d][%d].\n", i, j);
                return 1;
            }
        }
    }

    print_matrix(A, n);

    int row = -1, col = -1, k = -1, steps = 0;
    bool found = binary_search_skew_diag(A, n, &row, &col, &k, &steps);

    printf("\n--- Result ---\n");
    if (found) {
        printf("Element in [%.1f, %.1f] FOUND: %.2f\n", RANGE_MIN, RANGE_MAX, A[row][col]);
        printf("0-based coordinates: A[%d][%d] (diagonal position k = %d)\n", row, col, k);
        printf("1-based coordinates: (%d, %d)\n", row + 1, col + 1);
    } else {
        printf("No element from [%.1f, %.1f] found on the skew diagonal.\n", RANGE_MIN, RANGE_MAX);
    }
    printf("Steps taken by binary search: %d (max for linear search: %d)\n", steps, n);

    return 0;
}