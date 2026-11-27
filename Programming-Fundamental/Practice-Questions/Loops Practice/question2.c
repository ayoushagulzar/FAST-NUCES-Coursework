#include<stdio.h>

int main(){
    int initialValue;
    int endValue;
    printf("Enter initial value: ");
    scanf("%d",&initialValue);
    printf("Enter ending value: ");
    scanf("%d",&endValue);
    int i = initialValue;

    while(i<endValue)
    {
        if (i%2==0)
        {
            printf("%d ",i);
        }
        i++;
    }
    
    return 0;
}