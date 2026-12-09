/*
 * Question (Scenario 04 - Super Market):
 * Some payment counters at a super market are out of order. Write a program
 * that displays options, takes the customer's choice and tells them which
 * counter to go to:
 *   'P' -> pay by cash         -> go to counter 01, 02 or 05
 *   'D' -> pay by debit card   -> go to counter 03 or 04
 *   'C' -> pay by credit card  -> go to counter 03 or 04
 *   'R' -> return goods        -> go to counter 06 or 07
 */

#include <stdio.h>

int main()
{
    char payment_method;

    printf("Select your payment method:\n");
    printf("Enter 'P' if you have to pay by cash.\n");
    printf("Enter 'D' if you have to use debit card.\n");
    printf("Enter 'C' if you have to use credit card.\n");
    printf("Enter 'R' if you want to return your goods.\n");
    printf("Your choice: ");
    scanf(" %c", &payment_method);

    if (payment_method == 'P' || payment_method == 'p')
        printf("Go to counter 1, 2 or 5\n");
    else if (payment_method == 'D' || payment_method == 'd' ||
             payment_method == 'C' || payment_method == 'c')
        printf("Go to counter 3 or 4\n");
    else if (payment_method == 'R' || payment_method == 'r')
        printf("Go to counter 6 or 7\n");
    else
        printf("Invalid Method.\n");

    return 0;
}
