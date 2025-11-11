#include <stdio.h>
#include <string.h>
#include <ctype.h>

int check_guess(const char *secret, char *display, char guess) {
    int found = 0;
    for (int i = 0; secret[i] != '\0'; ++i) {
        if (toupper(secret[i]) == guess && display[i] == '_') {
            display[i] = guess;
            found = 1;
        }
    }
    return found;
}

int is_complete(const char *display) {
    for (int i = 0; display[i] != '\0'; ++i)
        if (display[i] == '_') return 0;
    return 1;
}

int main(void) {
    const char secret[] = "MENTOR";
    int len = strlen(secret);
    char display[len + 1];
    for (int i = 0; i < len; ++i) display[i] = '_';
    display[len] = '\0';

    int lives = 6;
    while (lives > 0 && !is_complete(display)) {
        printf("\nWord: ");
        for (int i = 0; i < len; ++i) printf("%c ", display[i]);
        printf("\nLives left: %d\n", lives);
        printf("Guess a letter: ");
        char input;
        if (scanf(" %c", &input) != 1) break;
        char guess = toupper(input);

        if (check_guess(secret, display, guess)) {
            printf("Good guess!\n");
        } else {
            printf("Wrong guess.\n");
            lives--;
        }
    }

    if (is_complete(display)) {
        printf("\nCongratulations! You won!\n");
    } else {
        printf("\nYou lost! The word was: %s\n", secret);
    }

    return 0;
}
