#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <stdint.h>

#define SPEED_ID      0x100
#define GEAR_ID       0x101
#define RPM_ID        0x102
#define INDICATOR_ID  0x103

#define OFF    0
#define LEFT   1
#define RIGHT  2
#define HAZARD 3

typedef struct {
    uint16_t id;
    uint8_t len;
    uint8_t data[8];
} CAN_Frame;

typedef struct {
    uint16_t speed;
    uint16_t rpm;
    uint8_t gear;
    uint8_t indicator;
} Dashboard;

CAN_Frame make_frame(uint16_t id, uint16_t value);
int update_dashboard(Dashboard *dash, const CAN_Frame *frame);
const char *indicator_name(uint8_t indicator);

#endif
