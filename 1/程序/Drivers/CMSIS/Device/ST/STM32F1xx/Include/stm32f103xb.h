/**
  ******************************************************************************
  * @file    stm32f103xb.h
  * @brief   Local compatibility shim for projects that only bundle stm32f103xe.h.
  *
  *          This project vendors an incomplete STM32F1 CMSIS device header set:
  *          stm32f103xe.h is present, but stm32f103xb.h is missing. To keep the
  *          F103C8-targeted build moving, we temporarily reuse the xe device
  *          definitions as a superset during compilation.
  *
  *          Note: this is a build-compatibility workaround, not a statement that
  *          STM32F103xB and STM32F103xE are hardware-identical.
  ******************************************************************************
  */

#ifndef __STM32F103xB_H
#define __STM32F103xB_H

#include "stm32f103xe.h"

#endif /* __STM32F103xB_H */
