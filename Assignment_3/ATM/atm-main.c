#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ATTEMPTS 3

double balance = 50000.00;



int login(char *username, int pin){
    char correctUsername[100] = "Smith";
    int correctPin = 9999;

    if (strcmp(username, correctUsername) == 0 && pin == correctPin){
        return 1;
    }
    return 0;

}

int Menu() {
    int choice = 0;
    int userchoice;
    printf("\n ____MENU____ \n");
    printf("1. Check Balance\n");
    printf("2. Deposit\n");
    printf("3. Withdraw\n");
    printf("4. Exit\n");
    printf("Enter your choice:   ");

    userchoice = scanf("%d", &choice);
    if (userchoice != 1){
        choice = 0;
    }

    return choice;
}

double checkBalance(){
    return balance;
}

int deposit(double amount){
    if (amount > 0){
        balance = balance + amount;
        return 1;
    }
    return 0;
}

int withdraw(double amount){
    if (amount > 0){
    if (amount > balance){
        return 2;
    }
    balance = balance - amount;
    return 1;
 }
 return 0;
}

int main(){
    char username[100] = "";
    int pin = 0;
    int attempts = 0;
    int loggedIn = 0;
    int nameok;
    int pinok;
    int choice = 0;
    int userchoice;
    int result;
    double amount;

    while (attempts < MAX_ATTEMPTS && loggedIn == 0){
        printf("Enter username: ");
        nameok = scanf("%99s", username);
        printf("Enter PIN: ");
        pinok = scanf("%d", &pin);

        if (nameok == 1 && pinok == 1 && login(username, pin) == 1){
            loggedIn = 1;
        } else{
            attempts++;
            if (attempts < MAX_ATTEMPTS){
                printf("Wrong username or pin. You have %d attempts left.\n", MAX_ATTEMPTS - attempts);
            }
        }
    }

    if (loggedIn == 0){
        printf("Too many attempts, access denied.\n");
        return 0;
    }

    printf("\nLogin successful. Welcome, %s!\n", username);

    while (choice != 4){
        choice = Menu();

        if (choice == 1){
            printf("your balance is %.2f\n", checkBalance());
        } else if (choice == 2){
            printf("Enter amount to deposit: ");

            userchoice = scanf("%lf", &amount);
            if (userchoice != 1){
                printf("Invalid input, please enter a number.\n");
            } else {
                result = deposit(amount);
                if (result == 1){
                    printf("Deposit successful. New balance is: %.2lf\n", checkBalance());
                } else {
                    printf("Invalid amount. Must be positive no.\n");
                }
            }

        } else if (choice == 3){
            printf("Enter amount to withdraw: ");

            userchoice = scanf("%lf", &amount);
            if (userchoice != 1){
                printf("Invalid input, enter a number\n");
            } else {
                result = withdraw(amount);
                if (result == 1){
                    printf("Withddrawal successful. new balance is: %.2f\n", checkBalance());
                } else if (result == 2){
                    printf("Insuffucuent balance. Your balance is %.2f\n", checkBalance());
                } else {
                    printf("Invalid amount, must be a positive number\n");
                }
            }
        } else if (choice == 4){
            printf("Exiting, thanks for using the ATM.\n");
        } else {
            printf("Ivalid Choice. Enter a number from 1 to 4.\n");
        }
    }
    return 0;
}
