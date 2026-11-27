#include<stdio.h>

int main(){
	char payment_method;
	printf("Select your payment method: ");
	printf("Enter 'P' if you have to pay by cash.\n");
	printf("Enter 'D' if you have to use debit card.\n");
	printf("Enter 'C' if you have to use credit card.\n");
	printf("Enter 'R' if you want to return your good.\n");
	scanf(" %c", &payment_method);
	
	if(payment_method=='P')
	  printf("Go to counter 1,2 or 5");
	else if(payment_method=='D' || payment_method=='C')
	  printf("Go to counter 3 or 4");
	else if(payment_method=='R')
	  printf("Go to counter 6 or 7");
	else
	  printf("Invalid Method.");      
	  
	 return 0; 
}
