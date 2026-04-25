#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "MKL43Z4.h"
#include "fsl_debug_console.h"

volatile uint32_t hundredsCounter = 0;
volatile uint32_t vehicle_id      = 0;

void SysTick_Handler(void)
{
    hundredsCounter++;
    PTD->PTOR = (1 << 5);
}

void PORTC_PORTD_IRQHandler(void)
{
    switch (PORTD->ISFR)
    {
        case (1 << 3):
            PORTD->PCR[3] |= (1 << 24);
            hundredsCounter = 0;
            SysTick->VAL   = 0;
            SysTick->CTRL |= (1 << 0) | (1 << 1) | (1 << 2);
            break;
        default:
            PORTD->ISFR = 0xFFFFFFFF;
            break;
    }
}

void PORTA_IRQHandler(void)
{
    switch (PORTA->ISFR)
    {
        case (1 << 4):
        {
            PORTA->PCR[4] |= (1 << 24);

            uint32_t currentTimerVal = SysTick->VAL;
            SysTick->CTRL = 0;

            double elapsedTime = hundredsCounter * 0.1
                               + (double)currentTimerVal / 48000000.0;

            double speed = (10.0 / elapsedTime) * (3600.0 / 1000.0);

            ADC0->SC1[0] = 8;
            while ((ADC0->SC1[0] & (1 << 7)) == 0);
            uint32_t adcVal   = ADC0->R[0];
            double speedLimit = ((100.0 - 20.0) / (4095.0 - 372.0)) * adcVal + 12.0;

            int speedInt      = (int)(speed + 0.5);
            int speedLimitInt = (int)(speedLimit + 0.5);

            vehicle_id++;

            if (speedInt > speedLimitInt)
                PTE->PDOR &= ~(1 << 31);   /* Turn ON red LED */
            else
                PTE->PDOR |=  (1 << 31);   /* Turn OFF red LED */

            PTD->PDOR |= (1 << 5);         /* Ensure green LED is OFF */

            PRINTF("%d:%d:%d\r\n", vehicle_id, speedInt, speedLimitInt);

            hundredsCounter = 0;
            SysTick->VAL    = 0;

            break;
        }
        default:
            PORTA->ISFR = 0xFFFFFFFF;
            break;
    }
}

int main(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    BOARD_InitDebugConsole();
#endif

    PRINTF("Lab 8 - Speed Monitor\r\n");

    /* Enable required peripheral clocks */
    SIM->SCGC5 |= (1 << 9)
               |  (1 << 10)
               |  (1 << 12)
               |  (1 << 13);
    SIM->SCGC6 |= (1 << 27);

    /* Configure GPIO pins */
    PORTD->PCR[3] = 0x103;
    PTD->PDDR &= ~(1 << 3);

    PORTA->PCR[4] = 0x103;
    PTA->PDDR &= ~(1 << 4);

    PORTB->PCR[0] = 0x000;

    PORTD->PCR[5] = 0x100;
    PTD->PDDR |= (1 << 5);
    PTD->PDOR |= (1 << 5);

    PORTE->PCR[31] = 0x100;
    PTE->PDDR |= (1 << 31);
    PTE->PDOR |= (1 << 31);

    /* Set up external interrupts */
    __disable_irq();

    NVIC_DisableIRQ(PORTC_PORTD_IRQn);
    PORTD->PCR[3] &= ~0x000F0000;
    PORTD->PCR[3] |=  0x000A0000;
    PORTD->ISFR    =  (1 << 3);
    NVIC_SetPriority(PORTC_PORTD_IRQn, 128);
    NVIC_ClearPendingIRQ(PORTC_PORTD_IRQn);
    NVIC_EnableIRQ(PORTC_PORTD_IRQn);

    NVIC_DisableIRQ(PORTA_IRQn);
    PORTA->PCR[4] &= ~0x000F0000;
    PORTA->PCR[4] |=  0x000A0000;
    PORTA->ISFR    =  (1 << 4);
    NVIC_SetPriority(PORTA_IRQn, 128);
    NVIC_ClearPendingIRQ(PORTA_IRQn);
    NVIC_EnableIRQ(PORTA_IRQn);

    __enable_irq();

    /* Initialize SysTick timer */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0x493E00;
    SysTick->VAL  = 0;

    /* Configure ADC module */
    ADC0->SC1[0] = 0x1F;
    ADC0->CFG1   = 0x00000008;
    ADC0->SC2    = 0x00;
    ADC0->SC2   |= 0x01;

    /* Main loop: keep ADC running without output */
    while (1)
    {
        ADC0->SC1[0] = 8;
        while ((ADC0->SC1[0] & (1 << 7)) == 0);
        ADC0->R[0];                    /* Read result to maintain operation */
    }

    return 0;
}