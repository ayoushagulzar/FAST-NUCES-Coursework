/*
 * Question (Access Code Decoder):
 * Take a 6-digit access code from the user and decode it digit by digit.
 *   Digits 1-3 (starting from the MSB), read together as one number:
 *     008 -> No access (access denied)          (binary 000001000)
 *     084 -> Read-only access (User)            (binary 001010100)
 *     255 -> Read and Write access (User)       (binary 011111111)
 *     385 -> Full access (Administrator)        (binary 110000001)
 *     otherwise -> Unknown Access Code
 *   Digit 4: even -> access restricted from 9AM to 5PM,
 *            odd  -> no access time restriction
 *   Digit 5: odd and divisible by 7 -> access to system resource granted,
 *            odd otherwise          -> user access granted,
 *            even                   -> denied access
 *   Digit 6: 1 -> hardware failure detected, otherwise -> system normal
 * Use the ternary operator for digits 4, 5 and 6.
 */

#include <stdio.h>

int main()
{
    int code;
    int d1, d2, d3, d4, d5, d6;
    int first3digits;

    // Access types (from binary)
    int NO_ACCESS = 8;     // 000001000
    int READ_ONLY = 84;    // 001010100
    int READ_WRITE = 255;  // 011111111
    int FULL_ACCESS = 385; // 110000001

    // Input
    printf("Enter a 6-digit number: ");
    scanf("%d", &code);

    if (code < 0 || code > 999999)
    {
        printf("Invalid code! Please enter at most 6 digits.\n");
        return 1;
    }

    // Extract digits
    d1 = code / 100000;
    d2 = (code / 10000) % 10;
    d3 = (code / 1000) % 10;
    d4 = (code / 100) % 10;
    d5 = (code / 10) % 10;
    d6 = code % 10;

    // Combine first 3 digits
    first3digits = d1 * 100 + d2 * 10 + d3;

    // Access check
    printf("Digit %d%d%d (Starting From MSB): ", d1, d2, d3);
    if (first3digits == NO_ACCESS)
    {
        printf("No access (access denied).\n");
    }
    else if (first3digits == READ_ONLY)
    {
        printf("Read-only access (User).\n");
    }
    else if (first3digits == READ_WRITE)
    {
        printf("Read and Write access (User).\n");
    }
    else if (first3digits == FULL_ACCESS)
    {
        printf("Full access (Administrator).\n");
    }
    else
    {
        printf("Unknown Access Code\n");
    }

    // Digit 4 check (ternary)
    printf("Digit 4: ");
    (d4 % 2 == 0) ? printf("Access restricted from 9AM to 5PM\n") : printf("No access time restriction\n");

    // Digit 5 check (ternary nested)
    printf("Digit 5: ");
    (d5 % 2 != 0) ? ((d5 % 7 == 0) ? printf("Access to system resource granted\n") : printf("User Access granted\n")) : printf("Denied Access\n");

    // Digit 6 check (ternary)
    printf("Digit 6: ");
    (d6 == 1) ? printf("Hardware Failure Detected\n") : printf("System Normal\n");

    return 0;
}
