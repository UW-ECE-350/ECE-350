/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h> //You are permitted to use this library, but currently only printf is implemented. Anything else is up to you!
#include <common.h>
uint32_t * stackptr;
void start_thread(uint32_t* stackptr){
	__asm("	LDMIA r0!, {r4-r11}");
	__asm("	MSR PSP, r0");
	__asm("	MOV   lr, #0xFFFFFFFD");
	__asm("	BX lr");
}
/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler_Main( unsigned int *svc_args )
 {
   unsigned int svc_number;

   /*
   * Stack contains:
   * r0, r1, r2, r3, r12, r14, the return address and xPSR
   * First argument (r0) is svc_args[0]
   */
   svc_number = ( ( char * )svc_args[ 6 ] )[ -2 ] ;
   switch( svc_number )
   {
     case 0:  /* EnablePrivilegedMode */
       __set_CONTROL( __get_CONTROL( ) & ~CONTROL_nPRIV_Msk ) ;
       break;
     case 1: /*Create a thread*/
    	 start_thread(stackptr);
    	 break;
     default:    /* unknown SVC */
   	  printf("SVC number: %u\r\n", svc_number);
       break;
   }
 }

/**
 * @brief The simple function that the thread runs
 * @retval None
 */

void print_continuously(void){
	while(1){
		printf("Thread!\r\n");
	}
}

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* MCU Configuration: Don't change this or the whole chip won't work!*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  /* MCU Configuration is now complete. Start writing your code below this line */

  uint32_t* MSP_INIT_VAL = *(uint32_t**)0x0;
  stackptr = (uint32_t*)((char*)(MSP_INIT_VAL) - MAIN_STACK_SIZE);

  *(--stackptr) = 1 << 24; //This is xPSR, should be Thumb mode, xPSR is the program status register
  *(--stackptr) = (uint32_t)print_continuously; // this is the function name, the thread function
  // this loop fills up the stack with an arbitrary value
  for (int i =0; i < 14; ++i){
	  *(--stackptr) = 0xA;
  }
  __asm("SVC #1");
/* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
	  //printf("Hello, world!\r\n");
    /* USER CODE BEGIN 3 */
  }


  /* USER CODE END 3 */
}

