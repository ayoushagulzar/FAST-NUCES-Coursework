/*
 * Question:
 * Read a message (it may contain spaces) from the user and toggle the case of
 * every letter: lowercase letters become uppercase and uppercase letters
 * become lowercase, using ASCII arithmetic (no library functions).
 * Print the converted message.
 */

#include <stdio.h>

int main()
{
    char str[100] = "";
    int i = 0;

    printf("Enter a message: ");
    scanf("%99[^\n]", str); // Read a full line including spaces

    while (str[i] != '\0')
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = str[i] - ('a' - 'A'); // lowercase -> uppercase
        }
        else if (str[i] >= 'A' && str[i] <= 'Z')
        {
            str[i] = str[i] + ('a' - 'A'); // uppercase -> lowercase
        }
        i++;
    }

    printf("Converted message: %s\n", str);

    return 0;
}
