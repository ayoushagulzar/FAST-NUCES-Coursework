#include <stdio.h>

int main() {
    char ch;
    int hours;
    float discount = 0, total_fee;
    int fee_per_hour = 0;
    int valid = 1;

    printf("Enter your vehicle type (C for Car, B for Bike, T for Truck): ");
    scanf(" %c", &ch); 

    printf("How many hours did you park? ");
    scanf("%d", &hours);

    if (ch == 'C' || ch == 'c') {
        fee_per_hour = 2;
    } else if (ch == 'B' || ch == 'b') {
        fee_per_hour = 1;
    } else if (ch == 'T' || ch == 't') {
        fee_per_hour = 3;
    } else {
        printf("Invalid vehicle type entered.\n");
        valid=0;
    }
if (valid){
    if (hours > 5) {
        discount = 0.1 * (fee_per_hour * hours);
    }

    total_fee = (fee_per_hour * hours) - discount;

    printf("Your parking fee is: %.2f\n", total_fee); }

    return 0;
}

