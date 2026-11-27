#include <stdio.h>
void func(char string[50], int number)
{
    for (int i = 0; i < number; i++)
    {
        printf("%s\n ", string);
    }
}
int main()
{
    char name[50];
    int number;
    printf("enter your name: ");
    scanf("%s", name);
    printf("How many times you want to repeat your name?");
    scanf("%d", &number);
    func(name, number);
    return 0;
}
