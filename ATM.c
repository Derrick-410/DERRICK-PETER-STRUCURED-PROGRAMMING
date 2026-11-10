#include <stdio.h>
#include <stdbool.h>

double current_balance = 0.0;
const int STORED_PIN = 1234;

bool login();
void showMenu();
void checkBalance();
void deposit(double amount);
void withdraw(double amount);

int main() {
    if (!login()) {
        printf("Maximum attempts exceeded. Exiting system.\n");
        return 0;
    }

    int choice;
    double amount;

    while (1) {
        showMenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while(getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                checkBalance();
                break;
            case 2:
                printf("Enter amount to deposit: ");
                scanf("%lf", &amount);
                deposit(amount);
                break;
            case 3:
                printf("Enter amount to withdraw: ");
                scanf("%lf", &amount);
                withdraw(amount);
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice. Please select an option from 1 to 4.\n");
        }
    }
    return 0;
}

bool login() {
    int entered_pin;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    while (attempts < MAX_ATTEMPTS) {
        printf("Please enter your PIN: ");
        scanf("%d", &entered_pin);

        if (entered_pin == STORED_PIN) {
            printf("Login successful.\n\n");
            return true;
        } else {
            attempts++;
            printf("Incorrect PIN. Attempts remaining: %d\n", MAX_ATTEMPTS - attempts);
        }
    }
    return false;
}

void showMenu() {
    printf("\n--- ATM Menu ---\n");
    printf("1. Balance Inquiry\n");
    printf("2. Deposit\n");
    printf("3. Withdraw\n");
    printf("4. Exit\n");
}

void checkBalance() {
    printf("Your current balance is: %.2f\n", current_balance);
}

void deposit(double amount) {
    if (amount > 0) {
        current_balance += amount;
        printf("Successfully deposited %.2f.\n", amount);
    } else {
        printf("Error: Deposit amount must be a positive number.\n");
    }
}

void withdraw(double amount) {
    if (amount <= 0) {
        printf("Error: Withdrawal amount must be a positive number.\n");
    } else if (amount > current_balance) {
        printf("Error: Insufficient funds. Your current balance is %.2f.\n", current_balance);
    } else {
        current_balance -= amount;
        printf("Successfully withdrew %.2f.\n", amount);
    }
}
