/********************************** (C) COPYRIGHT *******************************
* File Name          : ch32v30x_it.c
* Author             : WCH
* Version            : V1.0.0
* Date               : 2024/03/06
* Description        : Main Interrupt Service Routines.
*********************************************************************************
* Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/
#include "ch32v30x_it.h"

void NMI_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void HardFault_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

/*********************************************************************
 * @fn      NMI_Handler
 *
 * @brief   This function handles NMI exception.
 *
 * @return  none
 */
void NMI_Handler(void)
{
  while (1)
  {
  }
}

/*********************************************************************
 * @fn      HardFault_Handler
 *
 * @brief   This function handles Hard Fault exception.
 *
 * @return  none
 */
void HardFault_Handler(void)
{
  NVIC_SystemReset();
  while (1)
  {
  }
}


// 引入在 main.c 中定义的全局变量
extern volatile uint32_t os_tick;

/*
 * SysTick 中断服务函数
 * 注意：__attribute__((interrupt("WCH-Interrupt-fast"))) 
 * 这是沁恒青稞 RISC-V 核心特有的“快速硬件压栈中断”声明语法，必须加上。
 */
__attribute__((interrupt("WCH-Interrupt-fast")))
void SysTick_Handler(void) {
    // 1. 清除 SysTick 的中断标志位 (如果不清零，系统会一直卡在中断里)
    SysTick->SR = 0; 
    
    // 2. 心跳计数值加 1
    os_tick++;
    
    // [预留位置]：未来你的操作系统任务调度器 (Scheduler) 将在这里被呼叫
    // 例如：os_time_tick();
}