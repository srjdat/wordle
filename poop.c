#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define GREEN "\033[0;32m"
#define GRAY "\033[0;90m"
#define RESET "\033[0m"

// checking how many letters are different
int difference(const char *current, const char *previous) {
	int count = 0; 
	
	int len = strlen(current);
	
	for (size_t i = 0; i < len; i++) {
		if (current[i] != previous[i]) {
			count++; // if this letter is not the same increment count
		}
	}
	
	return count; 
}

// length validation
char *len_validation(size_t *len) {
	char *line = NULL; // the user input
	size_t linecap = 0; // buffer space for the user input
	ssize_t linelen; // size of the user input
	
	// check if getline is returning end of file, if so throw out an error
	if ((linelen = getline(&line, &linecap, stdin)) == -1) {
        fprintf(stderr, "Error occurred\n");
        exit(EXIT_FAILURE);
    }
	
	// null terminate the user input
	line[linelen-1] = '\0';
	linelen--;
	
	*len = linelen;
	return line;    
}

// checking if word exists
bool exists(FILE *f, const char *word) {
	bool exists = false; // false by default
	
	char *lf = NULL;
	size_t lc = 0; 
	while(getline(&lf, &lc, f) != -1) {
		lf[strlen(lf) - 1] = '\0'; // set the last letter to null terminator
		if (strcmp(word, lf) == 0) {
			exists = true;
		} 
	} 
	
	return exists;
}

// print helper function
void print(const char *user_input, const char *comp_word, int *count) {
	// check for how many letters are correct and incorrect
	for (size_t i = 0; i < 4; i++) {
		if (user_input[i] == comp_word[i]) {
			printf(GREEN "%c" RESET, user_input[i]);
			count++;
		} else {
			printf(GRAY "%c" RESET, user_input[i]);
		}
	}
	puts(""); 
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
    size_t linecap = 0;
    while (getline(&linefeed, &linecap, f) != -1) { // unless it's end of file
        line_count++;
    }

    // random word each time
    int rand_num = arc4random()%line_count;
    // printf("%d\n", rand_num);
    
    // loop through file until we get rand_num th element
    int i = 0;
    linefeed = NULL;
    fseek(f, 0, SEEK_SET);
    while (i <= rand_num) {
        i++;
        getline(&linefeed, &linecap, f); // get the word
    }
    size_t size = 5; // how many letters the words have
	
    // allocate memory for the random word that we pick
    char *random_generated_word = calloc(5, sizeof(char)); // TODO: free this at the end

    strlcpy(random_generated_word, linefeed, size); // copy the word from the file to random generated word variable
    free(linefeed);
	
	char *user_input = NULL; // TODO: free this at the end
    const char *poop = "poop";
    int guess_count = 0; // increment every time user enters a word to output at the end
    bool first = true; 
	char prev[5] = {0};
	
	printf("%s\n", random_generated_word);

	int count = 0;
	
	while (true) {
		printf("%d", count);
		if (count == 4) { // all the letters are correct
        	printf("You Solved Today's Poople in %d tries!", guess_count);
            break;
        }

		printf("Enter your word > ");
		
  		// if this input is the first input
  		if (first) {
  			
  			// 1st check: whether the input is four letters or more
  			// if input is more or less than four letters then reject input
  			// if input is four letters, continue

			size_t len; 
			user_input = len_validation(&len); //  get user in

			// ensure user input is only 4 letters
  			if (len != 4) {
  				puts("Please enter a 4 letter word");
  			} else { // move onto second user input validation
  				// check if there is only one letter different
  				if (difference(user_input, random_generated_word) > 1) { // we compare with random generated word since this is the first guess
  					puts("Please only change one letter!"); // user changed more than one letter compared to given word
				} else { // user only changed one letter
					// check if the word exists
					fseek(f, 0, SEEK_SET); // reset it to the beginning of the file
					if (exists(f, user_input)) { // word exists
						// user made a valid input
						guess_count++; // increment guess count
						
						print(user_input, poop, &count);
						
						// change first to false since user can never have a first again
						first = false;
					} else {
						// word doesn't exist 
						puts("Word does not exist");
					}
				}
  			}
  		} else { // it isn't the first input
  			
  			// store the previous user_input
  			strlcpy(prev, user_input, size);
  			
  			// check length validation
  			size_t len; 
  			user_input = len_validation(&len);
  			if (len != 4) {
  				// not four letter word
  				puts("Please enter a 4 letter word");	
  				// set user_input to the previous one so we don't override prev
  				strlcpy(user_input, prev, size);
  			} else { // length is correct
  				// check for difference
  				if (difference(user_input, prev) > 1) {
  					puts("Please only change one letter!");
					// set user_input to the previous one so we don't override prev
					strlcpy(user_input, prev, size);
  				} else { // user only changed one letter
  					// check if word exists 
  					fseek(f, 0, SEEK_SET);
  					if (exists(f, user_input)) {
						// user made a valid input
						guess_count++; // increment guess count
						print(user_input, poop, &count);
  					} else {
  						puts("Word does not exist");
						// set user_input to the previous one so we don't override prev
						strlcpy(user_input, prev, size);
  					}
  				}
  			}
  		}     
    }
    
    // free all the stuff!
    free(random_generated_word);
    free(user_input);
    fclose(f); // close the file
    return 0;
}
