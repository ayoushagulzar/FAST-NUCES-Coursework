//Write a program in C++ / C, which takes input from user and contains a procedure in assembly named
//GCD(Greatest common divisor) which calculates their GCD.

#include <iostream>
using namespace std;

int GCD(int a, int b)
{
    __asm
    {
        mov eax, a
        mov ebx, b

        L1 :
        cmp ebx, 0
            je L2

            xor edx, edx
            div ebx

            mov eax, ebx
            mov ebx, edx

            jmp L1

            L2 :
    }
}

int main()
{
    int a, b;

    cout << "Enter two numbers: ";
    cin >> a >> b;

    cout << "GCD = " << GCD(a, b);

    return 0;
}