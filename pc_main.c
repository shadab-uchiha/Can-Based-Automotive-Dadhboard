#include <stdio.h>
#include "dashboard.h"

static void send_signal(Dashboard *dash, uint16_t id, uint16_t value)
{
    CAN_Frame frame = make_frame(id, value);

    printf("ID: 0x%03X | DLC: %u | Data:", (unsigned)frame.id,
           (unsigned)frame.len);

    for (uint8_t i = 0; i < frame.len; i++)
        printf(" %02X", (unsigned)frame.data[i]);

    printf("\n");
    update_dashboard(dash, &frame);
}

int main(void)
{
    Dashboard dash = {0};
    unsigned int speed, rpm, gear, indicator;

    printf("CAN Dashboard - software simulation\n");
    printf("Gear: 0=N, 1-5=forward, 6=reverse\n");
    printf("Indicator: 0=OFF, 1=LEFT, 2=RIGHT, 3=HAZARD\n");

    while (1) {
        printf("\nEnter speed RPM gear indicator (or q to quit): ");
        if (scanf("%u %u %u %u", &speed, &rpm, &gear, &indicator) != 4)
            break;

        if (speed > 200 || rpm > 6000 || gear > 6 || indicator > 3) {
            printf("Invalid input. Try again.\n");
            continue;
        }

        printf("\nSimulated CAN frames:\n");
        send_signal(&dash, SPEED_ID, (uint16_t)speed);
        send_signal(&dash, RPM_ID, (uint16_t)rpm);
        send_signal(&dash, GEAR_ID, (uint16_t)gear);
        send_signal(&dash, INDICATOR_ID, (uint16_t)indicator);

        printf("Speed: %u km/h | RPM: %u | Gear: %u | Indicator: %s\n",
               (unsigned)dash.speed, (unsigned)dash.rpm,
               (unsigned)dash.gear, indicator_name(dash.indicator));
    }

    return 0;
}
