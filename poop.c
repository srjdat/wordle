#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define GREEN "\033[0;32m"
#define GRAY "\033[0;90m"
#define RESET "\033[0m"

int main() {
    // how many words there are
    int line_count = 0;

    // open four letter words text file with read only
    FILE *f = fopen("four_letter_words.txt", "rb");
    if (f == NULL) { // file doesn't exist
        perror("fopen");
        return -1;
    }

    // go line by line through the file to get the size
    char *linefeed = NULL;
    size_t size = 0;
    while (getline(&linefeed, &size, f) != -1) { // unless it's end of file
        line_count++;
    }

    // random word each time
    int rand_num = arc4random()%line_count;
    printf("%d\n", rand_num);

    // allocate memory for the random word that we pick
    char *random_generated_word = calloc(6, sizeof(char));

    // loop through file until we get rand_num th element
    int i = 0;
    linefeed = NULL;
    size = 5;
    fseek(f, 0, SEEK_SET);
    while (i <= rand_num) {
        i++;
        getline(&linefeed, &size, f); // get the word
    }
    fclose(f); // close the file

    strncpy(random_generated_word, linefeed, size-1); // copy the word from the file to random generated word variable
    random_generated_word[size-1] = '\0';
    free(linefeed);

    char *user_input = NULL;
    const char *poop = "poop";

    while (true) {
        int count = 0;
        printf("%s", random_generated_word);

        printf("Enter your word > ");
        size = 4;
        getline(&user_input, &size, stdin);

        char word_color_array[4] = "";

        for (size_t i = 0; i < 4; i++) {
            if (user_input[i] == random_generated_word[i]) {
                printf(GREEN "%c" RESET, user_input[i]);
            } else {
                printf(GRAY "%c" RESET, user_input[i]);
            }
        }

        if (count == 4) {
            break;
        }
    }

    return 0;
}
