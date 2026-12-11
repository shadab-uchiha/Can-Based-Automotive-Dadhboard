#ifndef CAN_H
#define CAN_H

#include "dashboard.h"

int can_init(void);
int can_send(const CAN_Frame *frame);
int can_receive(CAN_Frame *frame);

#endif
