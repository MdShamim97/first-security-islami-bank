#include<stdio.h>
#include <string.h>
#include <stdbool.h>
#include "Auth.h"
#include "file_handle.h"


#define MAX_LEN 50



float savingsBalance      = 25000.0f;
float termDepositBalance  = 50000.0f;


float balance = 1000000.00;




void logo(){
    printf("\n===================================================\n");
    printf("   FIRST SECURITY ISLAMI BANK LIMITED (FSIBL)\n");
    printf("       Islamic Shariah Based Banking \n");
    printf("===================================================\n");

}

void waitForEnter(){
    printf("\nPress Enter to Continue.................");
    getchar();
}


int login() {
    char id[MAX_LEN], pin[MAX_LEN];
    printf("Login to FIRST SECURITY ISLAMI BANK....\n");
    printf("\nUser Name: ");
    scanf("%s", id);
    printf("PIN: ");
    scanf("%s", pin);

    if (check_credentials("user.csv", id, pin)) {
        puts("Login successful!\n");
        return 1;
    }
    printf("Invalid credentials.\n");
    exit(0);
}


void registerUser() {
    char id[MAX_LEN], pin[MAX_LEN];
    printf("\n--- Register New User ---\n");
    printf("Choose a username: ");
    scanf("%s", id);
    printf("Choose a PIN: ");
    scanf("%s", pin);

    append_row("user.csv", id, pin);
    printf("User %s registered successfully!\n", id);
}





void mainMenu() {
    int op;
    do {
        printf("\n================  FSIB MAIN MENU  ================\n");
        printf("1. Profile\n");
        printf("2. Accounts\n");
        printf("3. Transfer\n");
        printf("4. Bill Pay\n");
        printf("5. FirstCash\n");
        printf("6. Nagad\n");
        printf("7. Bkash\n");
        printf("8. NPSB Transfer\n");
        printf("9. Mobile TopUp\n");
        printf("10. QR Cash\n");
        printf("11. Money Request\n");
        printf("12. Exchange Rate\n");
        printf("13. Products\n");
        printf("14. Profit Calculator\n");
        printf("15. Biometric Registration\n");
        printf("16. Open App\n");
        printf("17. Zakat\n");
        printf("18. Salat Times\n");
        printf("19. Contacts\n");
        printf("20. Locations\n");
        printf("21. Exit\n");
        printf("Select option: ");
        scanf("%d", &op);

        switch (op) {
            case  1: showProfile();               break;
            case  2: showAccounts();              break;
            case  3: moneyTransfer();             break;
            case  4: billPay();                   break;
            case  5: firstCash();                 break;
            case  6: sendMobileMoney("Nagad");    break;
            case  7: sendMobileMoney("Bkash");    break;
            case  8: npsbTransfer();              break;
            case  9: mobileTopUp();               break;
            case 10: qrCash();                    break;
            case 11: requestMoney();              break;
            case 12: showExchangeRate();          break;
            case 13: showProducts();              break;
            case 14: profitCalculator();          break;
            case 15: biometricRegistration();     break;
            case 16: openApp();                   break;
            case 17: calculateZakat();            break;
            case 18: showSalatTimes();            break;
            case 19: showContacts();              break;
            case 20: showLocations();             break;
            case 21:
                printf("Thank you for using FSIB Console App!"); break;
            default: printf("\nUnknown option. Try again.");   break;
        }
    } while (op != 21);
}



void showProfile() {
    printf("\n  PROFILE");
    printf("\nName   : Maisa");
    printf("\nUserID : fsib123");
    printf("\nMobile : 01XXXXXXXXX");
}



void showAccounts() {
    printf("\nACCOUNTS");
    printf("1. Islamic Savings      : Tk %.2f\n", savingsBalance);
    printf("2. Mudaraba Term Deposit: Tk %.2f\n", termDepositBalance);
}

void moneyTransfer() {
    int path; float amt;
    printf("\nRANSFER");
    printf("1) Savings : TermDeposit");
    printf("2) Return");
    printf("Choose: ");
    scanf("%d", &path);
    if (path != 1)
        return;

    printf("Amount: ");
    scanf("%f", &amt);
    if (amt > 0 && amt <= savingsBalance) {
        savingsBalance     -= amt;
        termDepositBalance += amt;
        printf("Tk %.2f transferred.\n", amt);
    } else printf("Invalid amount.");
}

void billPay() {
    int type; float amt;
    printf("\nBILL PAY");
    printf("1) Electricity\n2) Water\n3) Gas\n4) Internet\n");
    printf("Bill type: \n");
    scanf("%d", &type);
    printf("Amount   : \n");
    scanf("%f", &amt);

    if (amt > 0 && amt <= savingsBalance) {
        savingsBalance -= amt;
        printf("Tk %.2f paid (type %d).\n", amt, type);
    } else printf("Invalid amount.");
}

void firstCash() {
    float amt;
    printf("\nFIRSTCASH (ATM style cash out)");
    printf("Amount: ");
    scanf("%f", &amt);
    if (amt > 0 && amt <= savingsBalance) {
        savingsBalance -= amt;
        printf("Cash out Tk %.2f completed.\n", amt);
    } else printf("Invalid amount.");
}

void sendMobileMoney(const char *wallet) {
    char num[MAX_LEN];
    float amt;
    printf("\n%s TRANSFER\n", wallet);
    printf("%s number: ", wallet);
    scanf("%s", num);
    printf("Amount      : ");
    scanf("%f", &amt);

    if (amt > 0 && amt <= savingsBalance) {
        savingsBalance -= amt;
        printf("Tk %.2f sent to %s (%s).\n", amt, wallet, num);
    } else printf("Invalid amount.");
}

void npsbTransfer() {
    char bank[MAX_LEN]; float amt;
    printf("\nNPSB INTER BANK TRANSFER");
    printf("Bank name: ");
    scanf("%s", bank);
    printf("Amount   : ");
    scanf("%f", &amt);

    if (amt > 0 && amt <= savingsBalance) {
        savingsBalance -= amt;
        printf("Tk %.2f sent to %s via NPSB.\n", amt, bank);
    } else printf("Invalid amount.");
}

void mobileTopUp() {
    char phone[MAX_LEN];
    float amt;
    printf("\nMOBILE TOP UP");
    printf("Phone : ");
    scanf("%s", phone);
    printf("Amount: ");
    scanf("%f", &amt);

    if (amt > 0 && amt <= savingsBalance) {
        savingsBalance -= amt;
        printf("Tk %.2f recharged to %s.\n", amt, phone);
    } else printf("Invalid amount.");
}

void qrCash() {
    float amt = 100.0f;
    printf("\nQR CASH");
    if (amt <= savingsBalance) {
        savingsBalance -= amt;
        printf("\nQR payment Tk %.2f completed.\n", amt);
    } else printf("Insufficient balance.");
}

void requestMoney() {
    char friendName[MAX_LEN];
    float amt;
    puts("\nMONEY REQUEST");
    printf("\nFrom (name): ");
    scanf("%s", friendName);
    printf("\nAmount    : ");
    scanf("%f", &amt);
    printf("\nRequest of Tk %.2f sent to %s.\n", amt, friendName);
}

void showExchangeRate() {
    puts("\nEXCHANGE RATES (today)");
    puts("\mUSD 1 = Tk 110.50");
    puts("\nEUR 1 = Tk 120.00");
    puts("\nSAR 1 = Tk  29.20");
}

void showProducts() {
    puts("\nBANK PRODUCTS");
    puts("\n- Islamic Credit Card");
    puts("\n- Mudaraba Deposit Scheme");
    puts("\n- SME / Entrepreneur Loans");
}

void profitCalculator() {
    float p,r,t;
    puts("\nPROFIT CALCULATOR");
    printf("\nPrincipal (Tk): ");
    scanf("%f",&p);
    printf("\nRate (%% p.a.) : ");
    scanf("%f",&r);
    printf("\nTime (years)  : ");
    scanf("%f",&t);
    printf("\nEstimated profit: Tk %.2f\n", (p*r*t)/100.0f);
}

void biometricRegistration() {
    puts("\nBIOMETRIC REGISTRATION");
    puts("\nScanning fingerprint…");
    puts("\nBiometric registered.");
}

void openApp() {
    puts("\nLaunching FSIB Mobile App.......");
}

void calculateZakat() {
    float wealth;
    puts("\nZAKAT CALCULATOR (2.5%)");
    printf("\nTotal zakatable wealth (Tk): ");
    scanf("%f",&wealth);
    printf("\nYour zakat: Tk %.2f\n", wealth * 0.025f);
}

void showSalatTimes() {
    puts("\nSALAT TIMES (Dhaka)");
    puts("\nFajr   4:10AM");
    puts("\nZuhr  12:30PM");
    puts("\nAsr    4:15PM");
    puts("\nMaghrib 6:40PM");
    puts("\nIsha   8:00PM");
}

void showContacts() {
    puts("\nCONTACTS");
    puts("\nHotline: 16259  |  Alt: 09612316259");
    puts("\nEmail  : support@fsiblbd.com");
}

void showLocations() {
    puts("\nBRANCH / ATM LOCATIONS");
    puts("\n- Motijheel, Dhaka");
    puts("\n- Agrabad, Chattogram");
    puts("\n- Rajshahi City Branch");
}

