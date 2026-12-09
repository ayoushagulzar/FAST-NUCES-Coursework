/*
 * Question:
 * Write a menu-driven car rental program using functions.
 *   Menu: 1 -> Rent a car and calculate fare, 2 -> Exit.
 * Car types and rates:
 *   1. Economy  -> Rs. 10 per km
 *   2. Standard -> Rs. 15 per km
 *   3. Luxury   -> Rs. 25 per km
 * Discount on the base fare:
 *   distance > 200 km        -> 15%
 *   distance 101 - 200 km    -> 10%
 *   otherwise                -> no discount
 * Use separate functions for input, base fare, discount, total and output.
 */

#include <stdio.h>

int carType, distance, baseFare;
float discount, totalFare;

void RentCar_and_CalculateFare();

int main()
{
    int choice;
    do
    {
        printf("\nPress 1 to Rent a Car and Calculate Fare.\n");
        printf("Press 2 to exit.\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            RentCar_and_CalculateFare();
            break;
        case 2:
            printf("Exiting the system...\n");
            break;
        default:
            printf("Invalid choice! Please press 1 or 2.\n");
            break;
        }
    } while (choice != 2);

    return 0;
}

void input_func()
{
    printf("\n===== Car Types =====\n");
    printf("1. Economy\n2. Standard\n3. Luxury\n");
    printf("Enter your choice: ");
    scanf("%d", &carType);
    printf("Enter distance (in km): ");
    scanf("%d", &distance);
}

// Returns 1 if the car type and distance are valid, otherwise 0
int baseFareCalc_func()
{
    if (distance < 0)
    {
        printf("Distance cannot be negative!\n");
        return 0;
    }

    switch (carType)
    {
    case 1:
        baseFare = 10 * distance;
        break;
    case 2:
        baseFare = 15 * distance;
        break;
    case 3:
        baseFare = 25 * distance;
        break;
    default:
        printf("Invalid car type!\n");
        return 0;
    }
    return 1;
}

void discount_func()
{
    if (distance > 200)
        discount = 0.15 * baseFare;
    else if (distance > 100)
        discount = 0.10 * baseFare;
    else
        discount = 0;
}

float total_func()
{
    totalFare = baseFare - discount;
    return totalFare;
}

void output_func()
{
    printf("Base Fare = %d\n", baseFare);
    printf("Discount = %.2f\n", discount);
    printf("Total Fare after discount is %.2f\n", totalFare);
}

void RentCar_and_CalculateFare()
{
    input_func();
    if (baseFareCalc_func())
    {
        discount_func();
        total_func();
        output_func();
    }
}
