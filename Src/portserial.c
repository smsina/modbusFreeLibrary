/*
 * FreeModbus Libary: BARE Port
 * Copyright (C) 2006 Christian Walter <wolti@sil.at>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * File: $Id: portserial.c,v 1.1 2006/08/22 21:35:13 wolti Exp $
 */

#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"
#include "main.h"
#define DE_RE_OFF    HAL_GPIO_WritePin(mbDE_GPIO_Port,mbDE_Pin,GPIO_PIN_RESET);
#define DE_RE_ON     HAL_GPIO_WritePin(mbDE_GPIO_Port,mbDE_Pin,GPIO_PIN_SET);
/* ----------------------- static functions ---------------------------------*/
extern UART_HandleTypeDef huart1;

/* ----------------------- Start implementation -----------------------------*/
void
vMBPortSerialEnable( BOOL xRxEnable, BOOL xTxEnable )
{
    /* If xRXEnable enable serial receive interrupts. If xTxENable enable
     * transmitter empty interrupts.
     */
  if (xRxEnable) 
  {
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
    DE_RE_OFF;
  } 
  else 
  {
    __HAL_UART_DISABLE_IT(&huart1, UART_IT_RXNE);
  }

  if (xTxEnable) 
  {
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_TXE);
    DE_RE_ON;
  } 
	else 
  {
    __HAL_UART_DISABLE_IT(&huart1, UART_IT_TXE);
  }
}

BOOL
xMBPortSerialInit( UCHAR ucPORT, ULONG ulBaudRate, UCHAR ucDataBits, eMBParity eParity )
{
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.StopBits = UART_STOPBITS_1;
  
  switch (ucPORT) {
  case 0:
    huart1.Instance = USART1;
    break;
  case 1:
    huart1.Instance = USART1;
    break;
  case 2:
    huart1.Instance = USART1;
    break;
  default:
    return FALSE;
  }

	if (eParity > 0)
		ucDataBits = 9;
	else
		ucDataBits = 8;
	
  huart1.Init.BaudRate = ulBaudRate;

  switch (ucDataBits) {
    case 8:
      huart1.Init.WordLength = UART_WORDLENGTH_8B;
      break;
    case 9:
      huart1.Init.WordLength = UART_WORDLENGTH_9B;
      break;
    default:
      return FALSE;
  }

  switch (eParity) {
  case MB_PAR_NONE:
    huart1.Init.Parity = UART_PARITY_NONE;
    break;
  case MB_PAR_EVEN:
    huart1.Init.Parity = UART_PARITY_EVEN;
    break;
  case MB_PAR_ODD:
    huart1.Init.Parity = UART_PARITY_ODD;
    break;
  default:
    return FALSE;
  }
	
	huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  //huart3.Init.ClockPrescaler = UART_PRESCALER_DIV4;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  HAL_UART_Init(&huart1);
	
	
  DE_RE_ON;
  return 1;
}

BOOL
xMBPortSerialPutByte( CHAR ucByte )
{
    /* Put a byte in the UARTs transmit buffer. This function is called
     * by the protocol stack if pxMBFrameCBTransmitterEmpty( ) has been
     * called. */
    huart1.Instance->TDR = ucByte;
    return TRUE;
}

BOOL
xMBPortSerialGetByte( CHAR * pucByte )
{
    /* Return the byte in the UARTs receive buffer. This function is called
     * by the protocol stack after pxMBFrameCBByteReceived( ) has been called.
     */
    *pucByte = huart1.Instance->  RDR;
    return TRUE;
}

/* Create an interrupt handler for the transmit buffer empty interrupt
 * (or an equivalent) for your target processor. This function should then
 * call pxMBFrameCBTransmitterEmpty( ) which tells the protocol stack that
 * a new character can be sent. The protocol stack will then call 
 * xMBPortSerialPutByte( ) to send the character.
 */
BOOL UART_IRQ_Handler(USART_TypeDef * usart) 
{
		
   uint32_t isrflags   = huart1.Instance->ISR;
   uint32_t cr1its     = huart1.Instance->CR1;
   uint32_t cr3its     = huart1.Instance->CR3;
  
  if (usart == huart1.Instance) 
	{
    if((__HAL_UART_GET_FLAG(&huart1, UART_IT_RXNE) != RESET) && (__HAL_UART_GET_IT_SOURCE(&huart1, UART_IT_RXNE) != RESET)) {
    //if(((isrflags & USART_ISR_RXNE_RXFNE) != RESET) && ((cr1its & USART_CR1_RXNEIE) != RESET)){
    	pxMBFrameCBByteReceived();
      __HAL_UART_FLUSH_DRREGISTER(&huart1);
      
      return TRUE;
    }
    if((__HAL_UART_GET_FLAG(&huart1, UART_IT_TXE) != RESET) &&(__HAL_UART_GET_IT_SOURCE(&huart1, UART_IT_TXE) != RESET)) {
    //if(((isrflags & USART_ISR_TXE_TXFNF) != RESET) && ((cr1its & USART_CR1_TXEIE) != RESET)){
    pxMBFrameCBTransmitterEmpty();
      return TRUE;
    }
  }
	

  return FALSE;
}
