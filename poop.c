#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define GREEN "\033[0;32m"
#define GRAY "\033[0;90m"
#define RESET "\033[0m"

int difference(const char *current, const char* previous) {
	int count = 0; 
	
	int len = strlen(current);
	
	for (size_t i = 0; i < len; i++) {
		if (current[i] != previous[i]) {
			count++; // if this letter is not the same increment count
		}
	}
	
	return count; 
}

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
    char *random_generated_word = calloc(5, sizeof(char));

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
    int guess_count = 0; // increment every time user enters a word to output at the end
    bool first = true; 
	char *prev = calloc(5, sizeof(char)); 
	printf("%s", random_generated_word);

	while (true) {
        int count = 0;

        
        // check if they changed one letter or not
        if (!first) {
        	// not the first guess so there's a previous answer
        	strlcpy(prev, user_input, size); // copy over previous user_input to prev
        	printf("%s", prev);
			
			// get new user input
			printf("Enter your word > ");
			scanf("%4s", user_input);
			// increment user count
			guess_count++;
			
			// get difference
			if (difference(user_input, prev) > 1) {
				puts("Please only change one letter");
			} else {
				for (size_t i = 0; i < 4; i++) {
					if (user_input[i] == poop[i]) {
						printf(GREEN "%c" RESET, user_input[i]);
						count++;
					} else {
						printf(GRAY "%c" RESET, user_input[i]);
					}
				}
				puts("\n"); // new line after 
			}
		} else {
        	// first guess so compare with word given
			
			// get new user input
			printf("Enter your word > ");
			size = 4;
			getline(&user_input, &size, stdin);
			// increment user count
			guess_count++;
			
			if (difference(user_input, random_generated_word) > 1) {
				puts("Please only change one letter");
			} else {
				for (size_t i = 0; i < 4; i++) {
					if (user_input[i] == poop[i]) {
						printf(GREEN "%c" RESET, user_input[i]);
						count++;
					} else {
						printf(GRAY "%c" RESET, user_input[i]);
					}
				}
				puts("\n"); // new line after 			
			}
		
			first = false;	
        }
        

		
        if (count == 4) { // all the letters are correct
        	printf("You Solved Today's Poople in %d tries!", guess_count);
            break;
        }
    }
    
    // free all the stuff!
    free(random_generated_word);
    return 0;
}
