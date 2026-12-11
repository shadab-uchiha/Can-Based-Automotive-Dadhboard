#include "dashboard.h"

CAN_Frame make_frame(uint16_t id, uint16_t value)
{
    CAN_Frame frame = {0};
    frame.id = id;

    // Speed and RPM need two bytes.
    if (id == SPEED_ID || id == RPM_ID) {
        frame.len = 2;
        frame.data[0] = value & 0xFF;
        frame.data[1] = value >> 8;
    } else {
        frame.len = 1;
        frame.data[0] = value & 0xFF;
    }

    return frame;
}

int update_dashboard(Dashboard *dash, const CAN_Frame *frame)
{
    uint16_t value;

    // ID tells us which dashboard value to update.
    switch (frame->id) {
    case SPEED_ID:
    case RPM_ID:
        if (frame->len != 2)
            return 0;

        value = frame->data[0] | ((uint16_t)frame->data[1] << 8);

        if (frame->id == SPEED_ID && value <= 200)
            dash->speed = value;
        else if (frame->id == RPM_ID && value <= 6000)
            dash->rpm = value;
        else
            return 0;
        break;

    case GEAR_ID:
        if (frame->len != 1 || frame->data[0] > 6)
            return 0;
        dash->gear = frame->data[0];
        break;

    case INDICATOR_ID:
        if (frame->len != 1 || frame->data[0] > HAZARD)
            return 0;
        dash->indicator = frame->data[0];
        break;

    default:
        return 0;
    }

    return 1;
}

const char *indicator_name(uint8_t indicator)
{
    switch (indicator) {
    case LEFT:   return "LEFT";
    case RIGHT:  return "RIGHT";
    case HAZARD: return "HAZARD";
    default:     return "OFF";
    }
}
