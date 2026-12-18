#include "main.h"
void HAL_MspInit(void)
{
    __HAL_RCC_AFIO_CLK_ENABLE();__HAL_RCC_PWR_CLK_ENABLE();
    __HAL_AFIO_REMAP_SWJ_NOJTAG();
}
void HAL_UART_MspInit(UART_HandleTypeDef *uart)
{
    GPIO_InitTypeDef gpio={0};gpio.Speed=GPIO_SPEED_FREQ_HIGH;
    if(uart->Instance==USART1){
        __HAL_RCC_USART1_CLK_ENABLE();__HAL_RCC_GPIOA_CLK_ENABLE();
        gpio.Pin=GPIO_PIN_9;gpio.Mode=GPIO_MODE_AF_PP;HAL_GPIO_Init(GPIOA,&gpio);
        gpio.Pin=GPIO_PIN_10;gpio.Mode=GPIO_MODE_INPUT;HAL_GPIO_Init(GPIOA,&gpio);
    }else if(uart->Instance==USART3){
        __HAL_RCC_USART3_CLK_ENABLE();__HAL_RCC_GPIOB_CLK_ENABLE();
        gpio.Pin=GPIO_PIN_10;gpio.Mode=GPIO_MODE_AF_PP;HAL_GPIO_Init(GPIOB,&gpio);
        gpio.Pin=GPIO_PIN_11;gpio.Mode=GPIO_MODE_INPUT;HAL_GPIO_Init(GPIOB,&gpio);
        HAL_NVIC_SetPriority(USART3_IRQn,1,0);HAL_NVIC_EnableIRQ(USART3_IRQn);
    }
}
void HAL_UART_MspDeInit(UART_HandleTypeDef *uart)
{
    if(uart->Instance==USART1){__HAL_RCC_USART1_CLK_DISABLE();HAL_GPIO_DeInit(GPIOA,GPIO_PIN_9|GPIO_PIN_10);}
    else if(uart->Instance==USART3){__HAL_RCC_USART3_CLK_DISABLE();HAL_GPIO_DeInit(GPIOB,GPIO_PIN_10|GPIO_PIN_11);HAL_NVIC_DisableIRQ(USART3_IRQn);}
}
