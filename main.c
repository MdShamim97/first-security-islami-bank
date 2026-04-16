#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_handle.h"

//extern int login();




int main() {
    logo();
    waitForEnter();
    int choice;
    printf("\n1. Login\n2. Register\nChoose option: ");
    scanf("%d", &choice);

    if (choice == 2) {
        registerUser();
    }

    if (login()) {
        append_row("user.csv", "CodeVision", "1234");
        mainMenu();
    }

    mainMenu();
    showProfile();
    showAccounts();
    moneyTransfer();
    billPay();
    firstCash();
    sendMobileMoney();
    npsbTransfer();
    mobileTopUp();
    qrCash();
    requestMoney();
    showExchangeRate();
    showProducts();
    profitCalculator();
    biometricRegistration();
    openApp();
    calculateZakat();
    showSalatTimes();
    showContacts();
    showLocations();



    return 0;
}
