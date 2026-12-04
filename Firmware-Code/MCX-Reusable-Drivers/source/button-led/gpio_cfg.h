/**
 * @file gpio_cfg.h
 * @brief GPIO configuration table for the button and LED example.
 */
#ifndef GPIO_CFG_H
#define GPIO_CFG_H

#include "gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

const GPIO_Config_t * const GPIO_getConfigTable(void);
size_t GPIO_getConfigTableSize(void);

#ifdef __cplusplus
}
#endif

#endif /* GPIO_CFG_H */
