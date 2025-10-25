/*
 * This is a simple Hangman Game.
 * The program picks a random word from a list.
 * The user has 6 tries (body parts) to guess the word.
 * The program will show the user which letters are correct.
 */

// We need these "include" lines to use functions for:
// stdio.h   - Standard Input/Output (like printf, scanf, getchar)
// stdlib.h  - Standard Library (for rand, srand, and exit)
// time.h    - Time functions (for seeding the random number)
// string.h  - String functions (like strlen, strcpy, and strcmp)
// ctype.h   - Character Type functions (like toupper and isalpha)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

// The main function is where every C program starts
int main() {

    // --- 1. Declare Variables ---
    // We declare all the variables we will need at the top.

    // This array holds all the possible words.
    // An array of "char*" means an array of strings.
    char* word_list[] = {
        "PROGRAM",
        "COMPUTER",
        "DEVELOPER",
        "HANGMAN",
        "LANGUAGE",
        "GITHUB",
        "ARRAY",
        "VARIABLE"
    };
    
    char secret_word[50];     // The secret random word the computer picks
    char display_word[50];    // The word shown to the user (with underscores)
    char userGuess;           // The single letter the user types in
    
    int word_length;          // To store the length of the secret word
    int guesses_left = 6;     // The total number of wrong tries the user gets
    int wrong_guesses_made = 0; // To count how many wrong guesses user has made
    
    char guessed_letters[27]; // An array to store all letters already guessed
    int guess_count = 0;      // To count how many unique letters user has guessed
    
    // We can use a number as a "flag" to track if the user won.
    // 0 will mean false (they haven't won yet)
    // 1 will mean true (they won!)
    int gameWon = 0;

    // --- 2. Pick the Secret Word ---
    
    // "Seed" the random number generator.
    // If we don't do this, rand() will give the same "random" word
    // every time we run the program!
    // Using time(0) seeds it with the current second, so it's always different.
    srand(time(0));

    // Get the total number of words in our list
    int num_words = sizeof(word_list) / sizeof(word_list[0]);
    
    // Get a random index number.
    // rand() % num_words gives a number between 0 and (num_words - 1).
    int random_index = rand() % num_words;

    // Copy the random word from the list into our "secret_word" variable
    strcpy(secret_word, word_list[random_index]);
    
    // Get the length of the word and store it
    word_length = strlen(secret_word);

    // --- 3. Initialize the Game ---

    // We use a "for" loop to fill the display_word with underscores.
    for (int i = 0; i < word_length; i++) {
        display_word[i] = '_';
    }
    // We must add this "null terminator" at the end to make it a valid C string.
    display_word[word_length] = '\0';
    
    // We also make sure our "guessed_letters" string is empty to start.
    guessed_letters[0] = '\0';

    printf("Welcome to Hangman!\n");
    printf("I am thinking of a %d-letter word.\n", word_length);
    printf("You have %d wrong guesses to find it.\n\n", guesses_left);

    // --- 4. The Main Game Loop ---
    
    // We use a "while" loop to keep asking the user for a guess.
    // The loop will continue as long as two things are true:
    // 1. The user has NOT won yet (gameWon is still 0)
    // 2. The user has NOT run out of guesses (wrong_guesses_made is less than guesses_left)
    while (gameWon == 0 && wrong_guesses_made < guesses_left) {
        
        // Show the current game state
        printf("----------------------------------------\n");
        printf("You have %d wrong guesses left.\n", guesses_left - wrong_guesses_made);
        
        // Print the word with spaces (e.g., "P R O _ R A M")
        printf("Word:   ");
        for(int i = 0; i < word_length; i++) {
            printf("%c ", display_word[i]);
        }
        printf("\n");

        // Print the letters they have already guessed
        printf("Guessed: ");
        for (int i = 0; i < guess_count; i++) {
            printf("%c ", guessed_letters[i]);
        }
        printf("\n");

        printf("Enter your guess: ");
        
        // Get the user's input. Note the space " %c"
        // The space tells scanf to skip any whitespace (like the 'Enter' key)
        scanf(" %c", &userGuess);
        
        // This 'while' loop clears any extra characters the user typed.
        // It reads characters until it finds the 'Enter' key ('\n').
        while (getchar() != '\n');

        // --- 5. Check the Guess ---

        // First, check if the input is actually a letter
        if (!isalpha(userGuess)) {
            printf("That's not a letter! Please try again.\n\n");
            continue; // This skips the rest of the loop and starts it over
        }
        
        // Convert the guess to uppercase so we can compare it
        userGuess = toupper(userGuess);

        // Next, check if this letter has already been guessed
        int already_guessed = 0; // Use a flag, just like 'gameWon'
        for (int i = 0; i < guess_count; i++) {
            if (guessed_letters[i] == userGuess) {
                already_guessed = 1; // Set flag to true
                break; // Stop the loop, we found it
            }
        }

        if (already_guessed == 1) {
            printf("You already guessed '%c'. Try a different letter.\n\n", userGuess);
            continue; // Skip the rest of the loop
        }

        // If it's a new, valid guess, add it to our list
        guessed_letters[guess_count] = userGuess;
        guess_count = guess_count + 1;
        
        // Now, check if the letter is in the secret word
        int found_letter = 0; // Another flag! 0=false, 1=true
        for (int i = 0; i < word_length; i++) {
            if (secret_word[i] == userGuess) {
                display_word[i] = userGuess; // Update the display
                found_letter = 1; // Set flag to true
            }
        }

        // --- 6. Handle Guess Outcome ---
        
        // If the letter was found...
        if (found_letter == 1) {
            printf("Good guess! '%c' is in the word.\n\n", userGuess);
            
            // --- 7. Check for Win Condition ---
            // After a correct guess, we check if the user has won.
            // We use strcmp (string compare) to see if the two strings are identical.
            // strcmp returns 0 if they are a perfect match.
            if (strcmp(secret_word, display_word) == 0) {
                printf("\nCongratulations! You guessed it!\n");
                printf("The word was %s.\n", secret_word);
                gameWon = 1; // Set the flag to 1 (true) so the loop stops
            }
        } 
        // If the letter was not found...
        else {
            printf("Sorry, '%c' is not in the word.\n\n", userGuess);
            // Add 1 to the wrong guess counter
            wrong_guesses_made = wrong_guesses_made + 1;
        }
    } // The loop ends here and will repeat if the conditions are still true

    // --- 8. End of Game ---
    
    // After the loop finishes, we check WHY it finished.
    // If the gameWon flag is still 0, it means they ran out of guesses.
    if (gameWon == 0) {
        printf("\nSorry, you ran out of guesses.\n");
        printf("The word I was thinking of was %s.\n", secret_word);
    }

    printf("Thanks for playing!\n");
    
    // Tell the operating system that the program finished successfully
    return 0; 
}
