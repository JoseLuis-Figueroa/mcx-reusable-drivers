/**
 * @file gpio_irq.c
 * @author Jose Luis Figueroa
 * @brief GPIO pin interrupt configuration and dispatch for the MCXC444.
 * @version 0.0
 * @date 2026-Dec-07
 * 
 * @copyright Copyright (c) 2026 Jose Luis Figueroa. MIT License.
 * 
 */
#include <stdint.h>

#include "gpio_irq.h"
#include "MCXC444.h"

/*****************************************************************************
* Module Variable Definitions
*****************************************************************************/
/* Define an array of pointers to the pin control register for each port. */
static uint32_t volatile * const pinControlRegister[NUMBER_OF_PORTS] =
{
    (uint32_t *)&PORTA->PCR[0],  /**< First pin control register of PORTA */
    (uint32_t *)&PORTB->PCR[0],  /**< First pin control register of PORTB */
    (uint32_t *)&PORTC->PCR[0],  /**< First pin control register of PORTC */
    (uint32_t *)&PORTD->PCR[0],  /**< First pin control register of PORTD */
    (uint32_t *)&PORTE->PCR[0]   /**< First pin control register of PORTE */
};

/* Define an array of pointers to each port's interrupt status flag register. */
static uint32_t volatile * const interruptStatusRegister[NUMBER_OF_PORTS] =
{
    (uint32_t *)&PORTA->ISFR,  /**< Interrupt status flags for PORTA */
    (uint32_t *)&PORTB->ISFR,  /**< Interrupt status flags for PORTB */
    (uint32_t *)&PORTC->ISFR,  /**< Interrupt status flags for PORTC */
    (uint32_t *)&PORTD->ISFR,  /**< Interrupt status flags for PORTD */
    (uint32_t *)&PORTE->ISFR   /**< Interrupt status flags for PORTE */
};

/* PORTC and PORTD share one interrupt vector on the MCXC444. */
static const IRQn_Type portInterrupts[NUMBER_OF_PORTS] =
{
    PORTA_IRQn,         /**< PORTA has a dedicated interrupt vector */
    NotAvail_IRQn,      /**< PORTB has no interrupt vector */
    PORTC_PORTD_IRQn,   /**< PORTC and PORTD share an interrupt vector */
    PORTC_PORTD_IRQn,   /**< PORTC and PORTD share an interrupt vector */
    NotAvail_IRQn       /**< PORTE has no interrupt vector */
};

/* Store the callback configured for each port and pin. */
static GPIO_IrqCallback_t callbackTable[GPIO_MAX_PORT][PORT_PCR_COUNT];

/*****************************************************************************
* Module Function Definitions
*****************************************************************************/
/*****************************************************************************
 * Function: GPIO_irqInit()
 */
/**
 *\b Description:
 * This function initializes the GPIO pin interrupts using the application
 * configuration table. For each entry, it stores the callback, configures the
 * PORT PCR for GPIO and the selected IRQC mode, clears the pending pin flag,
 * and enables the corresponding NVIC interrupt.
 *
 * PRE-CONDITION: The relevant port clocks are enabled. <br>
 * PRE-CONDITION: GPIO pins are configured as inputs. <br>
 * PRE-CONDITION: ConfigTable contains at least @p size entries when @p size
 *                is greater than zero. <br>
 * PRE-CONDITION: Each entry specifies a valid port, pin, interrupt trigger,
 *                and a port with an available IRQ vector. <br>
 *
 * POST-CONDITION: Each table entry's callback and PORT PCR interrupt mode
 *                 are configured, its pending flag is cleared, and its NVIC
 *                 interrupt is enabled. <br>
 *
 * @param[in] ConfigTable is a pointer to the GPIO interrupt configuration
 *                  table. It may be NULL when @p size is zero.
 * @param[in] size is the number of entries in the configuration table.
 *
 * @return void
 *
 *\b Example:
 *@code
 * GPIO_irqInit(ConfigTable, configSize);
 *@endcode
 *
 * @see GPIO_IrqConfig_t
 */
void GPIO_irqInit(const GPIO_IrqConfig_t * const ConfigTable, size_t size)
{
    size_t i;

    for (i = 0U; i < size; ++i)
    {
        callbackTable[ConfigTable[i].Port][ConfigTable[i].Pin] = ConfigTable[i].Callback;

        pinControlRegister[ConfigTable[i].Port][ConfigTable[i].Pin] &=~(PORT_PCR_MUX_MASK | PORT_PCR_IRQC_MASK | PORT_PCR_ISF_MASK);
        pinControlRegister[ConfigTable[i].Port][ConfigTable[i].Pin] |= PORT_PCR_MUX(1U) | PORT_PCR_IRQC(ConfigTable[i].Trigger);

        /* ISFR is write-one-to-clear, so write only this pin's flag. */
        *interruptStatusRegister[ConfigTable[i].Port] = 1UL << (uint32_t)ConfigTable[i].Pin;
        NVIC_EnableIRQ(portInterrupts[ConfigTable[i].Port]);
    }
}

/*****************************************************************************
 * Function: GPIO_irqDispatchPort()
 */
/**
 *\b Description:
 * This function scans all pin interrupt status flags for the specified port.
 * For each pending flag, it clears the flag before calling the registered
 * callback, if one is configured. A pending flag is cleared even when no
 * callback is registered. Callbacks execute in interrupt context and should
 * be short and non-blocking.
 *
 * PRE-CONDITION: The port is valid and has a PORT interrupt status register.
 * <br>
 *
 * POST-CONDITION: Each pending flag found during the scan is cleared, and its
 *                 registered callback is executed, if present. <br>
 *
 * @param[in] port is the GPIO port whose interrupt status flags are
 *                 dispatched.
 *
 * @return void
 *
 * @see PORTA_IRQHandler
 * @see PORTC_PORTD_IRQHandler
 */
static void GPIO_irqDispatchPort(GPIO_Port_t port)
{
    uint32_t pin;

    for (pin = 0U; pin < PORT_PCR_COUNT; ++pin)
    {
        uint32_t pinMask = 1UL << pin;

        if ((*interruptStatusRegister[port] & pinMask) != 0U)
        {
            /* Clear the flag before invoking application code. */
            *interruptStatusRegister[port] = pinMask;

            if (callbackTable[port][pin] != NULL)
            {
                callbackTable[port][pin]();
            }
        }
    }
}

/*****************************************************************************
 * Function: PORTA_IRQHandler()
 */
/**
 *\b Description:
 * This function is the interrupt handler for PORTA. It is called by the NVIC
 * when the PORTA interrupt is pending and dispatches the pending PORTA pin
 * flags and callbacks.
 *
 * PRE-CONDITION: The PORTA interrupt is configured and enabled. <br>
 *
 * POST-CONDITION: Pending PORTA pin flags are dispatched and registered
 *                 callbacks are executed. <br>
 *
 * @return void
 *
 * @see GPIO_irqDispatchPort
 */
void PORTA_IRQHandler(void)
{
    GPIO_irqDispatchPort(GPIO_PTA);
}

/*****************************************************************************
 * Function: PORTC_PORTD_IRQHandler()
 */
/**
 *\b Description:
 * This function is the shared interrupt handler for PORTC and PORTD. It is
 * called by the NVIC when either port asserts the shared interrupt vector.
 * The handler dispatches PORTC first, followed by PORTD.
 *
 * PRE-CONDITION: The PORTC/PORTD interrupt is configured and enabled. <br>
 *
 * POST-CONDITION: Pending PORTC and PORTD pin flags are dispatched and
 *                 registered callbacks are executed. <br>
 *
 * @return void
 *
 * @see GPIO_irqDispatchPort
 */
void PORTC_PORTD_IRQHandler(void)
{
    GPIO_irqDispatchPort(GPIO_PTC);
    GPIO_irqDispatchPort(GPIO_PTD);
}
