#include <assert.h>
#include "stm32h7xx_hal.h"

static void clear_flag(SPI_HandleTypeDef *hspi, int mode_fault)
{
  if (mode_fault)
    __HAL_SPI_CLEAR_MODFFLAG(hspi);
  else
    __HAL_SPI_CLEAR_OVRFLAG(hspi);
}

int main(void)
{
  SPI_TypeDef regs = {0};
  SPI_HandleTypeDef hspi = {.Instance = &regs};

  clear_flag(&hspi, 1);
  assert(regs.IFCR == SPI_IFCR_MODFC);
  regs.IFCR = 0U;
  clear_flag(&hspi, 0);
  assert(regs.IFCR == SPI_IFCR_OVRC);
  return 0;
}
