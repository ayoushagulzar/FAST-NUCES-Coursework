 #include<stdio.h>
 
 int main(){
 	int distance, time, speed, gear;
 	printf("Enter distance covered (in meters): ");
 	scanf("%d", &distance);
 	printf("Enter time(in seconds): ");
 	scanf("%d", &time);
 	
 	if (time!=0){
 	speed = distance/time;
 	printf("Enter gear (0-4): ");
 	scanf("%d", &gear);
 	
 	switch(gear){
 		case 0: {
		        if (speed<10)
 					printf("Static Speed.");
 				else 
 					printf("Dangerous speed on reverse gear");
 					break;}
 		case 1:  {
				if (speed>=10 && speed<=40)
 					printf("Normal speed...OK");
 				else if (speed>=41)
 					printf("Normal speed...please put next gear");
 					break;}			
	    case 2: {
				if (speed>=41 && speed<=65)
 					printf("Average Speed...OK");
 				else if (speed>=66)
 					printf("Average speed...please put next gear");
 					break;}
	   case 3:  {
	   			if (speed>=66 && speed<=90)
 					printf("High Speed...OK");
 				else if (speed>=91)
 					printf("High speed...please be careful.");
 					break;}
		case 4:	printf("This car does not have 4th gear.");
					break;
		default:printf("Out of range."); 			
		}
 }
	 else {
    printf("Time must be greater than zero.");
	}

 	return 0;
 }
