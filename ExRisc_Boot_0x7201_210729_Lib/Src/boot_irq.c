/* **************************************************************************
 File Name	: 	Boot_Irq.c
 Description:	EN772/801 - Interrupt setting
 Designer	:	Lee, Gyuhong
 Date		:	20. 12. 01
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */

#include "boot_main.h"

void InitIrq(void)
{
	//TxStrNoIRQ("IRQ Init...", 0, 0);

	//----------------------------------------------------------------------------------------
	// Interrupt handler initialize
	extern void IntIsp(void);
	IntInit((void*)IntIsp);

	//----------------------------------------------------------------------------------------
	// Isr registration
 #if BootECM_DebugOn
	IntAdd(IRQ_UART	, (void*)IsrUart,  0);
 #endif
	IntAdd(IRQ_TIMER, (void*)IsrTimer, 0);
//	IntAdd(IRQ_GPIO	 ,(void*)IsrGpio,  0);

#if(model_I2C_CH1_Mode==1)
	IntAdd(IRQ_I2C	 ,(void*)IsrI2c,  0);
#endif

	//----------------------------------------------------------------------------------------
	// Irq enable
	IrqEnable(IRQ_UART );
	IrqEnable(IRQ_TIMER);
//	IrqEnable(IRQ_GPIO);

#if(model_I2C_CH1_Mode==1)
	IrqEnable(IRQ_I2C	);
#endif

	//----------------------------------------------------------------------------------------
	// Global interrupt enable
	InitEnaIrq();

}