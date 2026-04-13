/* **************************************************************************
 File Name	: 	Boot_gpio.c
 Description:	EN772/801 - GPIO device driver
 Designer	:	Lee, Gyuhong
 Date		:	20. 12. 01
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */

#include "boot_main.h"

void ISPM0 IsrGpio(void)
{
	int		i;

	for(i=0; i<GPIO_NUM; i++)
	{
		if( GPIO_IRQ & (0x00000001L << i) )
		{
			GPIO_IRQ_CLR = (0x00000001L << i);						// Irq clear
		}
	}
}
