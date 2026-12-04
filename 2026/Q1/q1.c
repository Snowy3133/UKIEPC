

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LEN 1000

int comp(const void* a, const void* b) {
    const int *x = *(const int * const *)a;
    const int *y = *(const int * const *)b;

    return (x[1] != y[1]) ? (y[1] > x[1]) - (y[1] < x[1]) : (x[0] > y[0]) - (x[0] < y[0]);
}

void solution(char* word, int size, int word_length) {

    int** letter_freq = (int**) malloc(125 * sizeof(int*));

    for (int i = 0; i < 125; i++) {
        letter_freq[i] = (int*) malloc(2 * sizeof(int));
        letter_freq[i][0] = i;
        letter_freq[i][1] = 0;
    }

    for (int i = 0; i < word_length; i++) {
        int current_char = (int) word[i];
        if (current_char == 32) {
            continue;
        }
        letter_freq[current_char][1]++;
    }

    qsort(letter_freq, 125, sizeof(int*), comp);

    for (int i = 0; i < word_length; i++) {
        int current_char = word[i];
        if (current_char == 32) {
            continue;
        }
        for (int j = 0; j < 125; j++) {
            if (j >= size) {
                word[i] = (char) letter_freq[0][0]; 
                break;
            }
            if (letter_freq[j][0] == current_char) {
                break;
            }
        }
    }
}

int main(void) {
    int size;
    printf("How many words: ");
    if (scanf("%d", &size) != 1) return 1;
   
    printf("How many letters can be used: ");
    if (scanf("%d", &size) != 1) return 1;

    printf("What are the words: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    char *word = malloc(MAX_LEN + 1);
    if (!word || !fgets(word, MAX_LEN + 1, stdin)) return 1;
    word[strcspn(word, "\n")] = '\0';
    int word_length = (int)strlen(word);

    solution(word, size, word_length);

    puts(word);
    free(word);
    return 0;
}

