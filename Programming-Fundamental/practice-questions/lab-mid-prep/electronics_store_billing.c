/*
 * Question (Electronics Store Billing):
 * Take the price of an item, its quantity and its item code as input:
 *   'S' Smartphones, 'R' Refrigerator, 'T' Television,
 *   'C' Cameras, 'P' Projectors, 's' Speakers
 * Smartphones get a 12% discount on the subtotal (price x quantity).
 * If the quantity is not positive, print "Invalid Quantity!".
 * Otherwise print the total price after discount.
 */

#include <stdio.h>

int main()
{
    int quantity;
    float itemPrice, discount = 0.0, subtotal, total;
    char itemName;

    printf("Enter the price of the item: ");
    scanf("%f", &itemPrice);
    printf("Enter the quantity of the item: ");
    scanf("%d", &quantity);

    printf("\nItem names:\n");
    printf("'S' for Smartphones\n");
    printf("'R' for Refrigerator\n");
    printf("'T' for Television\n");
    printf("'C' for Cameras\n");
    printf("'P' for Projectors\n");
    printf("'s' for Speakers\n");

    printf("\nEnter item name: ");
    scanf(" %c", &itemName);

    if (itemName != 'S' && itemName != 'R' && itemName != 'T' &&
        itemName != 'C' && itemName != 'P' && itemName != 's')
    {
        printf("Invalid item!\n");
    }
    else if (quantity <= 0)
    {
        printf("Invalid Quantity!\n");
    }
    else if (itemPrice < 0)
    {
        printf("Invalid Price!\n");
    }
    else
    {
        subtotal = itemPrice * quantity;
        if (itemName == 'S')
        {
            discount = subtotal * 0.12;
        }
        total = subtotal - discount;
        printf("Your total price is %.2f\n", total);
    }

    return 0;
}
