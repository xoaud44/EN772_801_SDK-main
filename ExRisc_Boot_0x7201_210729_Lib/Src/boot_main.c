/* **************************************************************************
 File Name	: 	boot_main.c
 Description:	Boot function
 Designer	:	Kim, Sunghoon
 Date		:	14. 8. 8
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */

#include "boot_main.h"

__attribute__((section(".flagdata"))) const char DummyStr[] = "flag";	// for Erase 0 ~ 3 Sectors

//--------------------------------------------------------------------------------
void InitBoot(void)
{
	// Init ISP
	// Enable IC & DC
	cache_init();

	// Section Initilize
#if model_Ram == 1
	_ResetSectInit();
	_DataSectInit();
	_BssSectInit();
#endif

	//---------------------------
	// Init CPU - 1
	extern void InitCpu(void);
	InitCpu();

	extern void InitPeri(void);
	InitPeri();

	//---------------------------
	// InitUart

	UART0_CLKDIV = UB_INIT;
	UART1_CLKDIV = UB_INIT1;

  #if BootECM_DebugOn
	UART0_RX_IRQ_EN = 1;
	UartBufInit();
  #endif

  	//---------------------------
	// InitI2c
  	InitI2c();

    extern void InitIsp(void);
	InitIsp();
}
//--------------------------------------------------------------------------------

//*******************************************************************************
// Main Top
//*******************************************************************************
int main(void)
{
    InitBoot();

	OsdClearAll(); //PCHAN 21.1.29 clear font before download
 //-------------------------------------------------------------
  #if BootECM_DebugOn
     extern void _UartComm_(void);
     TxStrNoIRQ("----- Into Boot ECM DebugMode -----", 0, 0);
     InitIrq();

     while(1)	_UartComm_();
  #endif
 //-------------------------------------------------------------

	SetWaitTimeOffset(MCLK, 1);		// It must be run prior to InitTickTimer(), Must be 'model_Ram = 1'

	// for Timer
//	TIM_CH3_DIV = TIMERx_CLKDIV;		// (MCLK/2) / (TIM_CH0_DIV+1) = counter/sec
//	TIM_CH3_LMT = TIMERx_LIMIT;
//	TIM_CH3_TRIG = TIMERx_LIMIT - 1;
//
//	TIM_CH3_EN = 1;
//	TIM_CH3_PWM_EN = 0;
//	TIM_CH3_IRQ_EN = 1;

	InitIrq();						// for IRQ

	WaitUs(100);

   	if(UART_DownloadOn())		UART_Download();
	else if(ExUccDownloadOn())  ExUccDownload(); // 180129 PCB : EX-SDI UCC Download

	//----------------------------------------------------------------------------------------
	// Serial Flash Test
	//const BYTE bResetCnt = _rd8(_flag_addr);
	//sfls_erase_sect(_flag_addr);
	//_wr8(_flag_addr, bResetCnt+1);
	//SerialFlashTest();

#if BOOT_TEST_MODE == 1
	#if(0)
	else {
		TxStrNoIRQ(0, 0, 0);		// for sync with the ECM
		TxStrNoIRQ("----- Boot. -----", model_ISP, 4);

//		TxStrNoIRQ2("flag ", _flag_addr, 8, _rd8(_flag_addr), 2);

		SetWaitTimeOffset(MCLK, 1);		// It must be run prior to InitTickTimer(), Must be 'model_Ram = 1'

		// for Timer
		TIM_CH3_DIV = TIMERx_CLKDIV;		// (MCLK/2) / (TIM_CH0_DIV+1) = counter/sec
		TIM_CH3_LMT = TIMERx_LIMIT;
		TIM_CH3_TRIG = TIMERx_LIMIT - 1;

		TIM_CH3_EN = 1;
		TIM_CH3_PWM_EN = 0;
		TIM_CH3_IRQ_EN = 1;

		InitIrq();						// for IRQ

		extern void InitTickTimer(const UINT anCntPerSec);
		InitTickTimer(1);	// for Tick timer(interrupt)

		TxStrDecNoIRQ("WaitTimeOffset ", gnWaitTimeOffset,10);	// TxStr() 사용

		while(1) {

			if(gnIsrTickOn) {
				gnIsrTickOn = 0;

				TxStrDecNoIRQ("Tick ", gnIsrTick, 10);

				const UINT nTimer1Sec = TIMERtoSEC(gnIsrTimer0);
				TxStrDecNoIRQ("Time ", nTimer1Sec, 10);
			}

			if(gnIsrTick == 5) break;
		}
	}
	#endif
#endif
	return	0;
}

