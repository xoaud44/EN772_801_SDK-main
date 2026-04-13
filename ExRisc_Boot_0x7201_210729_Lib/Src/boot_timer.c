/*****************************************
*****************************************/
#include "boot_main.h"

//----------------------------------------------------------------------------------------
// Tick Timer Isr
#if BOOT_TEST_MODE == 1
volatile UINT gnIsrTickOn = 0;
volatile UINT gnIsrTick = 0;

void ISPM0 IsrTick(void)
{
	gnIsrTickOn++;
	gnIsrTick++;
}
#else
void ISPM0 IsrTick(void)
{

}
#endif

//----------------------------------------------------------------------------------------
// Timer Isr
#if BOOT_TEST_MODE == 1
volatile UINT gnIsrTimer0 = 0;
volatile UINT gnIsrTimerX = 0;
#endif

//PCHAN 21.1.29 timer settings
void InitTimer(void)
{

		TIM_CH0_DIV = TIMER0_CLKDIV;		// (MCLK/2) / (TIM_CH0_DIV+1) = counter/sec
		TIM_CH0_LMT = TIMER0_LIMIT;
		TIM_CH0_TRIG = TIMER0_LIMIT - 1;

		TIM_CH0_EN = 1;
		TIM_CH0_PWM_EN = 0;
		TIM_CH0_IRQ_EN = 0;


#if (model_Lens == 1)
		// for TowMotor
		TIM_CH1_DIV = TIMER1_CLKDIV;		// (MCLK/2) / (TIM_CH0_DIV+1) = counter/sec
		TIM_CH1_LMT = TIMER1_LIMIT;
		TIM_CH1_TRIG = TIMER1_LIMIT - 1;

		TIM_CH1_EN = 1;
		TIM_CH1_PWM_EN = 0;
		TIM_CH1_IRQ_EN = 0;

#endif

		TIM_CH2_DIV = TIMER2_CLKDIV;		// (MCLK/2) / (TIM_CH0_DIV+1) = counter/sec
		TIM_CH2_LMT = TIMER2_LIMIT;
		TIM_CH2_TRIG = TIMER2_LIMIT - 1;

		TIM_CH2_EN = 1;
		TIM_CH2_PWM_EN = 0;
		TIM_CH2_IRQ_EN = 0;

		TIM_CH3_DIV = TIMER3_CLKDIV;		// (MCLK/2) / (TIM_CH0_DIV+1) = counter/sec
		TIM_CH3_LMT = TIMER3_LIMIT;
		TIM_CH3_TRIG = TIMER3_LIMIT - 1;

		TIM_CH3_EN = 1;
		TIM_CH3_PWM_EN = 0;
		TIM_CH3_IRQ_EN = 0;

		TIM_CH4_DIV = TIMER4_CLKDIV;		// (MCLK/2) / (TIM_CH0_DIV+1) = counter/sec
		TIM_CH4_LMT = TIMER4_LIMIT;
		TIM_CH4_TRIG = TIMER4_LIMIT - 1;

		TIM_CH4_EN = 1;
		TIM_CH4_PWM_EN = 0;
		TIM_CH4_IRQ_EN = 0;

		TIM_CH5_DIV = TIMER5_CLKDIV;		// (MCLK/2) / (TIM_CH0_DIV+1) = counter/sec
		TIM_CH5_LMT = TIMER5_LIMIT;
		TIM_CH5_TRIG = TIMER5_LIMIT - 1;

		TIM_CH5_EN = 1;
		TIM_CH5_PWM_EN = 0;
		TIM_CH5_IRQ_EN = 0;


}


void ISPM0 Tm0_Func(void)
{
}

void ISPM0 Tm1_Func(void)
{
}

void ISPM0 Tm2_Func(void)
{
}

void ISPM0 Tm3_Func(void)
{
#if BOOT_TEST_MODE == 1
	gnIsrTimer0++;
#endif
}

void ISPM0 Tm4_Func(void)
{
}

void ISPM0 Tm5_Func(void)
{
}

void ISPM0 IsrTimer(void)
{
	UINT i;
	const BYTE bTIMER_IRQ = _rd8(TIMER_REG_BASE+3) & 0x3F;	// Default Byte Ordering is MSB(Most Significant Byte)

	for(i=0; i<TIMER_NUM; i++)
	{
		const BYTE bTimerBit = (0x1<<(TIMER_NUM-1-i));

		if( bTIMER_IRQ&bTimerBit ) {
			_rd8(TIMER_REG_BASE+2) |= bTimerBit;			// Default Byte Ordering is MSB(Most Significant Byte)

			switch (i) {
				case 0 : Tm0_Func(); break;	// Timer0 Interrupt Function Call
				case 1 : Tm1_Func(); break;	// Timer1 Interrupt Function Call
				case 2 : Tm2_Func(); break;	// Timer2 Interrupt Function Call
				case 3 : Tm3_Func(); break;	// Timer3 Interrupt Function Call
				case 4 : Tm4_Func(); break;	// Timer3 Interrupt Function Call
				case 5 : Tm5_Func(); break;	// Timer3 Interrupt Function Call
			}

		  #if BOOT_TEST_MODE == 1
			if(i != 3) gnIsrTimerX++;
		  #endif
		}
	}
}

