#include <stdio.h>
#include "LoginSignUp/loginandsignup.h"
#include "Utilities/clear.h"

int main() {
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Sign Up\n2. Log In\n3. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                clearScreen();
                signUp();
                break;
            case 2:
                clearScreen();
                logIn();
                break;
        }

    } while (choice != 3);

    return 0;
}
