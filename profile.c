void showProfile(){
    printf("---------Profile------------\n");
    printf("Name: %s\n", currentUser);
    printf("Username: %s\n", username);
    printf("Phone: %s\n", phone);
    printf("Balance: %.2f BDT\n", balance);
    waitForEnter();

