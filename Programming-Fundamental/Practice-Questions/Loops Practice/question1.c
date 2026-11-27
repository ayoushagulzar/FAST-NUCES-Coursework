#include<stdio.h>

int main(){
    int initialValue;
    int endValue;
    printf("Enter initial value: ");
    scanf("%d",&initialValue);
    printf("Enter ending value: ");
    scanf("%d",&endValue);
    for (int i = initialValue; i < endValue; i++)
    {
       printf("%d ",i);
    }
    
    return 0;
}