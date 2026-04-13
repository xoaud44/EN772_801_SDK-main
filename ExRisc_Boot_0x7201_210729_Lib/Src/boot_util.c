/* **************************************************************************
 File Name	: 	Boot_util.c
 Description:	EN772/801 - Utility function
 Designer	:	Lee, Gyuhong
 Date		:	20. 12. 01
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */

#include "boot_main.h"

//PCHAN 21.1.29 font settings
#define SETFONTID(Y,X,A)				{ SetFontId((((Y)*ISP_FONT_EAX)+(X)), A); }
#define ISP_FONT_EAX			46/*30*/
#define	ISP_BASE_FONT_ID		0x1000			// Font
#define ISP_FONT_MAX_PATH		10			// number of String for Debugging
#define ISP_FONT_ID_EA			2048		// number of Font id

#define SetFontId(anAddr,anData)		{_wr32(ISP_REG_BASE+((ISP_BASE_FONT_ID	 +(UINT)(anAddr))<<2), ((UINT)(anData)&0x1ff));\
										gnFontdummy = *(volatile unsigned int*)(ISP_REG_BASE+((ISP_BASE_FONT_ID +(UINT)(anAddr))<<2)); }
UINT gnFontdummy;

//*************************************************************************************************
// Transform for string
//-------------------------------------------------------------------------------------------------
UINT strlen(const char *apbStr)
{	// String length
	UINT	nLen = 0;
    while(*apbStr++) nLen++;
	return nLen;
}

void uint2strh(char* apbStr, UINT anVal, UINT anLen)
{	// Value -> String Hex
	UINT	i;

	apbStr[anLen] = '\0';	// CAUTION!
	apbStr += anLen-1;
	for(i=0; i<anLen; i++){
		const BYTE bBuf = anVal & 0xf;
		*apbStr-- = (bBuf >= 0xA) ? bBuf - 0xA + 'A' : bBuf + '0' ;
		anVal >>= 4;
    }
}

void ISPM int2str(char* apbStr, int aiVal, UINT anLen)
{	// Value -> String Dec
	UINT	i;
	UINT	nMod;

	apbStr[anLen] = '\0';	// CAUTION!

	int neg;

	if(aiVal < 0) {
		neg = 1;
		aiVal = -aiVal;
	}
	else {
		neg = 0;
	}

	for(i=0; i<anLen-neg; i++){
		if(aiVal >= 10) {
			nMod = aiVal / 10;
			apbStr[anLen-i-1] = '0' + (aiVal - (nMod * 10));
			aiVal = nMod;
		}
		else {
			break;
		}
	}

	if(i<anLen && aiVal > 0) {
		apbStr[anLen-i-1] = '0' + aiVal;
		i++;
	}

	if(i<anLen && neg) {
		apbStr[anLen-i-1] = '-';
		i++;
	}

	for(; i<anLen; i++) {
		apbStr[anLen-i-1] = '0';
	}
}


void OsdClearAll(void)     //PCHAN 21.1.29 clearing font before download
{	// init ID
    UINT i;

	for(i=0; i<ISP_FONT_ID_EA; i++){										// Initial Font ID
		if (i==(ISP_FONT_ID_EA-1))			{
			SetFontId(i, 0x1ff);
		}			// Page returnID
		else if (((i+1)%ISP_FONT_EAX) == 0)	{
			SetFontId(i, 0x1fe);
		}			// Line returnID
		else 								{
			SetFontId(i, ' ');
		}	// fill space
	}
}



UINT ISPM DispStr(const char* cStr, UINT anPosY, UINT anPosX, UINT anLen)     //PCHAN 21.1.29 display font in downloading
{
	UINT i;

	for(i=0; i<anLen && (*(cStr+i)); i++) {SETFONTID(anPosY, anPosX+i, (BYTE)cStr[i]);}

	return i;
}


//*************************************************************************************************
// Delay
//-------------------------------------------------------------------------------------------------
// Wait time
#if model_WaitUs == 1

UINT gnWaitTimeOffset =  0;	// Clock
//UINT gnWaitTimeUnit   = 13;	// Clock / [1 cycle of while{ } in WaitUs()], ISPM ON & I-Cache ON,

void ISPM0 WaitUs(UINT anUs)	// MAX = 1000000 / [anCntPerSec in InitTickTimer()], Guarantee 500000 (㎲)
{	// Wait X usec
	const UINT nTargerClk = ((MCLK/10000) * anUs) / 100;	// = 74.25 * anUs,  MCLK/10000 = 7425,

	TICK_STA(1);

	do {
		TICK_END(1);
		if((nTick_1 + gnWaitTimeOffset) >= nTargerClk) break;
	} while(1/*(nTick_1 + gnWaitTimeOffset) < nTargerClk*/);	// It can not be used nTick_1. Because nTick_1 is a local variable.
}

#endif

void WaitXus(UINT anUs)
{	// Wait X usec (Accuracy is low, Approximated )
	volatile UINT	i, j;

	for(j=0; j<anUs; j++){
		for(i=0; i<2; i++){
			asm("l.nop" : :);
		}
	}
}

void WaitXms(UINT anMs)
{	// Wait X msec (Accuracy is low, Approximated )
	volatile UINT	i, j;

	for(j=0; j<anMs; j++){
		for(i=0; i<2000; i++){
			asm("l.nop" : :);
		}
	}
}
