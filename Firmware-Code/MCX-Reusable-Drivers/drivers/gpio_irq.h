/**
 * @file gpio_irq.h
 * @brief GPIO interrupt configuration and callback interface.
 * @version 0.0
 * @date 2026-Dec-07
 *
 * @copyright Copyright (c) 2026 Jose Luis Figueroa. MIT License.
 */
#ifndef GPIO_IRQ_H
#define GPIO_IRQ_H

#include <stddef.h>

#include "gpio_irq_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Configure the interrupt pins in the supplied table.
 *
 * The caller enables the port clocks and configures each pin as a GPIO input
 * before calling this function. Table entries must use interrupt-capable pins
 * and valid trigger values.
 *
 * @param ConfigTable Application interrupt configuration table.
 * @param size Number of table entries.
 */
void GPIO_irqInit(const GPIO_IrqConfig_t * const ConfigTable, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* GPIO_IRQ_H */
