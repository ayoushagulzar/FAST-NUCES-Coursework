// An online shopping store is providing discounts on the items due to Eid.
// If the cost of items is less than 2000 it will give a discount of up to 5%.
// If the cost of shopping is 2000 to 4000, a 10% discount will be applied.
// If the cost of shopping is 4000 to 6000, a 20% discount will be applied.
// If it's more than 6000 then a 35% discount will be applied to the cost of shopping.
// Print the actual amount, saved amount and the amount after discount.
// The Minimum amount eligible for a discount is 500.

#include <stdio.h>

int main()
{
	float cost, rate;
	printf("Enter shopping cost: ");
	scanf("%f", &cost);
	if (cost < 500)
		rate = 0;
	else if (cost < 2000)
		rate = 0.05;
	else if (cost <= 4000)
		rate = 0.10;
	else if (cost <= 6000)
		rate = 0.20;
	else
		rate = 0.35;
	printf("Actual: %.2f\nSaved: %.2f\nAfter discount: %.2f", cost, cost * rate, cost - cost * rate);

	return 0;
}
