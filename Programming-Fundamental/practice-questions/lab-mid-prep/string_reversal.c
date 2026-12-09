/*
 * Question (HELLO-WORLD String Reversal):
 * The string "HELLO-WORLD" must be changed into its reverse "DLROW-OLLEH" one
 * character at a time, from left to right, without using arrays. In each turn
 * print the current string and ask the user for the ASCII value of the next
 * correct character. If the guess is correct, that character is replaced; if
 * it is wrong, print a message and revert the whole string to the original.
 * When the full string is reversed, print the final string.
 */

#include <stdio.h>

int main()
{
    // original characters
    char c0 = 'H', c1 = 'E', c2 = 'L', c3 = 'L', c4 = 'O', c5 = '-', c6 = 'W', c7 = 'O', c8 = 'R', c9 = 'L', c10 = 'D';
    // target characters
    char t0 = 'D', t1 = 'L', t2 = 'R', t3 = 'O', t4 = 'W', t5 = '-', t6 = 'O', t7 = 'L', t8 = 'L', t9 = 'E', t10 = 'H';
    int position = 0, asciiValue;

    while (position <= 10)
    {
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
        if (position > 9) printf("%c", t9); else printf("%c", c9);
        printf("%c", c10); // last character changes only when the game is won
        printf("\n");

        printf("Enter the ASCII value of the next character: ");
        scanf("%d", &asciiValue);

        if      (position == 0  && asciiValue == t0)  position++;
        else if (position == 1  && asciiValue == t1)  position++;
        else if (position == 2  && asciiValue == t2)  position++;
        else if (position == 3  && asciiValue == t3)  position++;
        else if (position == 4  && asciiValue == t4)  position++;
        else if (position == 5  && asciiValue == t5)  position++;
        else if (position == 6  && asciiValue == t6)  position++;
        else if (position == 7  && asciiValue == t7)  position++;
        else if (position == 8  && asciiValue == t8)  position++;
        else if (position == 9  && asciiValue == t9)  position++;
        else if (position == 10 && asciiValue == t10) position++; // loop ends
        else
        {
            printf("Wrong guess. Reverting back to original string.\n");
            position = 0;
        }
    }

    printf("\nFinal String = DLROW-OLLEH\n");
    return 0;
}
