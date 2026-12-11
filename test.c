#include <assert.h>
#include <stdio.h>
#include "dashboard.h"

int main(void)
{
    Dashboard dash = {0};
    CAN_Frame frame = make_frame(RPM_ID, 3000);

    assert(frame.data[0] == 0xB8 && frame.data[1] == 0x0B);
    assert(update_dashboard(&dash, &frame) == 1);
    assert(dash.rpm == 3000);

    frame = make_frame(SPEED_ID, 55);
    assert(update_dashboard(&dash, &frame) == 1 && dash.speed == 55);

    frame = make_frame(GEAR_ID, 3);
    assert(update_dashboard(&dash, &frame) == 1 && dash.gear == 3);

    frame = make_frame(INDICATOR_ID, HAZARD);
    assert(update_dashboard(&dash, &frame) == 1 && dash.indicator == HAZARD);

    frame = make_frame(SPEED_ID, 201);
    assert(update_dashboard(&dash, &frame) == 0 && dash.speed == 55);

    frame = make_frame(RPM_ID, 6001);
    assert(update_dashboard(&dash, &frame) == 0 && dash.rpm == 3000);

    frame = make_frame(RPM_ID, 123);
    frame.len = 1;
    assert(update_dashboard(&dash, &frame) == 0 && dash.rpm == 3000);

    frame = make_frame(GEAR_ID, 7);
    assert(update_dashboard(&dash, &frame) == 0 && dash.gear == 3);

    frame = make_frame(INDICATOR_ID, 4);
    assert(update_dashboard(&dash, &frame) == 0 && dash.indicator == HAZARD);

    frame = make_frame(0x777, 1);
    assert(update_dashboard(&dash, &frame) == 0);

    puts("All dashboard tests passed.");
    return 0;
}
