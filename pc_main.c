#include <stdio.h>
#include "dashboard.h"

int main(void)
{
    Dashboard dash = {0};
    CAN_Frame frame;
    unsigned int speed, rpm, gear, indicator;

    printf("CAN Based Automotive Dashboard (PC simulation)\n");
    printf("Gear 0=N, 1-5=forward, 6=reverse\n");
    printf("Indicator 0=OFF, 1=LEFT, 2=RIGHT, 3=HAZARD\n");

    while (1) {
        printf("\nEnter speed RPM gear indicator (or q to quit): ");
        if (scanf("%u %u %u %u", &speed, &rpm, &gear, &indicator) != 4)
            break;

        if (speed > 200 || rpm > 6000 || gear > 6 || indicator > 3) {
            printf("Invalid input. Try again.\n");
            continue;
        }

        // Simulated CAN frames: no physical CAN bus on a PC.
        frame = make_frame(SPEED_ID, speed);
        update_dashboard(&dash, &frame);

        frame = make_frame(RPM_ID, rpm);
        update_dashboard(&dash, &frame);

        frame = make_frame(GEAR_ID, gear);
        update_dashboard(&dash, &frame);

        frame = make_frame(INDICATOR_ID, indicator);
        update_dashboard(&dash, &frame);

        printf("Speed: %u km/h | RPM: %u | Gear: %u | Indicator: %s\n",
               (unsigned)dash.speed, (unsigned)dash.rpm,
               (unsigned)dash.gear, indicator_name(dash.indicator));
    }

    return 0;
}
