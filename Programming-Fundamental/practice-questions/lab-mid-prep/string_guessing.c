/*
 * Question (FAST-NUCES String Guessing):
 * The string "AC17D68DE" must be changed into "FAST-NUCES" one character at a
 * time, from left to right, without using arrays. In each turn print the
 * current string and ask the user for the ASCII value of the next correct
 * character. If the guess is correct, that character is replaced; if it is
 * wrong, print "Wrong Guessing!" and revert the whole string to the original.
 * When the full string is guessed, print "FAST-NUCES!" and then print a
 * pyramid of the final string (no arrays, no nested loops).
 */

#include <stdio.h>

int main() {
    // Original and target characters
    char c0 = 'A', c1 = 'C', c2 = '1', c3 = '7', c4 = 'D', c5 = '6', c6 = '8', c7 = 'D', c8 = 'E';
    char t0 = 'F', t1 = 'A', t2 = 'S', t3 = 'T', t4 = '-', t5 = 'N', t6 = 'U', t7 = 'C', t8 = 'E', t9 = 'S';
    
    int asciiInput, position = 0;

    while (1) {
        // Print current string state
        printf("String = ");
        if (position > 0) printf("%c", t0); else printf("%c", c0);
        if (position > 1) printf("%c", t1); else printf("%c", c1);
        if (position > 2) printf("%c", t2); else printf("%c", c2);
        if (position > 3) printf("%c", t3); else printf("%c", c3);
        if (position > 4) printf("%c", t4); else printf("%c", c4);
        if (position > 5) printf("%c", t5); else printf("%c", c5);
        if (position > 6) printf("%c", t6); else printf("%c", c6);
        if (position > 7) printf("%c", t7); else printf("%c", c7);
        if (position > 8) printf("%c", t8); else printf("%c", c8);
        if (position > 9) printf("%c", t9);
        printf("\n");

        printf("Enter number for the value to change = ");
        scanf("%d", &asciiInput);

        if (position == 0 && asciiInput == t0) {
            position++;
        }
        else if (position == 1 && asciiInput == t1) {
            position++;
        }
        else if (position == 2 && asciiInput == t2) {
            position++;
        }
        else if (position == 3 && asciiInput == t3) {
            position++;
        }
        else if (position == 4 && asciiInput == t4) {
            position++;
        }
        else if (position == 5 && asciiInput == t5) {
            position++;
        }
        else if (position == 6 && asciiInput == t6) {
            position++;
        }
        else if (position == 7 && asciiInput == t7) {
            position++;
        }
        else if (position == 8 && asciiInput == t8) {
            position++;
        }
        else if (position == 9 && asciiInput == t9) {
            position++;
            break; // All characters guessed correctly
        }
        else {
            printf("Wrong Guessing! Reverting string back.\n");
            position = 0;
        }
    }

    // After full success, print final message
    printf("\nFinal String = FAST-NUCES!\n\n");

    // Print pyramid pattern (no arrays, no nested loops)
    char ch0 = 'F', ch1 = 'A', ch2 = 'S', ch3 = 'T', ch4 = '-', ch5 = 'N', ch6 = 'U', ch7 = 'C', ch8 = 'E', ch9 = 'S', ex = '!';

    int i;

    for (i = 1; i <= 6; i++) {
        // Print leading spaces without nested loops
             if (i == 1) printf("     ");
        else if (i == 2) printf("    ");
        else if (i == 3) printf("   ");
        else if (i == 4) printf("  ");
        else if (i == 5) printf(" ");
        // row 6 has no leading spaces

        // Print characters based on line number
        if (i >= 1) printf("%c", ch0);
        if (i >= 2) printf("%c", ch1);
        if (i >= 3) printf("%c", ch2);
        if (i >= 4) printf("%c", ch3);
        if (i >= 4) printf("%c", ch4);
        if (i >= 5) printf("%c", ch5);
        if (i >= 5) printf("%c", ch6);
        if (i >= 6) printf("%c", ch7);
        if (i >= 6) printf("%c", ch8);
        if (i >= 6) printf("%c", ch9);
        if (i == 6) printf("%c", ex);

        printf("\n");
    }

    return 0;
}

