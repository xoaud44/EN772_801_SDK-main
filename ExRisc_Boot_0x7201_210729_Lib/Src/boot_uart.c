/* **************************************************************************
 File Name	: 	boot_uart.c
 Description:	EN772/801 - UART device driver
 Designer	:	Lee, Gyu Hong
 Date		:	20. 12. 02
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */

#include "boot_main.h"

//*************************************************************************************************
// UART
//-------------------------------------------------------------------------------------------------
void uart_tx(char dat)
{
	while(UART0_TX_FULL);
	UART0_TX_DAT = dat;
}

void uart_str(const char *text)
{
	while(*text){
		//if(*text == '\n')		uart_tx('\r');
		uart_tx(*text++);
	}
}

void ISPMB i_uart_tx(char dat)
{
	while(UART0_TX_FULL);
	UART0_TX_DAT = dat;
}

void ISPMB i_uart_rx0(BYTE *dat)
{
	while(UART0_RX_EMPTY);
	*dat = UART0_RX_DAT;
}

void ISPMB i_uart_rx1(BYTE *dat)
{
	while(UART1_RX_EMPTY);
	*dat = UART1_RX_DAT;
}


void TxStrNoIRQ(const char* apbStr0, UINT anVal, UINT anValLen)
{
	//while(gtUartQue.wTxLen || UART0_TX_IRQ_EN);

	char bStr[9];
	const UINT nValLen = MIN(8,anValLen);
	const BYTE bLen = ((apbStr0) ? strlen(apbStr0) : 0) + nValLen + 2;

	if(nValLen) uint2strh(bStr, anVal, nValLen);

	uart_tx(PC_STX);
	uart_tx(PC_CMD_STR);
 	uart_tx(bLen);

	if(apbStr0) uart_str(apbStr0);
	if(nValLen) uart_str(bStr);

	uart_tx('\r');
	uart_tx('\n');

	uart_tx(PC_ETX);
}

void TxStrDecNoIRQ(const char* apbStr0, UINT anVal, UINT anValLen)
{
	//while(gtUartQue.wTxLen || UART0_TX_IRQ_EN) { NOP4 };

	char bStr[11];
	const UINT nValLen = MIN(10,anValLen);
	const BYTE bLen = ((apbStr0) ? strlen(apbStr0) : 0) + nValLen + 2;

	if(nValLen) int2str(bStr, anVal, nValLen);

	uart_tx(PC_STX);
	uart_tx(PC_CMD_STR);
 	uart_tx(bLen);

	if(apbStr0) uart_str(apbStr0);
	if(nValLen) uart_str(bStr);

	uart_tx('\r');
	uart_tx('\n');

	uart_tx(PC_ETX);
}

void TxStrNoIRQ2(const char* apbStr0, UINT anVal0, UINT anValLen0, UINT anVal1, UINT anValLen1)
{
	//while(gtUartQue.wTxLen || UART0_TX_IRQ_EN);

	char bStr[9];
	const UINT nValLen0 = MIN(8,anValLen0);
	const UINT nValLen1 = MIN(8,anValLen1);
	const BYTE bLen = ((apbStr0) ? strlen(apbStr0) : 0) + nValLen0 + 1 + nValLen1 + 2;

	uart_tx(PC_STX);
	uart_tx(PC_CMD_STR);
 	uart_tx(bLen);

	if(apbStr0) uart_str(apbStr0);

	if(nValLen0) {
		uint2strh(bStr, anVal0, nValLen0);
		uart_str(bStr);
	}

	uart_tx(':');

	if(nValLen1) {
		uint2strh(bStr, anVal1, nValLen1);
		uart_str(bStr);
	}

	uart_tx('\r');
	uart_tx('\n');

	uart_tx(PC_ETX);
}




#if BootECM_DebugOn

#define UartBuf_Size   128
#define Empty		   0
#define Stock		   1

#define BASE_MICOM_PAR		0x8000		// 0x8 ea

WORD gwAddr;
UINT gnData;
UINT gnRxPar[8]={0,};

typedef struct _Uart_Buf {
	BYTE	bBufLen;
	BYTE	bBufCnt;
	BYTE    bHead;
	BYTE   *bTail;
	BYTE    bDatBuf[UartBuf_Size];
} RxUART;

RxUART	RxUart;

void UartBufInit(void)
{
	RxUart.bHead=0;
	RxUart.bTail=&RxUart.bHead;
}

BYTE UartDatRead(void)
{
	if(!(*(RxUart.bTail)))
	{
		RxUart.bBufLen=0;
		RxUart.bBufCnt=0;
		return Empty;
	}

	(*(RxUart.bTail))--;
	return	Stock;
}

void UartGetDat(BYTE bDat)
{
	if(RxUart.bHead==UartBuf_Size)	return;

	RxUart.bDatBuf[RxUart.bBufCnt]=bDat;
	RxUart.bBufCnt++;
	RxUart.bHead++;
	volatile unsigned int i=0;
	do{ i++; } while(i<0x200);
}

void ISPM TxReg(WORD anAddr, UINT anData)
{
	uart_tx(PC_STX);
	uart_tx(PC_CMD_REGR);

	uart_tx(anAddr>> 8);
	uart_tx(anAddr>> 0);

	uart_tx(anData>>24);
	uart_tx(anData>>16);
	uart_tx(anData>> 8);
	uart_tx(anData>> 0);

	uart_tx(PC_ETX);
}

//*************************************************************************************************
// Pelco-D protocol implement based on UART communication
//*************************************************************************************************
int RxPD(BYTE bIn)
{
	BYTE crc = 0;
	crc += (gwAddr&0xFF);
	crc += ((gnData>>24)&0xFF);	// Command 1
	crc += ((gnData>>16)&0xFF);	// Command 2 (Zoom & Pan & Tilt)
	crc += ((gnData>>8)&0xFF);	// Pan Speed
	crc += ((gnData>>0)&0xFF);	// Tilt Speed
	if(crc != bIn) 	return 1;

 	if (1!= (BYTE)(gwAddr&0xff)) 	return 1; 	// Check cam ID

	switch((gnData>>16)&0xFF) {
		case 2    : TxStrNoIRQ("Right Key > Ok",0,0); break;							// RIGHT
		case 4    : TxStrNoIRQ("Left  Key > Ok",0,0); break;							// LEFT
		case 8    : TxStrNoIRQ("Up    Key > Ok",0,0); break;							// UP
		case 0x10 : TxStrNoIRQ("Down  Key > Ok",0,0); break;							// DOWN
		default   : if((gnData>>16)&0xFFFF) TxStrNoIRQ("Enter  Key > Ok",0,0);	// CENTER
	}

	return 0;
}

//-------------------------------------------------------------------------------------------
//Comm

void _UartComm_(void)
{
	UINT PTC=0;
	while(UartDatRead())
	{
		BYTE bPTC = RxUart.bDatBuf[RxUart.bBufLen++];

		switch(PTC)
		{
			case 0x0:
				switch(bPTC)
				{
					case PC_STX:	PTC++; 			 break;
					case PD_STX: 	PTC= PD_STG; 	 break;
					default:  			   			 break;
				}
				break;

			case 0x1:
				switch(bPTC)
				{
					case PC_CMD_REGW:  PTC=bPTC; break;
					case PC_CMD_REGR:  PTC=bPTC; break;
					default:  			         break;
				}
				break;

			//Write
			case PC_CMD_REGW+0:
			case PC_CMD_REGW+1:
				 gwAddr = (gwAddr<<8)|bPTC;
				 PTC++;
				 break;
			case PC_CMD_REGW+2:
			case PC_CMD_REGW+3:
			case PC_CMD_REGW+4:
			case PC_CMD_REGW+5:
				gnData= gnData<<8|bPTC;
				PTC++;
				break;
			case PC_CMD_REGW+6:
				if(bPTC==PC_ETX){
					if(gwAddr<BASE_MICOM_PAR)  //Write EN331
					{
	                    SetIsp(gwAddr, gnData);
	                    TxReg(gwAddr, GetIsp(gwAddr));
	                }

					else{
						gnRxPar[gwAddr-BASE_MICOM_PAR] =gnData;
						TxReg(gwAddr,gnRxPar[gwAddr-BASE_MICOM_PAR]);
					}
					PTC=0;
				}
				else 	TxStrNoIRQ("Uart Error", 0, 0);

			//Read
			case PC_CMD_REGR+0:
			case PC_CMD_REGR+1:
				 gwAddr = (gwAddr<<8)|bPTC;
				 PTC++;
				 break;
			case PC_CMD_REGR+2:
				if(bPTC==PC_ETX){
					if(gwAddr<BASE_MICOM_PAR)	TxReg(gwAddr, GetIsp(gwAddr)); //Read EN331
					else {
						TxReg(gwAddr,gnRxPar[gwAddr-BASE_MICOM_PAR]);
					}
					PTC=0;
				}
				else 	TxStrNoIRQ("Uart Error", 0, 0);
				break;

		// Pelco D
			case PD_STG :
				gwAddr = bPTC;
				PTC++;
				break;

			case PD_STG+1 :
			case PD_STG+2 :
			case PD_STG+3 :
			case PD_STG+4 :
				gnData = (gnData<<8) | bPTC;
				PTC++;
				break;

			case  PD_STG+5 :
				if(RxPD(bPTC))
				{
					TxStrNoIRQ("PelcoD Error", 0, 0);
					PTC = 0;
				}
				PTC = 0;
				break;

			default:  break;
		}
	}
}

void ISPM IsrUart(void)
{
	while(UART0_RX_IRQ)
	{
		UART0_RX_IRQ_CLR = 1;
		do{
			if(UART0_RX_EMPTY)    break;
			else				  UartGetDat(UART0_RX_DAT);

		} while(1);
	}

	while(UART1_RX_IRQ)
	{
		UART1_RX_IRQ_CLR = 1;
		do{
			if(UART1_RX_EMPTY)    break;
			else				  UartGetDat(UART1_RX_DAT);

		} while(1);
	}

}

#endif
