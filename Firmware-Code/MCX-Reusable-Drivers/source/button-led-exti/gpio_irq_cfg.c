/**
 * @file gpio_irq_cfg.c
 * @author Jose Luis Figueroa
 * @brief Button and LED example GPIO interrupt configuration table.
 * @version 0.0
 * @date 2026-Dec-07
 *
 * @copyright Copyright (c) 2026 Jose Luis Figueroa. MIT License.
 *
 */

/*****************************************************************************
* Module Includes
*****************************************************************************/
#include "gpio_irq_cfg.h"

/*****************************************************************************
* Module Variable Definitions
*****************************************************************************/
/**
 * The following array contains the configuration data for each GPIO pin
 * interrupt. Each row represents one pin and contains the port, pin, trigger,
 * and callback used by the GPIO IRQ driver.
 */
const GPIO_IrqConfig_t irqConfigTable[] =
{
    /* {Port, Pin, Trigger, Callback} */
    {GPIO_PTC, GPIO_PTC3, GPIO_IRQ_TRIGGER_FALLING_EDGE, button_exti_callback} // SW2
};

/*****************************************************************************
* Function Definitions
*****************************************************************************/
/*****************************************************************************
 * Function: GPIO_irqGetConfigTable()
 */
/**
*\b Description:
 * This function returns a pointer to the GPIO interrupt configuration table
 * defined in this module. The table is used by the GPIO IRQ driver to
 * initialize the configured pin interrupts.
 *
 * PRE-CONDITION: The configuration table is populated (sizeof > 0). <br>
 *
 * @return A constant pointer to the first member of the configuration table.
 *
 * \b Example:
 * @code
 * const GPIO_IrqConfig_t * const GPIO_IrqConfig =
 *     GPIO_irqGetConfigTable();
 * size_t configSizeIrq = GPIO_irqGetConfigTableSize();
 *
 * GPIO_irqInit(GPIO_IrqConfig, configSizeIrq);
 * @endcode
 *
 * @see GPIO_irqGetConfigTableSize
 * @see GPIO_irqInit
 *
*****************************************************************************/
const GPIO_IrqConfig_t * GPIO_irqGetConfigTable(void)
{
    return &irqConfigTable[0];
}

/*****************************************************************************
 * Function: GPIO_irqGetConfigTableSize()
 */
/**
*\b Description:
 * This function returns the number of pin interrupts defined in the
 * configuration table.
 *
 * PRE-CONDITION: The configuration table is populated (sizeof > 0). <br>
 *
 * @return The number of pin interrupts defined in the configuration table.
 *
 * \b Example:
 * @code
 * const GPIO_IrqConfig_t * const GPIO_IrqConfig =
 *     GPIO_irqGetConfigTable();
 * size_t configSizeIrq = GPIO_irqGetConfigTableSize();
 *
 * GPIO_irqInit(GPIO_IrqConfig, configSizeIrq);
 * @endcode
 *
 * @see GPIO_irqGetConfigTable
 * @see GPIO_irqInit
 *
*****************************************************************************/
size_t GPIO_irqGetConfigTableSize(void)
{
    return sizeof(irqConfigTable) / sizeof(irqConfigTable[0]);
}
