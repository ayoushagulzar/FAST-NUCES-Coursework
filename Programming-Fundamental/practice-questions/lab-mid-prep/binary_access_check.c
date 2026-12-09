/*
 * Question (Binary Access Check using Bitwise Operators):
 * A roll number is stored in binary (0b101). Using bitwise AND (&) against the
 * permission masks below, print the access level of the roll number:
 *   0b111 -> Full Access     (all bits set)
 *   0b100 -> Execute Access  (X bit)
 *   0b010 -> Write Access    (W bit)
 *   0b001 -> Read Access     (R bit)
 *   none  -> No Access
 * Check the masks in the order above and print the first one that matches.
 */

#include <stdio.h>

int main()
{
    // Binary literals (0b...) are supported by GCC and Clang
    int roll_number = 0b101; // binary 101
    int full_access = 0b111; // R + W + X
    int read_only   = 0b001; // R
    int write_only  = 0b010; // W
    int exec_only   = 0b100; // X

    printf("Roll Number (binary): 0b101\n");

    if ((roll_number & full_access) == full_access)
    {
        printf("Full Access\n");
    }
    else if ((roll_number & exec_only) == exec_only)
    {
        printf("Execute Access\n");
    }
    else if ((roll_number & write_only) == write_only)
    {
        printf("Write Access\n");
    }
    else if ((roll_number & read_only) == read_only)
    {
        printf("Read Access\n");
    }
    else
    {
        printf("No Access\n");
    }

    return 0;
}
