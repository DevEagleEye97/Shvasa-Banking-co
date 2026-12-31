/**
 * ============================================================================
 * SHVASA BANK - VIRTUAL ATM BANKING SYSTEM (C PROGRAM)
 * Educational Simulation demonstrating Beginner/Intermediate C Concepts
 * ============================================================================
 *
 * Concepts Demonstrated:
 * 1. Variables & Data Types (int, char arrays)
 * 2. Standard Input/Output (printf, scanf, snprintf)
 * 3. Conditional Decision Making (if, else if, else)
 * 4. Control Flow (switch case, while loops, for loops)
 * 5. Arithmetic & Relational Operators (==, !=, >, <=, -, +, %)
 * 6. Arrays & Formatted Table Output (Mini-Statement)
 * 7. Buffer-Safe Input Validation & Menu-Driven Architecture
 *
 * Note: This is an educational demo program simulating ATM decision-making logic.
 * Default Demo PIN: 1234
 * Starting Balance: 10,000 INR
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>

#define MAX_HISTORY 5

// Flush remaining characters from stdin after invalid input
void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard */
    }
}

// Record a transaction in the session mini-statement (keeps the latest 5)
void record_transaction(int history_amounts[], char history_types[][16],
                        int *transaction_count, const char *type, int amount)
{
    if (*transaction_count < MAX_HISTORY)
    {
        history_amounts[*transaction_count] = amount;
        snprintf(history_types[*transaction_count], 16, "%s", type);
        (*transaction_count)++;
    }
    else
    {
        for (int i = 0; i < MAX_HISTORY - 1; i++)
        {
            history_amounts[i] = history_amounts[i + 1];
            memcpy(history_types[i], history_types[i + 1], 16);
        }
        history_amounts[MAX_HISTORY - 1] = amount;
        snprintf(history_types[MAX_HISTORY - 1], 16, "%s", type);
    }
}

int main(void)
{
    // -------------------------------------------------------------
    // 1. VARIABLE DECLARATION & INITIALIZATION
    // -------------------------------------------------------------
    int actual_pin = 1234;       // Pre-configured demo PIN
    int entered_pin = 0;         // User inputted PIN
    int balance = 10000;         // Starting educational account balance (INR)
    int choice = 0;              // User menu choice
    int withdraw_amount = 0;     // Amount requested for cash withdrawal
    int deposit_amount = 0;      // Amount requested for cash deposit
    int attempts = 0;            // Failed attempt counter
    int is_authenticated = 0;    // Flag (0 = No, 1 = Yes)

    // Session Mini-Statement (Array-based Transaction History)
    int history_amounts[MAX_HISTORY] = {0};
    char history_types[MAX_HISTORY][16] = {""};
    int transaction_count = 0;

    printf("\n========================================================\n");
    printf("           SHVASA BANK - VIRTUAL ATM\n");
    printf("          Educational Simulation (C Programming)\n");
    printf("========================================================\n");
    printf("Demo Credentials: PIN = 1234 | Starting Balance = Rs 10000\n\n");

    // -------------------------------------------------------------
    // 2. PIN AUTHENTICATION LOOP (Max 3 Attempts)
    // -------------------------------------------------------------
    while (attempts < 3)
    {
        printf("Please insert card and enter your 4-digit PIN: ");
        if (scanf("%d", &entered_pin) != 1)
        {
            printf("\n[ERROR] Invalid input. Digits only.\n\n");
            clear_input_buffer();
            continue;
        }

        // Comparison Operator: ==
        if (entered_pin == actual_pin)
        {
            is_authenticated = 1;
            printf("\n>>> Authentication Successful! Welcome, Demo User.\n");
            break;
        }
        else
        {
            attempts = attempts + 1;
            int remaining = 3 - attempts;
            printf("[ACCESS DENIED] Incorrect PIN.\n");
            if (remaining > 0)
            {
                printf("Attempts remaining: %d. Please try again.\n\n", remaining);
            }
            else
            {
                printf("\n[ALERT] 3 incorrect attempts made.\n");
                printf("[ALERT] Demo Account Temporarily Locked for Security.\n");
            }
        }
    }

    // If authentication failed after 3 tries, terminate program
    if (is_authenticated == 0)
    {
        printf("\nPlease contact branch support. Thank you for visiting Shvasa.\n");
        return 0;
    }

    // -------------------------------------------------------------
    // 3. MAIN ATM INTERACTIVE MENU LOOP
    // -------------------------------------------------------------
    while (choice != 6)
    {
        printf("\n--------------------------------------------------------\n");
        printf("                   ATM MAIN MENU\n");
        printf("--------------------------------------------------------\n");
        printf("  1. Check Account Balance\n");
        printf("  2. Deposit Cash\n");
        printf("  3. Withdraw Money (Cash)\n");
        printf("  4. Mini-Statement / Recent Activity\n");
        printf("  5. Change Security PIN\n");
        printf("  6. Eject Card / Exit\n");
        printf("--------------------------------------------------------\n");
        printf("Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\n[ERROR] Invalid input. Please enter numeric digits (1-6).\n");
            clear_input_buffer();
            continue;
        }

        // ---------------------------------------------------------
        // 4. DECISION MAKING LOGIC (switch - case)
        // ---------------------------------------------------------
        switch (choice)
        {
            case 1:
                // Option 1: Balance Inquiry
                printf("\n>>> [ACCOUNT BALANCE INQUIRY]\n");
                printf("    Account Number   : XXXX XXXX 4521\n");
                printf("    Account Holder   : DEMO USER\n");
                printf("    Account Status   : ACTIVE (DEMO)\n");
                printf("    Available Balance: Rs %d\n", balance);
                break;

            case 2:
                // Option 2: Cash Deposit
                printf("\n>>> [CASH DEPOSIT]\n");
                printf("    Current Balance: Rs %d\n", balance);
                printf("    Enter deposit amount (Multiples of Rs 100): Rs ");

                if (scanf("%d", &deposit_amount) != 1)
                {
                    printf("\n    [ERROR] Invalid input. Please enter digits only.\n");
                    clear_input_buffer();
                    break;
                }

                if (deposit_amount <= 0)
                {
                    printf("\n    [ERROR] Invalid amount. Deposit must be greater than Rs 0.\n");
                }
                else if (deposit_amount % 100 != 0)
                {
                    printf("\n    [ERROR] Please insert notes in denominations of Rs 100, 200, or 500.\n");
                }
                else
                {
                    balance = balance + deposit_amount; // Arithmetic operator: +
                    record_transaction(history_amounts, history_types,
                                       &transaction_count, "DEPOSIT (+)", deposit_amount);
                    printf("\n    [SUCCESS] Cash accepted by validator.\n");
                    printf("    Deposited Amount : Rs %d\n", deposit_amount);
                    printf("    Updated Balance  : Rs %d\n", balance);
                }
                break;

            case 3:
                // Option 3: Cash Withdrawal
                printf("\n>>> [CASH WITHDRAWAL]\n");
                printf("    Available Balance: Rs %d\n", balance);
                printf("    Enter withdrawal amount (Multiples of Rs 100): Rs ");

                if (scanf("%d", &withdraw_amount) != 1)
                {
                    printf("\n    [ERROR] Invalid input. Please enter digits only.\n");
                    clear_input_buffer();
                    break;
                }

                // Validation Condition 1: Must be greater than 0
                if (withdraw_amount <= 0)
                {
                    printf("\n    [ERROR] Invalid amount entered. Must be greater than 0.\n");
                }
                // Validation Condition 2: ATM denomination check (Multiples of 100)
                else if (withdraw_amount % 100 != 0)
                {
                    printf("\n    [ERROR] Please enter amount in multiples of Rs 100, 200, 500, or 2000.\n");
                }
                // Validation Condition 3: Check for sufficient balance
                else if (withdraw_amount > balance)
                {
                    printf("\n    [DECLINED] Insufficient Balance! Available: Rs %d\n", balance);
                }
                // Condition 4: Successful transaction
                else
                {
                    // Arithmetic Operator: balance - withdraw_amount
                    balance = balance - withdraw_amount;
                    record_transaction(history_amounts, history_types,
                                       &transaction_count, "WITHDRAW (-)", withdraw_amount);
                    printf("\n    [SUCCESS] Processing transaction...\n");
                    printf("    [SUCCESS] Counting cash notes...\n");
                    printf("    =========================================\n");
                    printf("    PLEASE COLLECT YOUR CASH: Rs %d\n", withdraw_amount);
                    printf("    Updated Remaining Balance: Rs %d\n", balance);
                    printf("    =========================================\n");
                }
                break;

            case 4:
                // Option 4: Mini-Statement / Recent Activity
                printf("\n>>> [MINI-STATEMENT / RECENT ACTIVITY]\n");
                printf("--------------------------------------------------\n");
                printf("  Txn No. | Type          | Amount       | Status\n");
                printf("--------------------------------------------------\n");
                if (transaction_count == 0)
                {
                    printf("  No transactions performed in this session.\n");
                }
                else
                {
                    for (int i = 0; i < transaction_count; i++)
                    {
                        printf("  #%02d     | %-13s | Rs %-9d | SUCCESS\n",
                               i + 1, history_types[i], history_amounts[i]);
                    }
                }
                printf("--------------------------------------------------\n");
                printf("  Current Available Ledger Balance: Rs %d\n", balance);
                break;

            case 5:
            {
                // Option 5: Security PIN Change
                int old_pin = 0, new_pin_1 = 0, new_pin_2 = 0;
                printf("\n>>> [SECURITY: PIN CHANGE]\n");
                printf("    Enter current PIN: ");
                if (scanf("%d", &old_pin) != 1 || old_pin != actual_pin)
                {
                    printf("    [DENIED] Current PIN verification failed.\n");
                    clear_input_buffer();
                    break;
                }

                printf("    Enter new 4-digit PIN: ");
                if (scanf("%d", &new_pin_1) != 1)
                {
                    printf("    [ERROR] Invalid input. Digits only.\n");
                    clear_input_buffer();
                    break;
                }

                printf("    Re-enter new 4-digit PIN: ");
                if (scanf("%d", &new_pin_2) != 1)
                {
                    printf("    [ERROR] Invalid input. Digits only.\n");
                    clear_input_buffer();
                    break;
                }

                if (new_pin_1 >= 1000 && new_pin_1 <= 9999 && new_pin_1 == new_pin_2)
                {
                    actual_pin = new_pin_1;
                    printf("    [SUCCESS] PIN updated successfully! Use your new PIN next time.\n");
                }
                else
                {
                    printf("    [ERROR] PINs do not match or not a valid 4-digit number (1000-9999).\n");
                }
                break;
            }

            case 6:
                // Option 6: Exit
                printf("\n========================================================\n");
                printf("  PLEASE COLLECT YOUR CARD. THANK YOU FOR VISITING!\n");
                printf("========================================================\n\n");
                break;

            default:
                // Catch-all for invalid selections
                printf("\n[ERROR] Invalid choice selected. Please choose between 1 and 6.\n");
                break;
        }
    }

    return 0;
}
