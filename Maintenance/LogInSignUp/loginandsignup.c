#include <stdio.h>
#include <string.h>
#include "loginandsignup.h"
#include "../Utilities/asteriskpass.h"
#include "../MainSystem/medicine.h"
#include "../Utilities/clear.h"

//the assignment of SIZE and FILE_NAME can be found in the loginsignup header file

void signUp() {
    FILE *fp = fopen(FILE_NAME, "a+");
    char user[SIZE], pass[SIZE];
    char fileUser[SIZE], filePass[SIZE];
    int exists = 0;

    printf("Sign Up\n");
    printf("\tEnter Username: ");
    fgets(user, SIZE, stdin);
    user[strcspn(user, "\n")] = 0;

    rewind(fp);
    while (fscanf(fp, "%s %s", fileUser, filePass) != EOF) {//reads file until end of file
        if (strcmp(user, fileUser) == 0) { //looks at the file if user already exist
            exists = 1;
            break;
        }
    }

    if (exists) {
        clearScreen();
        printf("Username already exists!\n\n");
        fclose(fp);
        logIn();
        return;
    }

    printf("\tEnter Password: ");
    inputPassword(pass);

    fprintf(fp, "%s %s\n", user, pass);
    fclose(fp);

    clearScreen();
    printf("Account created!\n");

    medicineSystem(user);
}

void logIn() {
    FILE *fp = fopen(FILE_NAME, "r");
    char user[SIZE], pass[SIZE];
    char line[100], fileUser[SIZE], filePass[SIZE];
    int attempts = 0, found = 0;

    if (!fp) {
        printf("No users found.\n");
        return;
    }

    printf("Log In\n");

    while (attempts < 3) {
        printf("\tUsername: ");
        fgets(user, SIZE, stdin);
        user[strcspn(user, "\n")] = 0;

        printf("\tPassword: ");
        inputPassword(pass);

        rewind(fp);

        while (fgets(line, sizeof(line), fp)) {
            sscanf(line, "%s %s", fileUser, filePass);

            if (strcmp(user, fileUser) == 0 &&
                strcmp(pass, filePass) == 0) {
                found = 1;
                break;
            }
        }

        if (found) {
            clearScreen();
            printf("Login successful!\n");
            fclose(fp);
            medicineSystem(user);
            return;
        } else {
            printf("Invalid credentials.\n");
            attempts++;
        }
    }

    fclose(fp);
    printf("Too many attempts!\n");
}
