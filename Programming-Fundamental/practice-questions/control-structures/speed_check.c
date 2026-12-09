/*
 * Question (Scenario 02 - Speed Check):
 * Take distance and time as input from the user and calculate speed
 * (speed = distance / time). Then match the speed against the table below
 * and print the matching comment.
 *
 *   Speed          Comment
 *   Below 10       Static Speed
 *   10 - 40        Low Speed
 *   41 - 65        Average Speed
 *   66 - 90        High Speed
 *   91 and above   Out of control
 */

#include <stdio.h>

int main()
{
    int distance, time, speed;

    printf("Enter distance covered (in meters): ");
    scanf("%d", &distance);
    printf("Enter time (in seconds): ");
    scanf("%d", &time);

    if (time > 0)
    {
        speed = distance / time;
        printf("Speed = %d m/s\n", speed);

        if (speed < 10)
            printf("Static Speed.\n");
        else if (speed <= 40)
            printf("Low Speed.\n");
        else if (speed <= 65)
            printf("Average Speed.\n");
        else if (speed <= 90)
            printf("High Speed.\n");
        else
            printf("Out of control.\n");
    }
    else
    {
        printf("Time must be greater than zero.\n");
    }

    return 0;
}
