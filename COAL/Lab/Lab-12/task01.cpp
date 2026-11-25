//Write a program in C++, which takes input from user and contains a procedure in assembly named
//ThreeProd that displays the product of three numeric parameters passed in a function argument.

#include <iostream>
using namespace std;

int ThreeProd(int a, int b, int c) {
    int result = 0;
    __asm {
        mov eax, a
        imul eax, b
        imul eax, c
        mov result, eax
    }
    return result;
}

int main() {
    int x, y, z;
    cout << "Enter three numbers: ";
    cin >> x >> y >> z;

    int prod = ThreeProd(x, y, z);
    cout << "Product = " << prod << endl;

    return 0;
}