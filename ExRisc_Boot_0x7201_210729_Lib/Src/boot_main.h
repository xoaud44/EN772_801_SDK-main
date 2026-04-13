/* **************************************************************************
 File Name	: 	boot_main.h
 Description	:	Boot function
 Designer		:	Kim, Sunghoon
 Date		:	14. 8. 8
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */


//*************************************************************************************************
// Software version info & fixed define
//-------------------------------------------------------------------------------------------------

	#define 	model_ver			0x8000		// Eyenix base code version (Fixed)

	#define		ISP_EN772				10		// EN772 (Fixed)
	#define		ISP_EN801				20		// EN801 (Fixed)

	#define		UART_BPS_115200			0		// UART BAUDRATE : 115200 BPS (Fixed)
	#define		UART_BPS_9600			1		// UART BAUDRATE :   9600 BPS (Fixed)


//*************************************************************************************************
// System Mode user define
//-------------------------------------------------------------------------------------------------
#ifndef __LIB__

	#define		model_ISP				ISP_EN801			// ISP selection

	#define		model_UartBps			UART_BPS_115200		// UART BAUDRATE selection


	#define 	MCLK					148500000


	#define 	model_Flash				0		//*0 : Flash - Eon
												// 1 : Flash - Winbond or GigaDevice

	#define		model_Protect			1		// 0 : no use Flash Protection
												//*1 : use Flash Protection - Only Eon flash, Winbond flash not support

	#define 	model_FlashQuad			0		// 0 : no use quad read mode
												//*1 : Auto enable quad read mode

	#define 	model_I2C_CH1_Mode		0		//*0 : I2C operate to Master mode (default)
												// 1 : I2C operate to Slave mode

#endif

	// Additional Functions (Fixed) ---------------------------------------------------------------

	#define		model_Ram				1		// 0 : no use Section(Reset,Data,Bss,ISPM) (+Lib)
												// 1 : use Section(Reset,Data,Bss,ISPM) (+Lib)

	#define 	model_Ispm				1		// 0 : no use ISPM (+Lib)
												//*1 : use ISPM (+Lib) - Must be 'model_Ram = 1'

	#define		model_ExMsg				1		// 0 : no use Exception Massage(Display String window in ECM) (+Lib)
												// 1 : use Exception Massage(Display String window in ECM) (+Lib)

	#define		model_Irq				1		// 0 : no use Interrupt (+Lib)
												//*1 : use Interrupt (+Lib) - Must be 'model_Ram = 1'

	#define		model_WaitUs			1		// 0 : no use WaitUs() (+Lib)
												//*1 : use WaitUs() (+Lib) - Must be 'model_Ram = 1'

#ifdef model_ISP

#include "boot_misc.h"
#include "boot_cpu.h"

//*************************************************************************************************
// GPIO
//-------------------------------------------------------------------------------------------------
extern void ISPM0 IsrGpio(void);

#define	GPIO_NUM		20

//****************************************************************************
// GPIO variable
//------------------------------------------------------
enum{GPIO00,GPIO01,GPIO02,GPIO03,GPIO04,GPIO05,GPIO06,GPIO07,GPIO08,GPIO09,GPIO10,GPIO11,GPIO12,GPIO13,GPIO14,GPIO15,GPIO16,GPIO17,GPIO18,GPIO19};


//****************************************************************************
// GPIO Control Macro
//------------------------------------------------------
#define GpioEi(SEL)				GPIO_IRQ_EN |= (0x00000001L<<SEL)
#define GpioDi(SEL)				GPIO_IRQ_EN &= ~(0x00000001L<<SEL)
#define GpioRiseEdge(SEL)		GPIO_EDGE_DIR |= (0x00000001L<<SEL)
#define GpioFallEdge(SEL)		GPIO_EDGE_DIR &= ~(0x00000001L<<SEL)
#define GpioOutDir(SEL)			GPIO_OE |= (0x00000001L<<SEL)
#define GpioInDir(SEL)			GPIO_OE &= ~(0x00000001L<<SEL)
#define GpioSetHi(SEL)			GPIO_O |=  (0x00000001L << SEL)
#define GpioSetLo(SEL)			GPIO_O &= ~(0x00000001L << SEL)
#define GpioGetPin(SEL)			((BYTE)((GPIO_I & (0x00000001L<<SEL)) >> SEL))
#define GpioPullUpEn(SEL)		GPIO_PU_EN |= (0x00000001L<<SEL)
#define GpioPullUpDis(SEL)		GPIO_PU_EN &= ~(0x00000001L<<SEL)


//****************************************************************************
// GPIO assign
//------------------------------------------------------
		#define 	GPIO_SI2C_CK		GPIO00		// "
		#define 	GPIO_SI2C_DA		GPIO01		// "
		#define 	GPIO_SRSTN			GPIO02      // "

		#define		GPIO_UART0_RX		GPIO05		// UART RX (fixed, Don't change)
		#define		GPIO_UART0_TX		GPIO06		// UART TX (fixed, Don't change)

		#define		GPIO_I2C_SCL 		GPIO08		// I2C interface (fixed, Don't change)
		#define		GPIO_I2C_SDA 		GPIO09      // "

		#define		GPIO_UART1_RX		GPIO08		// UART RX (fixed, Don't change)
		#define		GPIO_UART1_TX		GPIO09		// UART TX (fixed, Don't change)

		#define 	GPIO_SPI1_CS0		GPIO12		// SPI CH2 (fixed, Don't change)
		#define 	GPIO_SPI1_DO		GPIO13		// "
		#define 	GPIO_SPI1_CLK		GPIO14		// "
		#define 	GPIO_SPI1_DI		GPIO15      // "

//*************************************************************************************************
// ADC (in ISP function)
//-------------------------------------------------------------------------------------------------
extern void ISPM0 IsrAdc(void);

//*************************************************************************************************
// UART
//-------------------------------------------------------------------------------------------------
// Misc
#define UART_BUF_SIZE		128				// User buffer size

#define	UART_BAUD(baud)		((MCLK+(baud<<3)) / (baud<<4))
	#define	UB2400			UART_BAUD(2400)/*1934*/
	#define	UB4800			UART_BAUD(4800)/*967*/
	#define	UB9600			UART_BAUD(9600)/*483*/
	#define	UB19200			UART_BAUD(19200)/*242*/
	#define	UB38400			UART_BAUD(38400)/*121*/
	#define	UB57600			UART_BAUD(57600)/*81*/
	#define	UB115200		UART_BAUD(115200)/*40*/

#if model_UartBps == UART_BPS_9600
	#define UB_INIT		UB9600
	#define	WDT_TIME	(12*500)	// 12*500 msec
#else
	#define UB_INIT		UB115200
	#define	WDT_TIME	500			// 500 msec
#endif

    #define UB_INIT1    UB9600

//-------------------------------------------------------------------------------------------------
// Extern
extern void IsrUart(void);

extern void uart_tx(char dat);
extern void uart_str(const char *text);
extern void i_uart_tx(char dat);
//extern void i_uart_rx(BYTE *dat);
extern void i_uart_rx0(BYTE *dat);
extern void i_uart_rx1(BYTE *dat);

extern void ISPMB AncillaryData(UINT ST);
extern void InitANCI(void);

//*************************************************************************************************
// I2C Config
//-------------------------------------------------------------------------------------------------
// I2C Clock config
#define I2C_CLKDIV(DIV)		((DIV<<2)-1)

// I2C SCL Freq = MCLK / CLKDIV		ex) 148.5MHz / 32 = 4.64Mbps
#define I2C_CLKDIV32		1		// 4.64Mbps
#define I2C_CLKDIV64		2		// 2.32Mbps
#define I2C_CLKDIV96		3		// 1.54Mbps
#define I2C_CLKDIV128		4		// 1.16Mbps
#define I2C_CLKDIV160		5		// 928.125Kbps
#define I2C_CLKDIV192		6		// 773.437Kbps
#define I2C_CLKDIV224		7		// 662.946Kbps
#define I2C_CLKDIV256		8		// 580.078Kbps
#define I2C_CLKDIV288		9		// 515.625Kbps
#define I2C_CLKDIV320		10		// 464.062Kbps
#define I2C_CLKDIV352		11		// 421.875Kbps
#define I2C_CLKDIV384		12		// 386.718Kbps
#define I2C_CLKDIV416		13		// 356.971Kbps
#define I2C_CLKDIV448		14		// 331.473Kbps
#define I2C_CLKDIV480		15		// 309.375Kbps
#define I2C_CLKDIV512		16		// 290.039Kbps
#define I2C_CLKDIV832		26		// 178.485Kbps
#define I2C_CLKDIV1024		32		// 145.019Kbps
#define I2C_CLKDIV2048		64		//  72.509Kbps
#define I2C_CLKDIV8192		256		//  18.127Kbps

#define I2C_CLKDIV_MASTER	I2C_CLKDIV(I2C_CLKDIV512)	// I2C SCL frequency
#define I2C_CLKDIV_SLAVE	I2C_CLKDIV(I2C_CLKDIV832)	// I2C sampling frequency

// I2C Slave Mode config
#define SLAVE_DEVICE		0x20

#define TEST_DEVICE			0xA0

extern void InitI2c(void);
extern void ISPM0 IsrI2c(void);

extern void I2c_CH0_Single_write(BYTE abAddr, BYTE abData);
extern BYTE I2c_CH0_Single_read(BYTE abAddr);

extern void I2c_CH0_Burst_write(BYTE abAddr, BYTE* abData, UINT anNum);
extern BYTE* I2c_CH0_Burst_read(BYTE abAddr, UINT anNum);

#if(model_I2C_CH1_Mode==0)
extern void I2c_CH1_Single_write(BYTE abAddr, BYTE abData);
extern BYTE I2c_CH1_Single_read(BYTE abAddr);

extern void I2c_CH1_Burst_write(BYTE abAddr, BYTE* abData, UINT anNum);
extern BYTE* I2c_CH1_Burst_read(BYTE abAddr, UINT anNum);
#endif

//*************************************************************************************************
// TIMER
//-------------------------------------------------------------------------------------------------
#define		PwmEna				(DFSEL_TgtBd(TIM_CH0_EN=1     , TIM_CH0_EN=1     , TIM_CH0_EN=1                       ))	// enable
#define		PwmDis				(DFSEL_TgtBd(TIM_CH0_EN=0     , TIM_CH0_EN=0     , TIM_CH0_EN=0                       ))	// disable
#define		PwmSetPrd(anIn)		(DFSEL_TgtBd(TIM_CH0_LMT=(UINT)anIn , TIM_CH0_LMT=(UINT)anIn , TIM_CH0_LMT=(UINT)anIn ))	// PWM period
#define		PwmSetDty(anIn)		(DFSEL_TgtBd(TIM_CH0_TRIG=(UINT)anIn, TIM_CH0_TRIG=(UINT)anIn, TIM_CH0_TRIG=(UINT)anIn))	// PWM duty (Must be shorter than "TM2CNT_PWMW")
#define		PwmSetNum(anIn)		(DFSEL_TgtBd(                       ,                        ,                        ))	// PWM pulse number value
//extern void PwmCfg(BYTE abPreFact, BYTE abPol);

extern void ISPM0 IsrTimer(void);

//*************************************************************************************************
// SPI
//-------------------------------------------------------------------------------------------------
#define SPI0_SET(CLKDIV,START/*,EDGE*/)	\
	SPI0_SPI_CONT = (CLKDIV<<12) | (START<<4) /*| (EDGE<<3)*/

#define SPI1_SET(CLKDIV,START/*,EDGE*/)	\
	SPI1_SPI_CONT = (CLKDIV<<12) | (START<<4) /*| (EDGE<<3)*/

#define SPI1_END(NUM)	SPI1_SPI_CONT |= (1<<(NUM+8))	// SPI1_SPI_CS:NUM = 1(HIGH)
#define SPI1_START(NUM)	SPI1_SPI_CONT &= (~1<<(NUM+8))	// SPI1_SPI_CS:NUM = 0(LOW)

//-------------------------------------------------------------------------------------------------
// Extern
//extern void SPI0_LSB_WRITE(BYTE abData);
//extern void SPI_MSB_WRITE(BYTE abData);
//extern BYTE SPI_MSB_READ(void);


//*************************************************************************************************
// IRQ
//-------------------------------------------------------------------------------------------------
// Misc
#define	IRQ_ISP				2						// Irq number	don't use IRQ_ISP in bootloader
//#define	IRQ_SFLS			3						//		"
#define	IRQ_TIMER			4						//		"
#define	IRQ_UART			5						//		"
#define	IRQ_GPIO			6						//		"
#define	IRQ_I2C				7						//		"
//#define	IRQ_SPI0				8						//		"
//#define	IRQ_SPI1			 	9						//		"

// Interrupt Vect
//-------------------------------------------------------------------------------------------------
extern void InitIrq(void);
extern int IntInit(void (* handler)(void));
extern int IntAdd(UINT anVec, void (* handler)(void), void *arg);
extern int IrqDisable(UINT);
extern int IrqEnable(UINT);
extern void InitEnaIrq(void);

//-------------------------------------------------------------------------------------------------
// Macro
#define MAX_INT_HANDLERS	10		// Number of interrupt handlers(+Lib)

extern UINT ISPM0 GetSt(UINT *);
extern void ISPM0 SetStDisIrq(UINT);
extern void ISPM0 SetStEnaIrq(UINT);
extern void ISPM0 SetSt(const UINT, UINT *);
extern UINT ISPM0 GetTT(void);
extern UINT ISPM0 GetTTmax(void);

#ifndef __LIB__
#define DI(ID)	UINT nStNum_##ID;\
				const UINT nSt_##ID = GetSt(&nStNum_##ID);	/* Don't Use Groble Variable !!!*/\
				SetStDisIrq(nSt_##ID)

#define EI(ID)	SetSt(nSt_##ID, &nStNum_##ID)
#endif


//-------------------------------------------------------------------------------------------------
// Extern
#if BOOT_TEST_MODE == 1
extern volatile UINT gnIsrTimer0;
extern volatile UINT gnIsrTimerX;

extern volatile UINT gnIsrTick;
extern volatile UINT gnIsrTickOn;
#endif

//*************************************************************************************************
// FLASH
//-------------------------------------------------------------------------------------------------
// Values
enum { Req0, Req1 };
enum { WbReq0, WbReq1 };
enum { AdrEn0, AdrEn1 };
enum { GapEn0, GapEn1 };
enum { DatEn0, DatEn1 };
enum { WaitEn0, WaitEn1 };
enum { DatR, DatW };
enum { CmdIomS, CmdIomD, CmdIomQ };
enum { AdrIomS, AdrIomD, AdrIomQ };
enum { DatIomS, DatIomD, DatIomQ };
enum { GapLen0, GapLen1, GapLen2, GapLen3 };
enum { DatLen0, DatLen1, DatLen2, DatLen3 };

#define CmdIomA		nIOM
#define AdrIomA		nIOM
#define DatIomA		nIOM

#define SFLS_CMD_SET(Req, WbReq, AdrEn, GapEn, DatEn, WaitEn, DatRw, CmdIom, AdrIom, DatIom, GapLen, DatLen) \
		((SFLS_CMD&0xF01C0000) | (Req<<17) | (WbReq<<16) | (AdrEn<<14) | (GapEn<<13) | (DatEn<<12) | (WaitEn<<11)\
							   | (DatRw<<10) | (CmdIom<<8) | (AdrIom<<6) | (DatIom<<4) | (GapLen<<2) | (DatLen<<0))

#define SFLS_CMD_GO(Req, WbReq, AdrEn, GapEn, DatEn, WaitEn, DatRw, CmdIom, AdrIom, DatIom, GapLen, DatLen)	{\
		SFLS_CMD = SFLS_CMD_SET(Req, WbReq, AdrEn, GapEn, DatEn, WaitEn, DatRw, CmdIom, AdrIom, DatIom, GapLen, DatLen);\
		while(SFLS_REG_REQ);}

#define SFLS_BP_SET(BP3,BP2,BP1,BP0)	sfls_write_reg( (BP3<<5) | (BP2<<4) | (BP1<<3) | (BP0<<2) )

//-------------------------------------------------------------------------------------------------
// Extern
#if (model_Protect==1) && ((model_Flash==0)||(model_Flash==1)) // 161103 HTY
	#define SfWrEn		{ SFLS_WB_WR_EN = 1; SFLS_BP_SET(0,0,0,0); gbSF_Status = sfls_read_reg(); }
	#define SfWrDis		{ SFLS_WB_WR_EN = 0; SFLS_BP_SET(1,1,1,1); gbSF_Status = sfls_read_reg(); }
	#define SfWrInit	SfWrDis
#else
	#define SfWrEn		{ SFLS_WB_WR_EN = 1; }
	#define SfWrDis		{ SFLS_WB_WR_EN = 0; }
	#define SfWrInit	{ SFLS_WB_WR_EN = 0; SFLS_BP_SET(0,0,0,0); gbSF_Status = sfls_read_reg(); }
#endif

//-------------------------------------------------------------------------------------------------
// Misc
#define FLASH_ADDR_MASK			0x00FFFFFF
#define FLASH_TOTAL_SIZE		(512*1024)		// 512KB	(4Mbit quad)
#define FLASH_SECT_SIZE			(4*1024)		// 4KB
#define FLASH_SECT_TOTAL_EA		128

#define MAX_DATA_LEN		4096/*512*//*256*/

#define CMD_FILE_SIZE		0xA1
#define CMD_WRITE			0xA2
#define CMD_READ			0xA3
#define CMD_RESET			0xA4


extern void sfls_init(void);
extern void ISPMB erase_sector(UINT sect, UINT cnt);
extern void ISPMB write_data(UINT addr, BYTE* buf, UINT len);
extern void ISPMB sfls_erase_sect(int Adr);
extern void sfls_write_reg(BYTE dat);
extern BYTE sfls_read_reg(void);
extern void ISPMB UccD_erase_sector(UINT sect, UINT cnt);

//*************************************************************************************************
// WDT
//-------------------------------------------------------------------------------------------------
// Misc
#define WdtEna			WDT_CNT_EN = 1
#define WdtDis			WDT_CNT_EN = 0
#define WdtRst			WDT_CNT_RST = 1


//*************************************************************************************************
// UTIL
//-------------------------------------------------------------------------------------------------
extern UINT strlen(const char *apbStr);
extern void uint2strh(char* apbStr, UINT anVal, UINT anLen);
extern void ISPM int2str(char* apbStr, int aiVal, UINT anLen);

extern void SetWaitTimeOffset(const UINT anMCLK, const UINT anCntPerSec);
extern void WaitUs(UINT anUs);
extern void WaitXus(UINT anUs);
extern void WaitXms(UINT anMs);

#define NOP4 { asm volatile("l.nop"); asm volatile("l.nop"); asm volatile("l.nop"); asm volatile("l.nop"); }

//*************************************************************************************************
// INIT
//-------------------------------------------------------------------------------------------------
extern void _ResetSectInit(void);
extern void _DataSectInit(void);
extern void _BssSectInit(void);


//*************************************************************************************************
// KEY
//-------------------------------------------------------------------------------------------------


//*************************************************************************************************
// COMM
//-------------------------------------------------------------------------------------------------
// Tx header
// Eyenix Protocol
#define	PC_STX		0x02			// STX

//						gbRxStg :  0   1   CMD
#define	PC_CMD_REGW		0x10	// STX CMD ADH ADL DAH DA1 DA2 DAL ETX	: ISP Reg. Write
#define	PC_CMD_REGR		0x20	// STX CMD ADH ADL ETX					: ISP Reg. Read
#define	PC_CMD_KEY		0x30	// STX CMD KEY ETX						: KEY
//#define	PC_CMD_CHA		0x40	// STX CMD CHA ETX						: gbWinChar	- Not Used

#define PC_CMD_MENUW 	0x50	// STX CMD ADH ADL WDH WDL ETX : Menu parameter write
#define PC_CMD_MENUR	0x60	// STX CMD ADH ADL RDH RDL ETX : Menu parameter read
#define PC_CMD_CLOCK	0x70	// Cmd : Internet Standard Time

#define PD_STG			0x80	// xFF ADD CMD CMD DAT DAT CRC			: Pelco-D
#define PP_STG			0x90	// xA0 ADD DAT DAT DAT DAT xAF CRC		: Pelco-P

#define PC_CMD_AWBI 	0xaa	// STX CMD ETX							: InitAwbOdmCap()

#define	PC_CMD_STR		0xb0	// TxStr()
#define	PC_CMD_GRP		0xc0	// TxGrp()
#define	PC_CMD_ERR		0xd0	// TxErr()

#define	PC_CMD_INI		0xe0	// STX CMD ETX							: UartRstQue()	- ?
#define	PC_CMD_ACK		0xf0	// STX CMD ETX							: TxAck()		- ?

#define PC_CMD_DOWN		0xf8	// STX CMD ETX							: Uart Download request Rx

#define	PC_ETX		0x03			// ETX

// Pelco D Protocol
#define PD_STX		0xFF

// Pelco P Protocol
#define PP_STX		0xA0
#define PP_ETX		0xAF

//-------------------------------------------------------------------------------------------------
// Extern
extern void TxStrNoIRQ(const char* apbStr0, UINT anVal, UINT anValLen);
extern void TxStrNoIRQ2(const char* apbStr0, UINT anVal0, UINT anValLen0, UINT anVal1, UINT anValLen1);
extern void TxStrDecNoIRQ(const char* apbStr0, UINT anVal, UINT anValLen);

//PCHAN 21.1.29 display font in downloading
extern UINT ISPM DispStr(const char* cStr, UINT anPosY, UINT anPosX, UINT anLen);
extern void OsdClearAll(void);

extern void _UartComm_(void);
extern void UartBufInit(void);

//*************************************************************************************************
// DBG (Debugging & Testing)
//-------------------------------------------------------------------------------------------------
// Misc
#define TICK_STA(ID)	const UINT nTickSta_##ID = GetTT()
#define TICK_END(ID)	UINT nTick_##ID = GetTT();\
						nTick_##ID = (nTick_##ID > nTickSta_##ID) ? nTick_##ID - nTickSta_##ID :\
																	GetTTmax() - nTickSta_##ID + nTick_##ID + 1


//-------------------------------------------------------------------------------------------------
// Extern
extern UINT gnWaitTimeOffset;
//extern UINT gnWaitTimeUnit;


//*************************************************************************************************
// F/W Download using communication
//-------------------------------------------------------------------------------------------------
extern void ISPMB UART_Download(void);
extern int UART_DownloadOn(void);

extern void ExUccDownload(void);
extern int ExUccDownloadOn(void);

// EX-SDI UCC DOWNLOAD Prototocol
#define START       0x02
#define DownLoad    0x06
#define _EXIT_ 		0x03
#define CHECK       0xA2
#define CMD_CHECK   0xA8

#define TestEnd       19
#define DownloadEXT    3

#define PAR_START   0x7E000   // Parameter Download Start Address

#define GPIO_LED	GPIO00

#endif//model_ISP

