#include <stdio.h>

void RentCar_and_CalculateFare();

int main()
{
    int choice;
    do
    {
        printf("Press 1 for Rent a Car and Calculate Fare.\n");
        printf("Press 2 for exit.\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            RentCar_and_CalculateFare();
            break;
        case 2:
            printf("Exiting the system...");
            return 0;
        default:
            printf("Invalid choice! please press 1 or 2");
            break;
        }
    } while (1);

    return 0;
}
int carType, distance, baseFare;
float discount, totalfare;
void input_func()
{
    printf("\n=====Car Types=====\n");
    printf("1.Economy\n2.Standard\n3.Luxury");
    printf("\nEnter your choice: ");
    scanf("%d", &carType);
    printf("\nEnter distance (in kms): ");
    scanf("%d", &distance);
}
void baseFareCalc_func()
{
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
        printf("Invalid Car type!");
        break;
    }
    // printf("Base Fare = %d\n", baseFare);
}
void discount_func()
{
    if (distance > 200)
    {
        discount = 0.15 * baseFare;
    }
    else if (distance > 100 && distance <= 200)
    {
        discount = 0.10 * baseFare;
    }
    else
    {
        discount = 0 * baseFare;
    }
    // printf("discount = %.2f\n", discount);
}
float total_func()
{
    totalfare = baseFare - discount;
    return totalfare;
}
void processing_func()
{
    baseFareCalc_func();
    discount_func();
    total_func();
}
void output_func()
{
    printf("Total Fare after discount is %.2f\n", totalfare);
}
void RentCar_and_CalculateFare()
{
    input_func();
    processing_func();
    output_func();
}