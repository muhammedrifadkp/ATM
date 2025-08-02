#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define FILE_NAME "accounts.dat"

typedef struct {
    int accNo;
    char name[50];
    int pin;
    float balance;
} Account;\


Account users[MAX_USERS];
int userCount = 0;

// Load all users from file
void loadUsers() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp != NULL) {
        while (fread(&users[userCount], sizeof(Account), 1, fp)) {
            userCount++;
        }
        fclose(fp);
    }
}

// Save all users to file
void saveUsers() {
    FILE *fp = fopen(FILE_NAME, "wb");
    for (int i = 0; i < userCount; i++) {
        fwrite(&users[i], sizeof(Account), 1, fp);
    }
    fclose(fp);
}

// Check if account number already exists
int isAccountExists(int accNo) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].accNo == accNo) return 1;
    }
    return 0;
}

// Create a new user account (Registration)
void createAccount() {
    if (userCount >= MAX_USERS) {
        printf("❌ Account limit reached. Cannot register more users.\n");
        return;
    }

    Account acc;
    acc.accNo = 1000 + userCount;

    printf("\n👤 New Account Registration\n");
    printf("Enter full name: ");
    getchar(); // flush newline
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = 0; // remove newline

    do {
        printf("Set a 4-digit PIN: ");
        scanf("%d", &acc.pin);
        if (acc.pin < 1000 || acc.pin > 9999) {
            printf("❗ Invalid PIN. It must be a 4-digit number.\n");
        }
    } while (acc.pin < 1000 || acc.pin > 9999);

    printf("Enter initial deposit (₹): ");
    scanf("%f", &acc.balance);
    if (acc.balance < 0) acc.balance = 0;

    users[userCount++] = acc;
    saveUsers();

    printf("\n✅ Registration Successful!\n");
    printf("Welcome, %s!\nYour Account Number: %d\n", acc.name, acc.accNo);
}

// Find account index by account number and pin
int findAccount(int accNo, int pin) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].accNo == accNo && users[i].pin == pin) {
            return i;
        }
    }
    return -1;
}

// Check balance
void checkBalance(Account *acc) {
    printf("Current balance: ₹%.2f\n", acc->balance);
}

// Deposit money
void depositMoney(Account *acc) {
    float amt;
    printf("Enter amount to deposit: ₹");
    scanf("%f", &amt);
    if (amt > 0) {
        acc->balance += amt;
        printf("Deposited ₹%.2f successfully.\n", amt);
    } else {
        printf("Invalid amount.\n");
    }
}

// Withdraw money
void withdrawMoney(Account *acc) {
    float amt;
    printf("Enter amount to withdraw: ₹");
    scanf("%f", &amt);
    if (amt > 0 && amt <= acc->balance) {
        acc->balance -= amt;
        printf("Withdrawn ₹%.2f successfully.\n", amt);
    } else {
        printf("Invalid or insufficient amount.\n");
    }
}

// Transfer money between accounts
void transferMoney(Account *acc) {
    int toAccNo;
    float amt;
    printf("Enter recipient account number: ");
    scanf("%d", &toAccNo);
    int toIndex = -1;
    for (int i = 0; i < userCount; i++) {
        if (users[i].accNo == toAccNo) {
            toIndex = i;
            break;
        }
    }

    if (toIndex == -1) {
        printf("Recipient account not found.\n");
        return;
    }

    printf("Enter amount to transfer: ₹");
    scanf("%f", &amt);
    if (amt > 0 && amt <= acc->balance) {
        acc->balance -= amt;
        users[toIndex].balance += amt;
        printf("Transferred ₹%.2f to %s (Acc No: %d)\n", amt, users[toIndex].name, toAccNo);
    } else {
        printf("Invalid or insufficient amount.\n");
    }
}

// Logged-in menu
void accountMenu(Account *acc) {
    int choice;
    do {
        printf("\n===== ATM Menu for %s (Acc No: %d) =====\n", acc->name, acc->accNo);
        printf("1. Check Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Transfer\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: checkBalance(acc); break;
            case 2: depositMoney(acc); break;
            case 3: withdrawMoney(acc); break;
            case 4: transferMoney(acc); break;
            case 5: saveUsers(); printf("Logging out...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);
}

// User login
void login() {
    int accNo, pin;
    printf("Enter Account Number: ");
    scanf("%d", &accNo);
    printf("Enter PIN: ");
    scanf("%d", &pin);

    int index = findAccount(accNo, pin);
    if (index != -1) {
        accountMenu(&users[index]);
    } else {
        printf("Invalid credentials.\n");
    }
}

// Main menu
int main() {
    int choice;
    loadUsers();
    do {
        printf("\n====== Welcome to Advanced ATM ======\n");
        printf("1. Login\n");
        printf("2. Create Account\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: login(); break;
            case 2: createAccount(); break;
            case 3: saveUsers(); printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);

    return 0;
}
