 #include<stdio.h>
 
 int main(){
 	int distance, time, speed;
 	printf("Enter distance covered (in meters): ");
 	scanf("%d", &distance);
 	printf("Enter time (in seconds): ");
 	scanf("%d", &time);
 	if (time!=0){
 	speed = distance/time;
 	
 	if (speed<10){
 		printf("Static Speed.");
	 }
	else if (speed>=10 && speed<=40){
 		printf("Low Speed.");
	 }
	else if (speed>=41 && speed<=65){
 		printf("Average Speed.");
	 }
	else if (speed>=66 && speed<=90){
 		printf("High Speed.");
	 }  
	else{
		printf("Out of control.");
	}  }
	else {
    printf("Time must be greater than zero.");
	}

 	return 0;
 }
