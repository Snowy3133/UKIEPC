
#include <stdio.h>
#include <stdlib.h>

int comp(const void *a, const void *b) {
    const int *x = a, *y = b;
    if (x[1] != y[1]) return y[1] - x[1];
    return x[0] - y[0];                 
}

int main(void) {
    int n, k;
    scanf("%d %d", &n, &k);

    static char w[1000][101];

    int freq[256][2] = {0};

    for (int i = 0; i < 256; i++) {
        freq[i][0] = i;
    }

    for (int i = 0; i < n; i++) {
        scanf("%100s", w[i]);
        for (char *p = w[i]; *p; p++) {
            freq[(unsigned char)*p][1]++;
        }
    }

    qsort(freq, 256, sizeof freq[0], comp);

    int keep[256] = {0};
    for (int j = 0; j < k && j < 256; j++) {
        keep[freq[j][0]] = 1;
    }

    for (int i = 0; i < n; i++) {
        for (char *p = w[i]; *p; p++) {
            if (!keep[(unsigned char)*p]) {
                *p = freq[0][0];
            }
        }
        printf("%s%c", w[i], i + 1 < n ? ' ' : '\n');
    }
    return 0;
}
