#include "main.h"
#include <stdio.h>

extern UART_HandleTypeDef huart2;

#define RETARGET_UART_HANDLE huart2

int __io_putchar(int ch)
{
    uint8_t c = (uint8_t)ch;
    HAL_StatusTypeDef status = HAL_UART_Transmit(&RETARGET_UART_HANDLE, &c, 1, HAL_MAX_DELAY);
    (void)status;
    return ch;
}

int __io_getchar(void)
{
    uint8_t c = 0;
    if (HAL_UART_Receive(&RETARGET_UART_HANDLE, &c, 1, HAL_MAX_DELAY) == HAL_OK) {
        return c;
    }
    return -1;
}
