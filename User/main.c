/********************************** (C) COPYRIGHT *******************************
* File Name          : main.c
* Author             : WCH
* Version            : V1.0.0
* Date               : 2021/06/06
* Description        : Main program body.
*********************************************************************************
* Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/

/*
 *@Note
 USART Print debugging routine:
 USART1_Tx(PA9).
 This example demonstrates using USART1(PA9) as a print debug port output.

*/

#include "debug.h"


/* Global typedef */

/* Global define */

/* Global Variable */


/*********************************************************************
 * @fn      main
 *
 * @brief   Main program.
 *
 * @return  none
 */
volatile uint32_t os_tick = 0;
/*
 * 2. SysTick 初始化函数
 * 配置定时器每 1ms 触发一次中断
 */
void os_tick_init(void) {
    // SystemCoreClock 是系统主频，CH32V307 默认通常是 144MHz (144,000,000)
    // 除以 1000，代表 1ms 需要计数的次数
    uint32_t ticks_per_ms = SystemCoreClock / 1000;
    
    // 配置沁恒微处理器的 SysTick 寄存器
    SysTick->CTLR = 0;               // 关闭定时器，准备配置
    SysTick->SR = 0;                 // 清除状态标志
    SysTick->CNT = 0;                // 当前计数值清零
    SysTick->CMP = ticks_per_ms;     // 设置比较值 (达到这个值就触发中断)
    
    // 0xF 代表：开启定时器(位0) | 允许中断(位1) | 自动重装载(位2) | 使用HCLK作为时钟源(位3)
    SysTick->CTLR = 0xF;             
    
    // 在中断向量控制器(NVIC)中开启 SysTick 中断通道
    NVIC_EnableIRQ(SysTicK_IRQn);
}

int main(void) {
    // MRS 默认的初始化代码
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    SystemCoreClockUpdate();
    Delay_Init();
    USART_Printf_Init(115200); // 初始化串口打印，波特率 115200
    
    printf("SystemClk:%d\r\n", SystemCoreClock);
    printf("SmartHomeOS Booting...\r\n");

    // 3. 调用心跳初始化函数
    os_tick_init();

    while(1) {
        // 4. 在主循环中验证心跳是否在跳动
        // 暂时使用 MRS 官方的死延时函数，每隔 1 秒打印一次心跳值
        printf("Current OS Tick: %d\r\n", os_tick);
        Delay_Ms(1000); 
    }
}

