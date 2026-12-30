#include <main.h>
#include <stm32u5g9j_discovery_lcd.h>
#include <stm32u5g9j_discovery_ts.h>

// slint-stm32.h uses the names from the STM32H7:
// - the name of this function has a typo there
#define BSP_LCD_Relaod BSP_LCD_Reload
// - the STM32U5 has no data cache in front of its internal RAM
static inline void SCB_CleanDCache_by_Addr(uint32_t *, int32_t) {}
// - BSP_TS_GetState() reports no touch until the touch controller has a new
//   sample, which would look like lifting the finger. Keep the last sample instead.
static int32_t get_touch_state(uint32_t instance, TS_State_t *state) {
  static TS_State_t last{};
  auto *touch = static_cast<GT911_Object_t *>(Ts_CompObj[instance]);
  uint8_t status = 0;
  if (gt911_read_reg(&touch->Ctx, GT911_TD_STAT_REG, &status, 1) == GT911_OK &&
      (status & GT911_TD_STATUS_BIT_BUFFER_STAT)) {
    BSP_TS_GetState(instance, &last);
  }
  *state = last;
  return BSP_ERROR_NONE;
}
#define BSP_TS_GetState get_touch_state
#include <slint-stm32.h>

#include "app-window.h"

extern "C" int appmain(void) {
  if (BSP_LCD_InitEx(0, LCD_ORIENTATION_LANDSCAPE, LCD_PIXEL_FORMAT_RGB565,
                     LCD_DEFAULT_WIDTH, LCD_DEFAULT_HEIGHT) != 0) {
    Error_Handler();
  }

  // Slint waits for the interrupt that tells when the display shows a new frame
  HAL_NVIC_SetPriority(LTDC_IRQn, 15, 0);
  HAL_NVIC_EnableIRQ(LTDC_IRQn);

  BSP_LCD_DisplayOn(0);
  BSP_LCD_SetActiveLayer(0, 0);
  BSP_LCD_SetBrightness(0, 100);

  TS_Init_t hTS;
  hTS.Width = LCD_DEFAULT_WIDTH;
  hTS.Height = LCD_DEFAULT_HEIGHT;
  hTS.Orientation = TS_SWAP_NONE;
  hTS.Accuracy = 0;
  if (BSP_TS_Init(0, &hTS) != 0) {
    Error_Handler();
  }

  slint_stm32_init(SlintPlatformConfiguration());

  auto app_window = AppWindow::create();

  app_window->on_request_increase_value(
      [&] { app_window->set_counter(app_window->get_counter() + 1); });

  app_window->run();

  return 0;
}
