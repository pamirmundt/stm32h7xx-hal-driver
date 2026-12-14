#include "stm32h7xx.h"

_Static_assert(TIM1_UP_TIM10_IRQn == TIM1_UP_IRQn, "TIM1 update IRQ");

/* The startup vector references the canonical handler name. */
void TIM1_UP_TIM10_IRQHandler(void)
{
}

extern void TIM1_UP_IRQHandler(void);

int main(void)
{
  TIM1_UP_IRQHandler();
  return 0;
}
