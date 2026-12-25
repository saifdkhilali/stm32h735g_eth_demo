/*********************************************************************
*                   (c) SEGGER Microcontroller GmbH                  *
*                        The Embedded Experts                        *
*                           www.segger.com                           *
**********************************************************************
*                                                                    *
*        SEGGER RTT * Real Time Transfer for embedded targets        *
*                  https://github.com/SEGGERMicro/RTT                *
*                                                                    *
**********************************************************************

---------------------------END-OF-HEADER------------------------------
Purpose : User configuration file for RTT.
          For available configuration,
          refer to SEGGER_RTT_ConfDefaults.h.

----------------------------------------------------------------------
*/

#ifndef SEGGER_RTT_CONF_H
#define SEGGER_RTT_CONF_H

// STM32H735: use the C implementation and keep the Cortex-M7 memory barrier.
#define RTT_USE_ASM 0
#define RTT__DMB() __asm volatile ("dmb sy" ::: "memory");



/*********************************************************************
*
*       Defines, configurable
*
**********************************************************************
*/

#endif
/*************************** End of file ****************************/
