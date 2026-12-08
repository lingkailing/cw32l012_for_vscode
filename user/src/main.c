#include "cw32l012.h"
#include "cw32l012_sysctrl.h"
#include "cw32l012_systick.h"
#include "cw32l012_btim.h"
#include "cw32l012_uart.h"

#include "SEGGER_RTT.h"

#define BSP_LED1_PIN                              GPIO_PIN_9
#define BSP_LED1_PORT                             CW_GPIOB
#define BSP_LED1_PERIPH_CLK_ENABLE()              __SYSCTRL_GPIOB_CLK_ENABLE()
#define BSP_LED1_PERIPH_CLK_DISABLE()             __SYSCTRL_GPIOB_CLK_DISABLE()
#define BSP_LED1_SETHIGH()                        PB09_SETHIGH()
#define BSP_LED1_SETLOW()                         PB09_SETLOW()
#define BSP_LED1_TOG()                            PB09_TOG()

#define BSP_LED2_PIN                              GPIO_PIN_13
#define BSP_LED2_PORT                             CW_GPIOC
#define BSP_LED2_PERIPH_CLK_ENABLE()              __SYSCTRL_GPIOC_CLK_ENABLE()
#define BSP_LED2_PERIPH_CLK_DISABLE()             __SYSCTRL_GPIOC_CLK_DISABLE()
#define BSP_LED2_SETHIGH()                        PC13_SETHIGH()
#define BSP_LED2_SETLOW()                         PC13_SETLOW()
#define BSP_LED2_TOG()                            PC13_TOG()


#define BSP_UART1_RX_PIN                          GPIO_PIN_11
#define BSP_UART1_RX_PORT                         CW_GPIOB

#define BSP_UART1_TX_PIN                          GPIO_PIN_12
#define BSP_UART1_TX_PORT                         CW_GPIOB

#define BSP_UART1_RX_PERIPH_CLK_ENABLE()            __SYSCTRL_GPIOB_CLK_ENABLE()
#define BSP_UART1_TX_PERIPH_CLK_ENABLE()            __SYSCTRL_GPIOB_CLK_ENABLE()
// static void SYSCTRL_Configuration(void)
// {
//     SYSCTRL_HSI_Enable(SYSCTRL_HSIOSC_DIV12);    // 配置系统时钟为8MHz
//     SYSCTRL_PCLKPRS_Config(SYSCTRL_PCLK_DIV8);   // PCLK = 8MHz / 8 = 1MHz

//     /* 使能外设时钟 */
//     __SYSCTRL_ATIM_CLK_ENABLE();                 // ATIM时钟
//     __SYSCTRL_GPIOA_CLK_ENABLE();                // GPIOA时钟 (PA05)
//     __SYSCTRL_GPIOC_CLK_ENABLE();                // GPIOB时钟 (LED)
//     __SYSCTRL_DMA_CLK_ENABLE();                  // DMA时钟
// }


// void FirmwareDelay(uint32_t DlyCnt)
// {
//     volatile uint32_t thisCnt = DlyCnt;
//     while (thisCnt--) { ; }
// }

void InitTick(uint32_t HclkFreq)
{
    SysTick->CTRL = 0;
    SysTick->VAL  = 0; // 清空当前计数值
    SysTick->LOAD = (HclkFreq / 1000U) - 1U;  // 计数从 N-1 递减到0

    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_TICKINT_Msk |
                    SysTick_CTRL_ENABLE_Msk;


    // /* 配置 SysTick 每 1ms 中断一次 */
    // SysTick->LOAD = (HclkFreq / 1000U) - 1U;
    // SysTick->VAL  = 0U;
    // /* 使能 SysTick: 使用内核时钟, 使能中断, 使能计数器 */
    // SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
    //                 SysTick_CTRL_TICKINT_Msk |
    //                 SysTick_CTRL_ENABLE_Msk;
    // /* 注意: 不调用 NVIC_SetPriority, CW32L012 的 SHP 寄存器不可写 */
}


void led_init()
{
    GPIO_InitTypeDef LED_INIT_STRUCTURE;

    __SYSCTRL_GPIOC_CLK_ENABLE();

    LED_INIT_STRUCTURE.Mode = GPIO_MODE_OUTPUT_PP;
    LED_INIT_STRUCTURE.Pins = BSP_LED2_PIN;
    LED_INIT_STRUCTURE.IT = GPIO_IT_NONE;
    GPIO_Init(BSP_LED2_PORT, &LED_INIT_STRUCTURE);
}



void system_init(void)
{
    SYSCTRL_HSI_Enable(SYSCTRL_HSIOSC_DIV1);
    SYSCTRL_SYSCLKSRC_Config(SYSCTRL_SYSCLKSRC_HSI);
    
    SYSCTRL_HCLKPRS_Config(SYSCTRL_HCLK_DIV1);
    SYSCTRL_PCLKPRS_Config(SYSCTRL_PCLK_DIV1);
    SYSCTRL_SWDIO_Config(SYSCTRL_SWDIOEN);
    SYSCTRL_SystemCoreClockUpdate(96000000);
}


void uart_init(uint32_t baudrate)
{
    UART_InitTypeDef uart_init_structure;
    GPIO_InitTypeDef uart_gpio_init_structure;
    __SYSCTRL_UART1_CLK_ENABLE();

    BSP_UART1_RX_PERIPH_CLK_ENABLE();
    BSP_UART1_TX_PERIPH_CLK_ENABLE();

    uart_gpio_init_structure.Mode = GPIO_MODE_OUTPUT_PP;
    uart_gpio_init_structure.Pins = BSP_UART1_RX_PIN;
    uart_gpio_init_structure.IT = GPIO_IT_NONE;
    GPIO_Init(BSP_UART1_RX_PORT, &uart_gpio_init_structure);

    uart_gpio_init_structure.Mode = GPIO_MODE_OUTPUT_PP;
    uart_gpio_init_structure.Pins = BSP_UART1_TX_PIN;
    GPIO_Init(BSP_UART1_TX_PORT, &uart_gpio_init_structure);

    GPIO_SetAlternateFunction(BSP_UART1_RX_PORT, BSP_UART1_RX_PIN, 1);
    GPIO_SetAlternateFunction(BSP_UART1_TX_PORT, BSP_UART1_TX_PIN, 1);

    // PB11_AFx_UART1RXD();
    // PB12_AFx_UART1TXD();

    uart_init_structure.UART_BaudRate = baudrate;
    uart_init_structure.UART_Mode = UART_Mode_Tx | UART_Mode_Rx;
    uart_init_structure.UART_Over = UART_Over_16;
    uart_init_structure.UART_Parity = UART_Parity_No;
    uart_init_structure.UART_Source = UART_Source_PCLK;
    uart_init_structure.UART_StartBit = UART_StartBit_LL;
    uart_init_structure.UART_StopBits = UART_StopBits_1;
    uart_init_structure.UART_UclkFreq = SYSCTRL_GetPClkFreq();
    uart_init_structure.UART_HardwareFlowControl = UART_HardwareFlowControl_None;

    UART_Init(CW_UART1, &uart_init_structure);

    NVIC_SetPriority(UART1_IRQn, 4);
    __NVIC_EnableIRQ(UART1_IRQn);
    UART_ITConfig(CW_UART1, UART_IT_RC, ENABLE);
}

void UART1_IRQHandler(void)
{
    uint8_t rcv_byte = 0;
    if (RESET != UART_GetITStatus(CW_UART1, UART_IT_RC))
    {
        //UART_ReceiveInterrupt(CW_UART1, , uint32_t length)
        rcv_byte = UART_ReceiveData(CW_UART1);
        
        printf("%c", (char)rcv_byte);

        //UART_SendData(CW_UART1, (uint16_t)ch);
        UART_ClearITPendingBit(CW_UART1, UART_IT_RC);
        
    }
}

void bsp_init(void)
{
    BTIM_TimeBaseInitTypeDef btim_init_structure;

    __SYSCTRL_BTIM123_CLK_ENABLE();

    btim_init_structure.BTIM_Prescaler = SYSCTRL_GetPClkFreq() / 1000 - 1;
    btim_init_structure.BTIM_Period = 5000 - 1;
    btim_init_structure.BTIM_CountMode = BTIM_COUNT_MODE_REPETITIVE;
    btim_init_structure.BTIM_Mode = BTIM_MODE_TIMER;

    BTIM_TimeBaseInit(CW_BTIM1, &btim_init_structure);

    BTIM_ITConfig(CW_BTIM1, BTIM_IT_UPDATE, ENABLE);
    BTIM_Cmd(CW_BTIM1, ENABLE);
    BTIM_ClearITPendingBit(CW_BTIM1, BTIM_IT_UPDATE);
    NVIC_EnableIRQ(BTIM1_IRQn);
}

void BTIM1_IRQHandler(void)
{
    if (RESET != BTIM_GetITStatus(CW_BTIM1, BTIM_IT_UPDATE))
    {
        BSP_LED2_TOG();
        BTIM_ClearITPendingBit(CW_BTIM1, BTIM_IT_UPDATE);
    }

}

volatile int a = 11;

int main()
{
    uint32_t i = 0;
    a = 100;
    
    system_init();
    SysTick_Config(SystemCoreClock/ 1000);
    led_init();
    uart_init(115200);
    bsp_init();
    uint32_t f = SYSCTRL_GetHClkFreq();
    
    SEGGER_RTT_Init();
    SEGGER_RTT_printf(0, RTT_CTRL_TEXT_RED"HclkFreq is [%d] hz\r\n", f);
    while(1)
    {

        // SysTickDelay(200000000000);
        // BSP_LED2_TOG();
        SEGGER_RTT_printf(0, "i is [%d]\r\n", i++);
        printf("i is [%u]\r\n", (unsigned int)i++);
        SysTickDelay(500);
    }
}

int __io_putchar(int ch)
{
    UART_SendData(CW_UART1, (uint8_t)ch);
    while(UART_GetFlagStatus(CW_UART1, UART_FLAG_TXE) != SET);
    //UART_ClearFlag(CW_UART1, UART_FLAG_TC);
    return ch;
}


/******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */


// typedef struct {
//     uint8_t *name;
//     uint8_t type;
//     uint8_t flag;
    
// }object_t;

// typedef struct{
//     object_t obj;
//     uint32_t type;
//     void *datd;
// }device_t;



