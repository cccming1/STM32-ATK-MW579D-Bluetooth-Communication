#include "main.h"
#include <string.h>

HAL_StatusTypeDef Demo_Clock(void)
{
    RCC_OscInitTypeDef osc={0};RCC_ClkInitTypeDef clk={0};
    /* Elite board example uses an 8MHz HSE. On absent HSE, use internal 64MHz.
     * Called while SYSCLK is still HSI, before peripheral initialization.
     */
    osc.OscillatorType=RCC_OSCILLATORTYPE_HSE;
    osc.HSEState=RCC_HSE_ON;osc.HSEPredivValue=RCC_HSE_PREDIV_DIV1;
    osc.PLL.PLLState=RCC_PLL_NONE;
    HAL_StatusTypeDef hse=HAL_RCC_OscConfig(&osc);
    memset(&osc,0,sizeof(osc));
    osc.OscillatorType=RCC_OSCILLATORTYPE_HSI;
    osc.HSIState=RCC_HSI_ON;osc.HSICalibrationValue=RCC_HSICALIBRATION_DEFAULT;
    osc.HSEPredivValue=RCC_HSE_PREDIV_DIV1;
    osc.PLL.PLLState=RCC_PLL_ON;
    osc.PLL.PLLSource=hse==HAL_OK?RCC_PLLSOURCE_HSE:RCC_PLLSOURCE_HSI_DIV2;
    osc.PLL.PLLMUL=hse==HAL_OK?RCC_PLL_MUL9:RCC_PLL_MUL16;
    if(HAL_RCC_OscConfig(&osc)!=HAL_OK)return HAL_ERROR;
    clk.ClockType=RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource=RCC_SYSCLKSOURCE_PLLCLK;clk.AHBCLKDivider=RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider=RCC_HCLK_DIV2;clk.APB2CLKDivider=RCC_HCLK_DIV1;
    return HAL_RCC_ClockConfig(&clk,FLASH_LATENCY_2);
}
