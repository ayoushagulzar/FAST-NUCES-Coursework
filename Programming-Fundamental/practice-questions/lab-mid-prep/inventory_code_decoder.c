/*
 * Question (Inventory Code Decoder):
 * Take a 6-digit inventory code and decode each digit.
 *   Digits 1, 2, 3 -> stock level of Item 1, 2, 3:
 *     0 -> fully stocked
 *     1 -> low in stock, restocking required
 *     2 -> out of stock, urgent restocking needed
 *     7 -> restricted, access requires manager approval
 *     otherwise -> no change
 *   Digit 4 -> if prime, Item 1 is hazardous material, otherwise not.
 *   Digit 5 -> if divisible by 4, Item 2 requires temperature-controlled
 *              storage, otherwise it does not.
 *   Digit 6 -> if odd, Item 3 is imported, otherwise made locally.
 */

#include<stdio.h>

int main(){

	int code , j;
	int d1 , d2 ,d3 , d4 , d5 , d6;
	int isPrime = 1;

	printf("Enter a 6-digit number: ");
	scanf("%d", &code);

	if (code < 0 || code > 999999){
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
	
     // ---------------------
    // Process Stock Levels (Digits 1, 2, 3)
    // ---------------------
    
    //Item 1
    printf("Digit %d: ", d1);
             if (d1 == 0)  printf("Item 1 is fully stocked.\n");
        else if (d1 == 1)  printf("Item 1 is low in stock, restocking required.\n");
        else if (d1 == 2)  printf("Item 1 is out of stock, urgent restocking needed.\n");
        else if (d1 == 7)  printf("Item 1 is restricted , access requires manager approval.\n");
        else printf("Item 1 No change\n");
        
    //Item 2    
    printf("Digit %d: ", d2);
             if (d2 == 0)  printf("Item 2 is fully stocked.\n");
        else if (d2 == 1)  printf("Item 2 is low in stock, restocking required.\n");
        else if (d2 == 2)  printf("Item 2 is out of stock, urgent restocking needed.\n");
        else if (d2 == 7)  printf("Item 2 is restricted , access requires manager approval.\n"); 
        else printf("Item 2 No change\n");
		
	//Item 3	  
    printf("Digit %d: ", d3);
             if (d3 == 0)  printf("Item 3 is fully stocked.\n");
        else if (d3 == 1)  printf("Item 3 is low in stock, restocking required.\n");
        else if (d3 == 2)  printf("Item 3 is out of stock, urgent restocking needed.\n");
        else if (d3 == 7)  printf("Item 3 is restricted , access requires manager approval.\n"); 
        else printf("Item 3 No change\n");  
		
	// ---------------------
    // Process Security Conditions (Digits 4, 5, 6)
    // ---------------------	 
	
	// Check if Digit 4 is Prime	
	printf("Digit %d: ", d4);
	if (d4 < 2){
		isPrime = 0;
	}
	else{
		for ( j = 2 ; j <= (d4 / 2) ; j++){
		if (d4 % j == 0){
			isPrime = 0;
			break;
		}	
	     	}
	}
	if (isPrime){
		printf ("Item 1 is Hazardous material.\n");
	}
	else{
		printf ("Item 1 is not Hazardous material.\n");
	}
	 
	// Digit 5: Temp Controlled Storage
	// Digit 5: Temperature-controlled storage
	printf("Digit %d: ", d5);
	if (d5 % 4 == 0)
		printf("Item 2 requires temperature-controlled storage.\n");
	else
		printf("Item 2 does not require temperature-controlled storage.\n");

	 // Digit 6: Imported or Local
	printf("Digit %d: ", d6);
	if (d6 % 2 != 0)
		printf("Item 3 is imported.\n");
	else 
		printf("Item 3 is made locally.\n");
	

	return 0; 
	}


