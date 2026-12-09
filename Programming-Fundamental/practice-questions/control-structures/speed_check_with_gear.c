/*
 * Question (Scenario 03 - Speed Check with Gear):
 * Using the inputs of the speed check program, also take "Gear" from the user
 * (range 0 - 5). Gear 0 is reverse gear and 1 - 4 are forward gears.
 * Check whether the speed is correct for the selected gear:
 *
 *   Gear  Speed           Comment
 *   0     Below 10        Static Speed ... "OK"
 *         Above 10        "Dangerous speed on reverse gear"
 *   1     10 - 40         Normal Speed ... "OK"
 *         41 or above     Normal Speed ... "Please put next gear"
 *   2     41 - 65         Average Speed ... "OK"
 *         66 or above     Average Speed ... "Please put next gear"
 *   3     66 - 90         High Speed ... "OK"
 *         91 and above    High Speed ... "Please be careful"
 *   4     Whatever speed  "This car doesn't have 4th gear"
 */

#include <stdio.h>

int main()
{
    int distance, time, speed, gear;

    printf("Enter distance covered (in meters): ");
    scanf("%d", &distance);
    printf("Enter time (in seconds): ");
    scanf("%d", &time);

    if (time > 0)
    {
        speed = distance / time;
        printf("Enter gear (0-4): ");
        scanf("%d", &gear);

        switch (gear)
        {
        case 0:
            if (speed < 10)
                printf("Static Speed.\n");
            else
                printf("Dangerous speed on reverse gear\n");
            break;
        case 1:
            if (speed >= 10 && speed <= 40)
                printf("Normal speed...OK\n");
            else if (speed >= 41)
                printf("Normal speed...please put next gear\n");
            break;
        case 2:
            if (speed >= 41 && speed <= 65)
                printf("Average Speed...OK\n");
            else if (speed >= 66)
                printf("Average speed...please put next gear\n");
            break;
        case 3:
            if (speed >= 66 && speed <= 90)
                printf("High Speed...OK\n");
            else if (speed >= 91)
                printf("High speed...please be careful.\n");
            break;
        case 4:
            printf("This car does not have 4th gear.\n");
            break;
        default:
            printf("Out of range.\n");
        }
    }
    else
    {
        printf("Time must be greater than zero.\n");
    }

    return 0;
}
