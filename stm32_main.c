#include "stm32f1xx.h"
#include "can.h"
#include "dashboard.h"
#include <stdio.h>

// STM32F103: reset clock HSI 8 MHz; USART1 TX PA9, 9600 baud.
static void uart_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN;
    GPIOA->CRH &= ~(0xFU << 4);
    GPIOA->CRH |= (0xBU << 4); // PA9: alternate function push-pull
    USART1->BRR = 833;
    USART1->CR1 = USART_CR1_TE | USART_CR1_UE;
}

static void uart_print(const char *str)
{
    while (*str) {
        while (!(USART1->SR & USART_SR_TXE)) {}
        USART1->DR = *str++;
    }
}

static void delay_ms(uint32_t ms)
{
    SysTick->LOAD = 8000 - 1;
    SysTick->VAL = 0;
    SysTick->CTRL = 5; // CPU clock, counter enabled, no interrupt

    while (ms--) {
        while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)) {}
    }

    SysTick->CTRL = 0;
}

static int send_value(Dashboard *dash, uint16_t id, uint16_t value)
{
    CAN_Frame tx = make_frame(id, value);
    CAN_Frame rx;

    if (!can_send(&tx) || !can_receive(&rx))
        return 0;

    if (rx.id != id)
        return 0;

    return update_dashboard(dash, &rx);
}

int main(void)
{
    Dashboard dash = {0};
    char line[96];
    uint16_t speed = 0;
    uint8_t indicator = OFF;

    uart_init();
    if (!can_init()) {
        uart_print("CAN init failed\r\n");
        while (1) {}
    }

    uart_print("CAN Based Automotive Dashboard - loopback demo\r\n");

    while (1) {
        // Demo values only: no real speed or RPM sensor.
        if (send_value(&dash, SPEED_ID, speed) &&
            send_value(&dash, RPM_ID, speed * 50) &&
            send_value(&dash, GEAR_ID, speed / 20) &&
            send_value(&dash, INDICATOR_ID, indicator)) {

            snprintf(line, sizeof(line),
                     "Speed:%u km/h RPM:%u Gear:%u IND:%s\r\n",
                     (unsigned)dash.speed, (unsigned)dash.rpm,
                     (unsigned)dash.gear,
                     indicator_name(dash.indicator));
            uart_print(line);
        } else {
            uart_print("CAN frame failed; dashboard not refreshed\r\n");
        }

        speed += 10;
        if (speed > 100) speed = 0;

        indicator = (indicator + 1) % 4;
        delay_ms(1000);
    }
}
