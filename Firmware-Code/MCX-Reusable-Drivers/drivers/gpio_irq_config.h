/**
 * @file gpio_irq_config.h
 * @author Jose Luis Figueroa
 * @brief Configuration types for GPIO pin interrupts.
 * @version 0.0
 * @date 2026-Dec-07
 *
 * @copyright Copyright (c) 2026 Jose Luis Figueroa. MIT License.
 */
#ifndef GPIO_IRQ_CONFIG_H
#define GPIO_IRQ_CONFIG_H

/*****************************************************************************
* Module Includes
*****************************************************************************/
#include "gpio_config.h"

/*****************************************************************************
* Module Typedefs
*****************************************************************************/
/**
 * Defines the PORT PCR IRQC field values (bits 16-19).
 */
typedef enum
{
    GPIO_IRQ_TRIGGER_DISABLED          = 0U,  /**< Interrupt/DMA request disabled */
    GPIO_IRQ_TRIGGER_DMA_RISING_EDGE   = 1U,  /**< DMA request on rising edge */
    GPIO_IRQ_TRIGGER_DMA_FALLING_EDGE  = 2U,  /**< DMA request on falling edge */
    GPIO_IRQ_TRIGGER_DMA_EITHER_EDGE   = 3U,  /**< DMA request on either edge */
    GPIO_IRQ_TRIGGER_RESERVED_4        = 4U,  /**< Reserved */
    GPIO_IRQ_TRIGGER_RESERVED_5        = 5U,  /**< Reserved */
    GPIO_IRQ_TRIGGER_RESERVED_6        = 6U,  /**< Reserved */
    GPIO_IRQ_TRIGGER_RESERVED_7        = 7U,  /**< Reserved */
    GPIO_IRQ_TRIGGER_LOGIC_ZERO        = 8U,  /**< Interrupt when logic 0 */
    GPIO_IRQ_TRIGGER_RISING_EDGE       = 9U,  /**< Interrupt on rising edge */
    GPIO_IRQ_TRIGGER_FALLING_EDGE      = 10U, /**< Interrupt on falling edge */
    GPIO_IRQ_TRIGGER_EITHER_EDGE       = 11U, /**< Interrupt on either edge */
    GPIO_IRQ_TRIGGER_LOGIC_ONE         = 12U, /**< Interrupt when logic 1 */
    GPIO_IRQ_TRIGGER_RESERVED_13       = 13U, /**< Reserved */
    GPIO_IRQ_TRIGGER_RESERVED_14       = 14U, /**< Reserved */
    GPIO_IRQ_TRIGGER_RESERVED_15       = 15U  /**< Reserved */
} GPIO_IrqTrigger_t;

/**
 * Defines the callback called in interrupt context for a configured GPIO pin.
 * Keep callbacks short and non-blocking.
 */
typedef void (*GPIO_IrqCallback_t)(void);

/**
 * Defines one GPIO pin's interrupt configuration.
 */
typedef struct
{
    GPIO_Port_t Port;              /**< The port containing the pin */
    GPIO_Pin_t Pin;                /**< The pin to configure */
    GPIO_IrqTrigger_t Trigger;     /**< PORT PCR IRQC configuration */
    GPIO_IrqCallback_t Callback;   /**< The callback called by the ISR */
} GPIO_IrqConfig_t;

#endif /* GPIO_IRQ_CONFIG_H */
