/*- Guard -------------------------------------------------------------------*/
#ifndef _DAP_CONFIG_H_
#define _DAP_CONFIG_H_

/*- Includes ----------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdalign.h>

#include "samd21.h"

#include "hal_gpio.h"
#include "util.h"

/*- Definitions -------------------------------------------------------------*/
// #define DAP_CONFIG_ENABLE_JTAG

#define DAP_CONFIG_DEFAULT_PORT        DAP_PORT_SWD
#define DAP_CONFIG_DEFAULT_CLOCK       1000000 // Hz

#define DAP_CONFIG_PACKET_SIZE         64
#define DAP_CONFIG_PACKET_COUNT        1

#define DAP_CONFIG_JTAG_DEV_COUNT      8

// DAP_CONFIG_PRODUCT_STR must contain "CMSIS-DAP" to be compatible with the standard
#define DAP_CONFIG_VENDOR_STR          "Judd Foster"
#define DAP_CONFIG_PRODUCT_STR         "SFURS Motherboard"
#define DAP_CONFIG_SER_NUM_STR         "000001"
#define DAP_CONFIG_CMSIS_DAP_VER_STR   "1.0.0"

//#define DAP_CONFIG_RESET_TARGET_FN     target_specific_reset_function
//#define DAP_CONFIG_VENDOR_FN           vendor_command_handler_function

// Attribute to use for performance-critical functions
#define DAP_CONFIG_PERFORMANCE_ATTR    __attribute__((section(".ramfunc")))

// A value at which dap_clock_test() produces 1 kHz output on the SWCLK pin
#define DAP_CONFIG_DELAY_CONSTANT      4700

// A threshold for switching to fast clock (no added delays)
// This is the frequency produced by dap_clock_test(1) on the SWCLK pin
#define DAP_CONFIG_FAST_CLOCK          3600000 // Hz

// JTAG doesn't work...
HAL_GPIO_PIN(SWCLK_TCK,    A, 6)
HAL_GPIO_PIN(SWDIO_TMS,    A, 5)
HAL_GPIO_PIN(TDI,          A, 12) // not connected
HAL_GPIO_PIN(TDO,          A, 13) // not connected
HAL_GPIO_PIN(nTRST,        A, 16) // not connected
HAL_GPIO_PIN(nRESET,       A, 4)

HAL_GPIO_PIN(LED,          B, 0)

/*- Types -------------------------------------------------------------------*/

/*- Macros ------------------------------------------------------------------*/

/*- Constants ---------------------------------------------------------------*/

/*- Variables ---------------------------------------------------------------*/

/*- Prototypes --------------------------------------------------------------*/

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_SWCLK_TCK_write(int value)
{
  HAL_GPIO_SWCLK_TCK_write(value);
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_SWDIO_TMS_write(int value)
{
  HAL_GPIO_SWDIO_TMS_write(value);
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_TDI_write(int value)
{
  HAL_GPIO_TDI_write(value);
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_TDO_write(int value)
{
  HAL_GPIO_TDO_write(value);
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_nTRST_write(int value)
{
  // Added
  HAL_GPIO_nTRST_write(value);
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_nRESET_write(int value)
{
  // Small change to use open-drain output instead of push-pull
  // Reset pin is PA4, external 1k pullup exists in the circuit so disabling
  // the output buffer is enough to pull the pin high
  if (value == 0)
  {
    PORT->Group[0].DIRSET.reg = (1 << 4);
    PORT->Group[0].OUTCLR.reg = (1 << 4);
  }
  else
  {
    PORT->Group[0].DIRSET.reg = (0 << 4);
  }
  // HAL_GPIO_nRESET_write(value);
}

//-----------------------------------------------------------------------------
INLINE int DAP_CONFIG_SWCLK_TCK_read(void)
{
  return HAL_GPIO_SWCLK_TCK_read();
}

//-----------------------------------------------------------------------------
INLINE int DAP_CONFIG_SWDIO_TMS_read(void)
{
  return HAL_GPIO_SWDIO_TMS_read();
}

//-----------------------------------------------------------------------------
INLINE int DAP_CONFIG_TDO_read(void)
{
  return HAL_GPIO_TDO_read();
}

//-----------------------------------------------------------------------------
INLINE int DAP_CONFIG_TDI_read(void)
{
  return HAL_GPIO_TDI_read();
}

//-----------------------------------------------------------------------------
INLINE int DAP_CONFIG_nTRST_read(void)
{
  return 0;
}

//-----------------------------------------------------------------------------
INLINE int DAP_CONFIG_nRESET_read(void)
{
  return HAL_GPIO_nRESET_read();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_SWCLK_TCK_set(void)
{
  HAL_GPIO_SWCLK_TCK_set();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_SWCLK_TCK_clr(void)
{
  HAL_GPIO_SWCLK_TCK_clr();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_SWDIO_TMS_in(void)
{
  HAL_GPIO_SWDIO_TMS_in();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_SWDIO_TMS_out(void)
{
  HAL_GPIO_SWDIO_TMS_out();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_SETUP(void)
{
  HAL_GPIO_SWCLK_TCK_in();
  HAL_GPIO_SWDIO_TMS_in();
  HAL_GPIO_nRESET_in();
  HAL_GPIO_TDO_in();
  HAL_GPIO_TDI_in();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_DISCONNECT(void)
{
  HAL_GPIO_SWCLK_TCK_in();
  HAL_GPIO_SWDIO_TMS_in();
  HAL_GPIO_nRESET_in();
  HAL_GPIO_TDO_in();
  HAL_GPIO_TDI_in();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_CONNECT_SWD(void)
{
  HAL_GPIO_SWDIO_TMS_out();
  HAL_GPIO_SWDIO_TMS_set();

  HAL_GPIO_SWCLK_TCK_out();
  HAL_GPIO_SWCLK_TCK_set();

  HAL_GPIO_nRESET_out();
  HAL_GPIO_nRESET_set();

  HAL_GPIO_TDO_in();
  HAL_GPIO_TDI_in();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_CONNECT_JTAG(void)
{
  HAL_GPIO_SWDIO_TMS_out();
  HAL_GPIO_SWDIO_TMS_set();

  HAL_GPIO_SWCLK_TCK_out();
  HAL_GPIO_SWCLK_TCK_set();

  HAL_GPIO_TDO_in();

  HAL_GPIO_TDI_out();
  HAL_GPIO_TDI_set();

  HAL_GPIO_nRESET_out();
  HAL_GPIO_nRESET_set();
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_LED(int index, int state)
{
  if (index == 0)
    HAL_GPIO_LED_write(!state);
}

//-----------------------------------------------------------------------------
INLINE void DAP_CONFIG_DELAY(uint32_t cycles)
{
  asm volatile (
    "1: sub %[cycles], %[cycles], #1 \n"
    "   bne 1b \n"
    : [cycles] "+l"(cycles)
  );
}

#endif // _DAP_CONFIG_H_
