#include "main.h"

extern int appmain(void);

static void SystemClock_Config(void)
{
    /* Voltage range 1 for frequencies above 100 MHz */
    __HAL_RCC_PWR_CLK_ENABLE();
    HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);
    HAL_PWREx_ConfigSupply(PWR_SMPS_SUPPLY);
    __HAL_RCC_PWR_CLK_DISABLE();

    /* The core runs at 160 MHz from the internal oscillator. The display needs the external one. */
    RCC_OscInitTypeDef osc = { 0 };
    osc.OscillatorType = RCC_OSCILLATORTYPE_MSI | RCC_OSCILLATORTYPE_HSE;
    osc.MSIState = RCC_MSI_ON;
    osc.HSEState = RCC_HSE_ON;
    osc.MSIClockRange = RCC_MSIRANGE_4;
    osc.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
    osc.PLL.PLLState = RCC_PLL_ON;
    osc.PLL.PLLSource = RCC_PLLSOURCE_MSI;
    osc.PLL.PLLMBOOST = RCC_PLLMBOOST_DIV1;
    osc.PLL.PLLM = 1;
    osc.PLL.PLLN = 80;
    osc.PLL.PLLR = 2;
    osc.PLL.PLLP = 2;
    osc.PLL.PLLQ = 2;
    osc.PLL.PLLRGE = RCC_PLLVCIRANGE_0;
    if (HAL_RCC_OscConfig(&osc) != HAL_OK) {
        Error_Handler();
    }

    RCC_ClkInitTypeDef clk = { 0 };
    clk.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1
            | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_PCLK3;
    clk.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV1;
    clk.APB2CLKDivider = RCC_HCLK_DIV1;
    clk.APB3CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_4) != HAL_OK) {
        Error_Handler();
    }
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    HAL_ICACHE_Enable();

    /* The frame buffers are in SRAM2 to SRAM6 */
    __HAL_RCC_SRAM2_CLK_ENABLE();
    __HAL_RCC_SRAM3_CLK_ENABLE();
    __HAL_RCC_SRAM5_CLK_ENABLE();
    __HAL_RCC_SRAM6_CLK_ENABLE();

    return appmain();
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {
    }
}
