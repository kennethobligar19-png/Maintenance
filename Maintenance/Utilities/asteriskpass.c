#include <stdio.h>
#include <conio.h>
#include "asteriskpass.h"

//Hides the password while typing by using *
void inputPassword(char password[]) {
    int i = 0;
    char ch;

    while (1) {
        ch = getch(); //for 1 key press

        if (ch == 13) //enter
            break;
        else if (ch == 8 && i > 0) { //backspace
            i--;
            printf("\b \b");//
        } else {
            password[i++] = ch; //post-increment, stores data first then updates the variable
            printf("*");
        }
    }

    password[i] = '\0';
    printf("\n");
}
