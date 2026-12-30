#include "main.h"
#include "stm32u5g9j_discovery_lcd.h"

void SysTick_Handler(void)
{
    HAL_IncTick();
}

void LTDC_IRQHandler(void)
{
    HAL_LTDC_IRQHandler(&hlcd_ltdc);
}
