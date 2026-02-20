#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int k, n, m, q;
    scanf("%d %d %d %d", &k, &n, &m, &q);

    // Allocate memory for T and P
    int **T = (int **)malloc(k * sizeof(int *));
    for (int i = 0; i < k; i++) {
        T[i] = (int *)malloc(n * sizeof(int));
    }
    int **P = (int **)malloc(k * sizeof(int *));
    for (int i = 0; i < k; i++) {
        P[i] = (int *)malloc(m * sizeof(int));
    }

    // Read T
    for (int i = 0; i < k; i++) {
        char *line = (char *)malloc(n + 1);
        scanf("%s", line);
        for (int j = 0; j < n; j++) {
            char c = line[j];
            if (c >= 'A' && c <= 'Z') {
                T[i][j] = c - 'A';
            } else {
                T[i][j] = 26 + (c - 'a');
            }
        }
        free(line);
    }

    // Read P
    for (int i = 0; i < k; i++) {
        char *line = (char *)malloc(m + 1);
        scanf("%s", line);
        for (int j = 0; j < m; j++) {
            char c = line[j];
            if (c >= 'A' && c <= 'Z') {
                P[i][j] = c - 'A';
            } else {
                P[i][j] = 26 + (c - 'a');
            }
        }
        free(line);
    }

    // Precompute d_pows
    int d = 52;
    int *d_pows = (int *)malloc(k * sizeof(int));
    d_pows[0] = 1;
    for (int i = 1; i < k; i++) {
        d_pows[i] = (d_pows[i-1] * d) % q;
    }

    // Compute T_prime
    int *T_prime = (int *)malloc(n * sizeof(int));
    for (int j = 0; j < n; j++) {
        int sum = 0;
        for (int i = 0; i < k; i++) {
            int exponent = k - 1 - i;
            sum = (sum + T[i][j] * d_pows[exponent]) % q;
        }
        T_prime[j] = sum;
    }

    // Compute P_prime
    int *P_prime = (int *)malloc(m * sizeof(int));
    for (int j = 0; j < m; j++) {
        int sum = 0;
        for (int i = 0; i < k; i++) {
            int exponent = k - 1 - i;
            sum = (sum + P[i][j] * d_pows[exponent]) % q;
        }
        P_prime[j] = sum;
    }

    // Output T_prime and P_prime
    for (int j = 0; j < n; j++) {
        printf("%d%c", T_prime[j], j == n - 1 ? '\n' : ' ');
    }
    for (int j = 0; j < m; j++) {
        printf("%d%c", P_prime[j], j == m - 1 ? '\n' : ' ');
    }

    // KMP algorithm to find all valid shifts
    int *prefix = (int *)malloc(m * sizeof(int));
    prefix[0] = 0;
    int len = 0;
    for (int i = 1; i < m; ) {
        if (P_prime[i] == P_prime[len]) {
            len++;
            prefix[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = prefix[len - 1];
            } else {
                prefix[i] = 0;
                i++;
            }
        }
    }

    int *shifts = (int *)malloc(n * sizeof(int));
    int shift_count = 0;
    int i = 0, j = 0;
    while (i < n) {
        if (T_prime[i] == P_prime[j]) {
            i++;
            j++;
            if (j == m) {
                shifts[shift_count++] = i - m;
                j = prefix[j - 1];
            }
        } else {
            if (j != 0) {
                j = prefix[j - 1];
            } else {
                i++;
            }
        }
    }

    // Output KMP shifts
    if (shift_count == 0) {
        printf("-1\n");
    } else {
        for (int s = 0; s < shift_count; s++) {
            printf("%d%c", shifts[s], s == shift_count - 1 ? '\n' : ' ');
        }
    }

    // Check spurious hits
    int *spurious = (int *)malloc(shift_count * sizeof(int));
    int spurious_count = 0;

    for (int s_idx = 0; s_idx < shift_count; s_idx++) {
        int s = shifts[s_idx];
        int valid = 1;
        for (int p_col = 0; p_col < m; p_col++) {
            int t_col = s + p_col;
            for (int row = 0; row < k; row++) {
                if (T[row][t_col] != P[row][p_col]) {
                    valid = 0;
                    break;
                }
            }
            if (!valid) break;
        }
        if (!valid) {
            spurious[spurious_count++] = s;
        }
    }

    // Output spurious hits
    if (spurious_count == 0) {
        printf("-1\n");
    } else {
        for (int s = 0; s < spurious_count; s++) {
            printf("%d%c", spurious[s], s == spurious_count - 1 ? '\n' : ' ');
        }
    }

    // Free allocated memory
    for (int i = 0; i < k; i++) {
        free(T[i]);
        free(P[i]);
    }
    free(T);
    free(P);
    free(d_pows);
    free(T_prime);
    free(P_prime);
    free(prefix);
    free(shifts);
    free(spurious);

    return 0;
}
