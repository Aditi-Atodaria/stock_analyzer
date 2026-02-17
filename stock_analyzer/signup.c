#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "login_authentication.h"

#define MAX_LEN 20
#define PASSWORD "Password"
#define USRNAME "Admin"


static void getPassword(char *password, int max_len){
	int i = 0;
	char ch;
	
	
    while (i < max_len - 1 && (ch = _getch()) != '\r') { // _getch() reads a character without echoing
        if (ch == '\b' && i > 0) { // Handle backspace
            printf("\b \b"); // Erase character and move cursor back
            i--;
        } else if (ch >= 32 && ch <= 126) { // Printable characters
            password[i++] = ch;
            printf("*"); // Print asterisk instead of character
        }
    }
    password[i] = '\0';
    printf("\n");
}

void signup(char *username, char *password) {
    char password_confirm[MAX_LEN];

    printf("\nSIGNUP PAGE\n");

    

    while (1) {
    	printf("\nEnter a Username: ");
    	scanf("%s", username);
    	printf("Enter Password:");
        getPassword(password, MAX_LEN);

        if (strcmp(username,USRNAME) == 0 && strcmp(password,PASSWORD) == 0) {
            printf("\nThe account is logged in successfully.\n");
            homeScreen();
            break; 
        } else {
            printf("? \nPasswords didn't match. Please try again.\n\n");
        }
    }
}

int entry() {
    char username[MAX_LEN];
    char password[MAX_LEN];

    signup(username, password);

   
    return 0;
}

