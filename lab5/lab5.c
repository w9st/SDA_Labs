#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 7
#define N 10
#define START_COL 1

int get_last_pos(void) {
    int end = N - 1;
    if ((end - START_COL) % 2 != 0) {
        end--;
    }
    return end;
}

void print_matrix(int A[M][N]) {
    printf("     ");
    for (int j = 0; j < N; j++) {
        if (j % 2 == START_COL) {
            printf(" c%d* ", j);
        } else {
            printf("  c%d ", j);
        }
    }
    printf("\n     ");
    for (int j = 0; j < N; j++) {
        printf("-----");
    }
    printf("\n");

    for (int i = 0; i < M; i++) {
        printf("r%d  |", i);
        for (int j = 0; j < N; j++) {
            printf("%4d ", A[i][j]);
        }
        printf("\n");
    }
}

void print_slice(int A[M][N], int end) {
    printf("[");
    for (int j = START_COL; j <= end; j += 2) {
        printf("%d", A[0][j]);
        if (j + 2 <= end) {
            printf(" ");
        }
    }
    printf("]");
}

void fill_matrix(int A[M][N], int mode, int end) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = rand() % 199 - 99;
        }
    }

    int count = (end - START_COL) / 2 + 1;
    for (int j = START_COL, idx = 0; j <= end; j += 2, idx++) {
        if (mode == 1) {
            A[0][j] = (idx + 1) * 10;
        } else if (mode == 3) {
            A[0][j] = (count - idx) * 10;
        }
    }
}

void bubble_sort_flag(int A[M][N], int end, int *passes, int *comparisons, int *swaps) {
    *passes = 0;
    *comparisons = 0;
    *swaps = 0;

    int flag = 1;
    int right = end;

    while (flag && right > START_COL) {
        flag = 0;
        (*passes)++;

        for (int j = START_COL; j < right; j += 2) {
            (*comparisons)++;
            if (A[0][j] > A[0][j + 2]) {
                int temp = A[0][j];
                A[0][j] = A[0][j + 2];
                A[0][j + 2] = temp;
                (*swaps)++;
                flag = 1;
            }
        }

        printf("  Pass %d: ", *passes);
        print_slice(A, end);
        printf(" (flag=%d)\n", flag);

        right -= 2;
    }
}

void run_case(int A[M][N], int mode, const char *title, int end,
              int *passes, int *comparisons, int *swaps) {
    fill_matrix(A, mode, end);

    printf("\n=== %s ===\n", title);
    printf("BEFORE:\n");
    print_matrix(A);

    printf("Sorting row 0 even positions ");
    print_slice(A, end);
    printf(":\n");

    bubble_sort_flag(A, end, passes, comparisons, swaps);

    printf("AFTER:\n");
    print_matrix(A);
    printf("Stats -> Passes: %d | Comparisons: %d | Swaps: %d\n",
           *passes, *comparisons, *swaps);
}

int main(void) {
    srand((unsigned int)time(NULL));

    int A[M][N];
    int end = get_last_pos();
    int p[3], c[3], s[3];

    printf("Matrix %dx%d | Variant 21: Bubble sort with flag (non-decreasing)\n", M, N);
    printf("Marked columns (*) = row 0 elements at 1-based even positions (0-based indices starting at %d)\n", START_COL);

    run_case(A, 1, "TEST 1: ALREADY SORTED", end, &p[0], &c[0], &s[0]);
    run_case(A, 2, "TEST 2: RANDOM", end, &p[1], &c[1], &s[1]);
    run_case(A, 3, "TEST 3: REVERSE SORTED", end, &p[2], &c[2], &s[2]);

    printf("\n=== SUMMARY TABLE ===\n");
    printf("Case            | Passes | Comparisons | Swaps\n");
    printf("----------------+--------+-------------+------\n");
    printf("Already sorted  | %6d | %11d | %5d\n", p[0], c[0], s[0]);
    printf("Random          | %6d | %11d | %5d\n", p[1], c[1], s[1]);
    printf("Reverse sorted  | %6d | %11d | %5d\n", p[2], c[2], s[2]);

    return 0;
}