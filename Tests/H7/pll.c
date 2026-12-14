#include <assert.h>
#include "stm32h7xx_hal.h"

/* Redirect the driver's register reads to a local RCC instance. */
static RCC_TypeDef regs;
#undef RCC
#define RCC (&regs)
#include "stm32h7xx_hal_rcc_ex.c"

int main(void)
{
  RCC_PeriphCLKInitTypeDef cfg = {0};

  for (uint32_t mode = 0U; mode < 4U; ++mode)
  {
    regs.PLLCFGR = ((mode & 1U) ? RCC_PLLCFGR_PLL2FRACEN : 0U) |
                   ((mode & 2U) ? RCC_PLLCFGR_PLL3FRACEN : 0U);
    for (uint32_t i = 0U; i < 8192U; ++i)
    {
      regs.PLL2FRACR = i << 3;
      regs.PLL3FRACR = (8191U - i) << 3;
      cfg.PLL2.PLL2FRACN = 123U;
      cfg.PLL3.PLL3FRACN = 456U;
      HAL_RCCEx_GetPeriphCLKConfig(&cfg);
      assert(cfg.PLL2.PLL2FRACN == ((mode & 1U) ? i : 0U));
      assert(cfg.PLL3.PLL3FRACN == ((mode & 2U) ? 8191U - i : 0U));
    }
  }
  return 0;
}
