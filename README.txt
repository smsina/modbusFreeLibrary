FreeModbus Library Documentation
===========================

This documentation covers the FreeModbus library implementation, which provides Modbus protocol support for embedded systems.

Core Components
-------------

Protocol Implementation:
* mb.h / mb.c: Core Modbus protocol implementation
* mbproto.h: Protocol definitions and data structures
* mbframe.h: Frame handling interface
* mbconfig.h: Library configuration options

Transport Modes
-------------

1. RTU Mode
   * mbrtu.h / mbrtu.c: RTU transmission mode implementation
   * mbcrc.h / mbcrc.c: CRC calculation utilities

2. ASCII Mode
   * mbascii.h / mbascii.c: ASCII transmission mode implementation

3. TCP Mode
   * mbtcp.h / mbtcp.c: TCP/IP implementation

Function Codes
-------------
* mbfunc.h: Common function code definitions
* mbfunccoils.c: Coil handling functions
* mbfuncdisc.c: Discrete input functions
* mbfuncholding.c: Holding register functions
* mbfuncinput.c: Input register functions
* mbfuncdiag.c: Diagnostic functions
* mbfuncother.c: Other Modbus functions

Port Layer
---------
* mbport.h: Hardware abstraction layer interface
* port.h: Platform-specific definitions
* portserial.c: Serial communication implementation
* porttimer.c: Timer functionality
* portevent.c: Event handling

Utilities
--------
* mbutils.h / mbutils.c: Helper functions
* additionalfunctions.c: Extended functionality

Key Features
-----------
1. Support for multiple Modbus transport modes (RTU, ASCII, TCP)
2. Comprehensive function code implementation
3. Platform-independent design
4. Hardware abstraction layer for easy porting
5. CRC checking and validation
6. Event-driven architecture

Directory Structure
-----------------
Inc/
    Contains all header files (.h) defining the interfaces and configurations

Src/
    Contains all source files (.c) with the actual implementations

Note: This is a modular library designed for embedded systems with focus on
portability and efficiency. The port layer (port.h, portserial.c, porttimer.c,
portevent.c) should be modified according to your specific hardware platform.

Usage Guide
----------
To properly implement the FreeModbus library in your application, follow these essential steps:

1. Initialization
   * First, initialize the ModBus library using the initialization function
   * Configure the necessary parameters (mode, address, port, etc.)

2. Enable ModBus
   * After initialization, the ModBus stack must be explicitly enabled
   * This activates the communication interface

3. Polling Implementation
   * The MBPoll() function must be called regularly to handle ModBus events
   * Implementation options:
     - In the main while(1) loop
     - In a SYSTICK timer callback
     - In a dedicated task (for RTOS-based systems)
   
Example implementation:
```c
int main(void)
{
    // Initialize ModBus with RTU mode, address 1, port 2, baud 9600
    eMBInit(MB_RTU, 1, 2, 9600, MB_PAR_NONE);
    
    // Enable ModBus stack
    eMBEnable();
    
    // Main application loop
    while(1)
    {
        // Must be called periodically to handle ModBus events
        eMBPoll();
        
        // Your application code here
    }
}
```

Note: The polling frequency affects the responsiveness of the ModBus communication.
Ensure that MBPoll() is called frequently enough to meet your application's timing requirements.

Interrupt Handlers
----------------
The library requires proper setup of interrupt handlers for timer and UART:

1. Timer Interrupt
   * The mbTIM6_IRQHandler() function must be called within the timer's ISR
   * Example implementation:
```c
void TIM6_IRQHandler(void)
{
    if (TIM6->SR & TIM_SR_UIF)
    {
        mbTIM6_IRQHandler();
        TIM6->SR &= ~TIM_SR_UIF;  // Clear interrupt flag
    }
}
```

2. UART Interrupt
   * The UART_IRQ_Handler function must be called within the UART's ISR
   * Example implementation:
```c
void USART2_IRQHandler(void)
{
    UART_IRQ_Handler(huart2.Instance);
}
```

Note: The specific timer (TIM6 in this example) and UART (USART2 in this example) 
may vary depending on your hardware configuration. Adjust the interrupt handler 
names and register access according to your specific microcontroller.