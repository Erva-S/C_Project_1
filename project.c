#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Function to generate a strong random password
void generatePassword(int length, char specialChars[]) {
    // Basic character sets
    char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
    char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char numbers[]   = "0123456789";
    
    // Array to store all possible characters
    char allChars[200] = "";
    strcat(allChars, lowercase);
    strcat(allChars, uppercase);
    strcat(allChars, numbers);
    strcat(allChars, specialChars);  // Add user-specified special characters

    int totalChars = strlen(allChars);
    char password[100];  // limit to 100 for safety
    int index;

    // STEP 1: Ensure at least one of each type (if available)
    password[0] = lowercase[rand() % strlen(lowercase)];
    password[1] = uppercase[rand() % strlen(uppercase)];
    password[2] = numbers[rand() % strlen(numbers)];
    
    int pos = 3;
    if (strlen(specialChars) > 0) {
        password[pos++] = specialChars[rand() % strlen(specialChars)];
    }

    // STEP 2: Fill remaining characters randomly from all sets
    for (int i = pos; i < length; i++) {
        index = rand() % totalChars;
        password[i] = allChars[index];
    }

    // STEP 3: Shuffle the password so the required characters are mixed
    for (int i = 0; i < length; i++) {
        int j = rand() % length;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[length] = '\0'; // Proper string termination

    // STEP 4: Display the generated password
    printf("\nGenerated Strong Password: %s\n", password);
}

int main() {
    int length;
    char specialChars[50];
    char choice;

    srand(time(0)); // Seed random number generator

    printf("=== Strong Password Generator ===\n");

    // Input: password length
    printf("Enter desired password length (minimum 4): ");
    scanf("%d", &length);

    // Minimum check for password length
    if (length < 4) {
        printf("Password length should be at least 4 for strong security.\n");
        return 0;
    }

    // Input: special characters inclusion
    printf("Do you want to include special characters? (y/n): ");
    scanf(" %c", &choice);  // space before %c skips newline

    if (choice == 'y' || choice == 'Y') {
        printf("Enter special characters to include (e.g. !@#$%%^&*): ");
        scanf("%s", specialChars);
    } else {
        strcpy(specialChars, ""); // No special characters
    }

    // Generate and display password
    generatePassword(length, specialChars);

    return 0;
}