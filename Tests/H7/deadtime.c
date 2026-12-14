#include <assert.h>
#include "stm32h7xx_ll_tim.h"

/* Decode the four DTG ranges in units of tDTS. */
static uint32_t ticks(uint32_t dtg)
{
  if (dtg < 128U) return dtg;
  if (dtg < 192U) return (64U + (dtg & 63U)) * 2U;
  if (dtg < 224U) return (32U + (dtg & 31U)) * 8U;
  return (32U + (dtg & 31U)) * 16U;
}

int main(void)
{
  for (uint32_t dtg = 0U; dtg < 256U; ++dtg)
  {
    uint32_t ns = ticks(dtg) * 8000U;
    assert(__LL_TIM_CALC_DEADTIME(500000U, LL_TIM_CLOCKDIVISION_DIV4, ns) == dtg);
    ns = ticks(dtg) * 10U;
    assert(__LL_TIM_CALC_DEADTIME(100000000U, LL_TIM_CLOCKDIVISION_DIV1, ns) == dtg);
  }
  return 0;
}
