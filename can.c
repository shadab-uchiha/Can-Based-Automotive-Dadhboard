#include "stm32f1xx.h"
#include "can.h"


#define TIMEOUT 1000000U

int can_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_CAN1EN;


    CAN1->MCR &= ~CAN_MCR_SLEEP;
    CAN1->MCR |= CAN_MCR_INRQ;

    uint32_t timeout = TIMEOUT;
    while (!(CAN1->MSR & CAN_MSR_INAK)) {
        if (--timeout == 0) return 0;
    }



    CAN1->BTR = (1U << 31) | (1U << 30) |
                (1U << 20) | (12U << 16) | 3U;


    CAN1->FMR |= CAN_FMR_FINIT;
    CAN1->FA1R &= ~1U;
    CAN1->FM1R &= ~1U;
    CAN1->FS1R |= 1U;
    CAN1->FFA1R &= ~1U;
    CAN1->sFilterRegister[0].FR1 = 0;
    CAN1->sFilterRegister[0].FR2 = 0;
    CAN1->FA1R |= 1U;
    CAN1->FMR &= ~CAN_FMR_FINIT;

    CAN1->MCR &= ~CAN_MCR_INRQ;
    timeout = TIMEOUT;
    while (CAN1->MSR & CAN_MSR_INAK) {
        if (--timeout == 0) return 0;
    }
    return 1;
}

int can_send(const CAN_Frame *frame)
{
    if (frame->id > 0x7FF || frame->len == 0 || frame->len > 2)
        return 0;

    uint32_t timeout = TIMEOUT;
    while (!(CAN1->TSR & CAN_TSR_TME0)) {
        if (--timeout == 0) return 0;
    }


    CAN1->TSR = CAN_TSR_RQCP0;


    CAN1->sTxMailBox[0].TIR = (uint32_t)frame->id << 21;
    CAN1->sTxMailBox[0].TDTR = frame->len;
    CAN1->sTxMailBox[0].TDLR = frame->data[0];
    if (frame->len == 2)
        CAN1->sTxMailBox[0].TDLR |= (uint32_t)frame->data[1] << 8;

    CAN1->sTxMailBox[0].TDHR = 0;
    CAN1->sTxMailBox[0].TIR |= 1U;

    timeout = TIMEOUT;
    while (!(CAN1->TSR & CAN_TSR_RQCP0)) {
        if (--timeout == 0) {
            CAN1->TSR = CAN_TSR_ABRQ0;
            return 0;
        }
    }

    int ok = (CAN1->TSR & CAN_TSR_TXOK0) != 0;
    CAN1->TSR = CAN_TSR_RQCP0;
    return ok;
}

int can_receive(CAN_Frame *frame)
{
    uint32_t timeout = TIMEOUT;
    while (!(CAN1->RF0R & 3U)) {
        if (--timeout == 0) return 0;
    }

    uint32_t rir = CAN1->sFIFOMailBox[0].RIR;
    uint8_t len = CAN1->sFIFOMailBox[0].RDTR & 0x0F;
    uint32_t data = CAN1->sFIFOMailBox[0].RDLR;


    CAN1->RF0R = CAN_RF0R_RFOM0;
    if ((rir & 6U) || len == 0 || len > 2)
        return 0;

    frame->id = (rir >> 21) & 0x7FF;
    frame->len = len;
    frame->data[0] = data & 0xFF;
    frame->data[1] = (data >> 8) & 0xFF;
    return 1;
}
