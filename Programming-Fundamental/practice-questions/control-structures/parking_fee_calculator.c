/*
 * Question (Scenario 01 - Parking Fee):
 * Calculate the parking fee at a mall based on vehicle type and hours parked.
 *   Vehicle types:
 *     Car   -> $2 per hour
 *     Bike  -> $1 per hour
 *     Truck -> $3 per hour
 *   Discount:
 *     If parking duration > 5 hours -> 10% discount on the total fee.
 */

#include <stdio.h>

int main()
{
    char vehicle;
    int hours;
    float discount = 0, total_fee;
    int fee_per_hour = 0;
    int valid = 1;

    printf("Enter your vehicle type (C for Car, B for Bike, T for Truck): ");
    scanf(" %c", &vehicle);

    printf("How many hours did you park? ");
    scanf("%d", &hours);

    if (vehicle == 'C' || vehicle == 'c')
    {
        fee_per_hour = 2;
    }
    else if (vehicle == 'B' || vehicle == 'b')
    {
        fee_per_hour = 1;
    }
    else if (vehicle == 'T' || vehicle == 't')
    {
        fee_per_hour = 3;
    }
    else
    {
        printf("Invalid vehicle type entered.\n");
        valid = 0;
    }

    if (valid && hours < 0)
    {
        printf("Hours cannot be negative.\n");
        valid = 0;
    }

    if (valid)
    {
        if (hours > 5)
        {
            discount = 0.1 * (fee_per_hour * hours);
        }

        total_fee = (fee_per_hour * hours) - discount;
        printf("Your parking fee is: $%.2f\n", total_fee);
    }

    return 0;
}
