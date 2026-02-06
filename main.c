#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

char f_name[50], l_name[50];
int acc_num = -1;
double total_cash = 0;
int secret_code = 1234;
int active_flag = 0;
double log_book[10];
int log_ptr = 0;

void trim_newline(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

void showMenu() {
    printf("\n--- BANK SYSTEM ---\n");
    printf("1. Create account\n");
    printf("2. Deposit\n");
    printf("3. Withdraw\n");
    printf("4. Check balance\n");
    printf("5. Change PIN\n");
    printf("6. Exit\n");
    printf("Selection: ");
}

void createAccount() {
    if (active_flag) {
        printf("Error: Account exists.\n");
        return;
    }

    getchar();

    printf("First Name: ");
    fgets(f_name, sizeof(f_name), stdin);
    trim_newline(f_name);

    printf("Last Name: ");
    fgets(l_name, sizeof(l_name), stdin);
    trim_newline(l_name);

    printf("Initial Fund: ");
    scanf("%lf", &total_cash);

    if (total_cash < 0) {
        printf("Invalid amount.\n");
        total_cash = 0;
        return;
    }

    acc_num = rand() % 9000 + 1000;
    active_flag = 1;

    for (int i = 0; i < 10; i++)
        log_book[i] = 0;

    log_ptr = 0;

    printf("Success. Your ID: %d\n", acc_num);
}

void deposit() {
    if (!active_flag) {
        printf("Create account first.\n");
        return;
    }

    double add_val;
    printf("Amount to deposit: ");
    scanf("%lf", &add_val);

    if (add_val > 0) {
        total_cash += add_val;
        log_book[log_ptr % 10] = add_val;
        log_ptr++;
        printf("Done.\n");
    } else {
        printf("Wrong amount.\n");
    }
}

void withdraw() {
    if (!active_flag) {
        printf("No active account.\n");
        return;
    }

    double take_val;
    printf("Amount to withdraw: ");
    scanf("%lf", &take_val);

    if (take_val > 0 && take_val <= total_cash) {
        total_cash -= take_val;
        log_book[log_ptr % 10] = -take_val;
        log_ptr++;
        printf("Done.\n");
    } else {
        printf("Insufficient funds or invalid amount.\n");
    }
}

void checkBalance() {
    if (!active_flag) {
        printf("No active account.\n");
        return;
    }

    int input_id;
    printf("Enter Account ID: ");
    scanf("%d", &input_id);

    if (input_id == acc_num) {
        printf("Owner: %s %s\n", f_name, l_name);
        printf("Balance: %.2f\n", total_cash);
        printf("Recent Transactions (Newest First):\n");

        int count = (log_ptr > 10) ? 10 : log_ptr;
        for (int i = 0; i < count; i++) {
            int idx = (log_ptr - 1 - i) % 10;
            printf("[%d] %.2f\n", i + 1, log_book[idx]);
        }
    } else {
        printf("ID mismatch.\n");
    }
}

void changePIN() {
    if (!active_flag) {
        printf("Create account first.\n");
        return;
    }

    int old_p;
    printf("Current PIN: ");
    scanf("%d", &old_p);

    if (old_p == secret_code) {
        printf("New PIN: ");
        scanf("%d", &secret_code);
        printf("PIN updated.\n");
    } else {
        printf("Wrong PIN.\n");
    }
}

int main() {
    int tries = 0, p_input, choice;

    srand(time(NULL));

    while (tries < 3) {
        printf("Enter PIN: ");
        scanf("%d", &p_input);

        if (p_input == secret_code)
            break;

        tries++;
        if (tries == 3)
            exit(0);
    }

    while (1) {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 5: changePIN(); break;
            case 6: exit(0);
            default: printf("Retry.\n");
        }
    }

    return 0;
}
