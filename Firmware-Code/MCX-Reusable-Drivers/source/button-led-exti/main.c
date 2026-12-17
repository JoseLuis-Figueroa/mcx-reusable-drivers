/**
 * @file main.c
 * @author Jose Luis Figueroa
 * @brief Button and LED example using the GPIO driver.
 * @version 0.0
 * @date 2025-21-08
 * @note 
 * 
 * @copyright Copyright (c) 2025 Jose Luis Figueroa. MIT License.
 * 
 */
/*****************************************************************************
* Includes
*****************************************************************************/
#include <stdbool.h>
#include "gpio.h"
#include "gpio_cfg.h"
#include "gpio_irq_cfg.h"
#include "MCXC444.h"

static volatile bool buttonEventFlag = false;

int main(void)
{
    /* Enable clock access to GPIOC, GPIOD and GPIOE*/
    SIM->SCGC5 |= SIM_SCGC5_PORTC(1);
    SIM->SCGC5 |= SIM_SCGC5_PORTD(1);
    SIM->SCGC5 |= SIM_SCGC5_PORTE(1);

    /* Retrieve the configuration table */
    const GPIO_Config_t * const GPIO_Config = GPIO_getConfigTable();
    /* Retrieve the size of the configuration table */
    size_t configSizeGpio = GPIO_getConfigTableSize();
    /* Initialize the GPIO peripheral */
    GPIO_init(GPIO_Config, configSizeGpio);

    /* Define pin configuration for the GREEN LED (PTD5) */
    const GPIO_PinConfig_t GreenLed = {GPIO_PTD, GPIO_PTD5};
    /* Define pin configuration for the BLUE LED (PTE29) */
    const GPIO_PinConfig_t BlueLed = {GPIO_PTE, GPIO_PTE29};
    /* Define pin configuration for the RED LED (PTE31) */
    const GPIO_PinConfig_t RedLed = {GPIO_PTE, GPIO_PTE31};

    bool buttonEvent;
    uint32_t interruptState;

    /* Retrieve and initialize the GPIO interrupt configuration table */
    const GPIO_IrqConfig_t * const GPIO_IrqConfig = GPIO_irqGetConfigTable();
    size_t configSizeIrq = GPIO_irqGetConfigTableSize();
    GPIO_irqInit(GPIO_IrqConfig, configSizeIrq);

    while(1)
    {
        buttonEvent = false;
        if (buttonEventFlag)
        {
            /* Save the current global interrupt mask. */
            interruptState = __get_PRIMASK();
            /* Prevent the ISR from changing the event flag during the copy. */
            __disable_irq();
            /* Copy the pending event locally, then clear it for the next ISR. */
            buttonEvent = buttonEventFlag;
            buttonEventFlag = false;
            if (interruptState == 0U)
            {
                /* Restore interrupts only if they were enabled before. */
                __enable_irq();
            }
        }

        if (buttonEvent)
        {
            /* Toggle the RGB LED in response to the button event */
            GPIO_pinToggle(&GreenLed);
            GPIO_pinToggle(&BlueLed);
            GPIO_pinToggle(&RedLed);
        }
    }

    return 0;
}

/*****************************************************************************
 * Function: button_exti_callback()
 */
/**
 * Set the button event flag for processing by the main application.
 */
void button_exti_callback(void)
{
    buttonEventFlag = true;
}
