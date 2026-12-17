/**
 * @file gpio_irq_cfg.h
 * @author Jose Luis Figueroa
 * @brief GPIO interrupt configuration table for the button and LED example.
 * @version 0.0
 * @date 2026-Dec-07
 *
 * @copyright Copyright (c) 2026 Jose Luis Figueroa. MIT License.
 *
 */
#ifndef GPIO_IRQ_CFG_H
#define GPIO_IRQ_CFG_H

/*****************************************************************************
* Module Includes
*****************************************************************************/
#include "gpio_irq.h"

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
* Function Prototypes
*****************************************************************************/
/**
 * Callback for the SW2 interrupt on PTC3.
 * The application provides the callback implementation.
 */
void button_exti_callback(void);

const GPIO_IrqConfig_t * GPIO_irqGetConfigTable(void);
size_t GPIO_irqGetConfigTableSize(void);

#ifdef __cplusplus
}
#endif

#endif /* GPIO_IRQ_CFG_H */
