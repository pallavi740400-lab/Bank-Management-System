#include <stdio.h>

struct Account
{
    int accNo;
    char name[50];
    float balance;
};

void createAccount()
{
    struct Account a;
    struct Account temp;

    FILE *fp = fopen("accounts.dat", "ab+");

    if (fp == NULL)
    {
        printf("File error!");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);

    rewind(fp);

    while (fread(&temp, sizeof(temp), 1, fp) == 1)
    {
        if (temp.accNo == a.accNo)
        {
            printf("Account already exists!");
            fclose(fp);
            return;
        }
    }

    printf("Enter Name (one word): ");
    scanf("%49s", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    if (a.balance < 0)
    {
        printf("Invalid balance!");
        fclose(fp);
        return;
    }

    fwrite(&a, sizeof(a), 1, fp);

    printf("Account Created Successfully!");

    fclose(fp);
}

void displayAccount()
{
    struct Account a;
    int no, found = 0;

    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL)
    {
        printf("No accounts found!");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &no);

    while (fread(&a, sizeof(a), 1, fp) == 1)
    {
        if (a.accNo == no)
        {
            printf("\nAccount Number: %d", a.accNo);
            printf("\nName: %s", a.name);
            printf("\nBalance: %.2f", a.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account not found!");

    fclose(fp);
}

void updateMoney(int choice)
{
    struct Account a;
    int no, found = 0;
    float amount;

    FILE *fp = fopen("accounts.dat", "rb+");

    if (fp == NULL)
    {
        printf("No accounts found!");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &no);

    while (fread(&a, sizeof(a), 1, fp) == 1)
    {
        if (a.accNo == no)
        {
            found = 1;

            printf("Enter Amount: ");
            scanf("%f", &amount);

            if (amount <= 0)
            {
                printf("Invalid amount!");
                break;
            }

            if (choice == 1)
            {
                a.balance = a.balance + amount;
                printf("Money Deposited Successfully!");
            }
            else
            {
                if (amount <= a.balance)
                {
                    a.balance = a.balance - amount;
                    printf("Money Withdrawn Successfully!");
                }
                else
                {
                    printf("Insufficient Balance!");
                    break;
                }
            }

            fseek(fp, -(long)sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            break;
        }
    }

    if (!found)
        printf("Account not found!");

    fclose(fp);
}

void checkBalance()
{
    struct Account a;
    int no, found = 0;

    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL)
    {
        printf("No accounts found!");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &no);

    while (fread(&a, sizeof(a), 1, fp) == 1)
    {
        if (a.accNo == no)
        {
            printf("Available Balance: %.2f", a.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account not found!");

    fclose(fp);
}

int main()
{
    int choice;

    do
    {
        printf("\n\n===== BANK MANAGEMENT SYSTEM =====");
        printf("\n1. Create Account");
        printf("\n2. Display Account");
        printf("\n3. Deposit Money");
        printf("\n4. Withdraw Money");
        printf("\n5. Check Balance");
        printf("\n6. Exit");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                displayAccount();
                break;

            case 3:
                updateMoney(1);
                break;
             case 4:
                updateMoney(2);
                break;
            case 5:
                checkBalance();
                break;
            case 6:
                printf("thankyou");
                break;
                default:
                printf("invalid choice");
        }
    }while(choice!=6);
      return 0;
}
