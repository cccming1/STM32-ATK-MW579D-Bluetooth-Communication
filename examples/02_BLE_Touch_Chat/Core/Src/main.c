/* Standalone ATK-MW579D demo: USART1 logs, USART3 BLE, KEY0 sends text. */
#include "main.h"
/* USER CODE BEGIN Includes */
#include "BLE/ble.h"
#include "Screen/screen.h"
/* USER CODE END Includes */
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart3;
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART3_UART_Init(void);
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
HAL_StatusTypeDef Demo_Clock(void);
/* USER CODE END PFP */
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */
int main(void)
{
    HAL_Init();SystemClock_Config();
    /* USER CODE BEGIN SysInit */
    if(Demo_Clock()!=HAL_OK)Error_Handler();
    /* USER CODE END SysInit */
    MX_GPIO_Init();MX_USART1_UART_Init();MX_USART3_UART_Init();
    /* USER CODE BEGIN 2 */
    (void)BLE_Init();
    (void)Screen_Init();
    /* USER CODE END 2 */
    while(1){
        /* USER CODE BEGIN 3 */
        BLE_Update();Screen_Update();
        /* USER CODE END 3 */
    }
}
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef osc={0};RCC_ClkInitTypeDef clk={0};
    osc.OscillatorType=RCC_OSCILLATORTYPE_HSI;osc.HSIState=RCC_HSI_ON;
    osc.HSICalibrationValue=RCC_HSICALIBRATION_DEFAULT;osc.PLL.PLLState=RCC_PLL_NONE;
    if(HAL_RCC_OscConfig(&osc)!=HAL_OK)Error_Handler();
    clk.ClockType=RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource=RCC_SYSCLKSOURCE_HSI;clk.AHBCLKDivider=RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider=RCC_HCLK_DIV1;clk.APB2CLKDivider=RCC_HCLK_DIV1;
    if(HAL_RCC_ClockConfig(&clk,FLASH_LATENCY_0)!=HAL_OK)Error_Handler();
}
static void MX_USART1_UART_Init(void)
{
    huart1.Instance=USART1;huart1.Init.BaudRate=115200;
    huart1.Init.WordLength=UART_WORDLENGTH_8B;huart1.Init.StopBits=UART_STOPBITS_1;
    huart1.Init.Parity=UART_PARITY_NONE;huart1.Init.Mode=UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl=UART_HWCONTROL_NONE;huart1.Init.OverSampling=UART_OVERSAMPLING_16;
    if(HAL_UART_Init(&huart1)!=HAL_OK)Error_Handler();
}
static void MX_USART3_UART_Init(void)
{
    huart3.Instance=USART3;huart3.Init.BaudRate=115200;
    huart3.Init.WordLength=UART_WORDLENGTH_8B;huart3.Init.StopBits=UART_STOPBITS_1;
    huart3.Init.Parity=UART_PARITY_NONE;huart3.Init.Mode=UART_MODE_TX_RX;
    huart3.Init.HwFlowCtl=UART_HWCONTROL_NONE;huart3.Init.OverSampling=UART_OVERSAMPLING_16;
    if(HAL_UART_Init(&huart3)!=HAL_OK)Error_Handler();
}
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef gpio={0};__HAL_RCC_GPIOA_CLK_ENABLE();
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,GPIO_PIN_SET);
    gpio.Pin=GPIO_PIN_15;gpio.Mode=GPIO_MODE_OUTPUT_PP;gpio.Speed=GPIO_SPEED_FREQ_LOW;HAL_GPIO_Init(GPIOA,&gpio);
    gpio.Pin=GPIO_PIN_4;gpio.Mode=GPIO_MODE_INPUT;gpio.Pull=GPIO_PULLDOWN;HAL_GPIO_Init(GPIOA,&gpio);
}
void Error_Handler(void){__disable_irq();while(1){}}
