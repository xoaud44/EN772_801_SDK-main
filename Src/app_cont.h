/* **************************************************************************
 File Name		: 	app_cont.h
 Description	:	EN772 - Gamma Table
 Designer		:	Lee, Gyu Hong
 Date			:	20. 12. 30
 Copyright ⓒ DCOD Co., Ltd. All Rights Reserved.
*************************************************************************** */

//*******************************************************************************
// reserved define & tables
//*******************************************************************************
#define HISTO_MAX_BIT	7
#define HISTO_MAX_NUM	15
#define HISTO_VAL_NUM	(HISTO_MAX_NUM+1)

#define HISTO_OUT_BIT	/*3*/2						// Histogram Width

#define HistoX	1200/*1000*/
#define HistoY	460/*400*/
#define HistoW	(1<<(HISTO_MAX_BIT+HISTO_OUT_BIT))
#define HistoH	400/*200*/							// Histogram Height

#define HistoFill	1
#define HistoTone	BOX_TONE_100

BYTE gbHistoM[HISTO_VAL_NUM];


#define ACEBLOCK_ON		ACE_BPw(0);						// Block bypass OFF(use)/ON
#define ACEBLOCK_OFF	ACE_BPw(1);

#define ACE_ON			ACE_ONw(1);						// ACE ON/OFF
#define ACE_OFF			ACE_ONw(0);

#define DEFOG_ON		HEQ_ONw(1);						// DEFOG ON/OFF
#define DEFOG_OFF		HEQ_ONw(0);

//*************************************************************************************************
// Gamma Table
//-------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------
// Gamma table New
BYTE gbGammParInit = 0;
BYTE gbDfltGammaChk = 0;

UINT gnTblY1GmaCstm[9];
UINT gnTblY2GmaCstm[9];
UINT gnTblC1GmaCstm[9];
UINT gnTblC2GmaCstm[9];

UINT gnTblWdrY1GmaCstm[9];
UINT gnTblWdrY2GmaCstm[9];
UINT gnTblWdrC1GmaCstm[9];
UINT gnTblWdrC2GmaCstm[9];

	//Reference Gamma
	// 0.45 ~ 0.75
	const UINT	gnTblY1GmaBasic[9] = 	{0x0000000f, 0x00350069, 0x00b100fc, 0x015201cd, 0x022d028c, 0x02d6031a, 0x038403d3, 0x03f403ff, 0x03ff0000};	// 0.45
	const UINT	gnTblY2GmaBasic[9] = 	{0x0000000a, 0x00130021, 0x00390062, 0x00a90126, 0x019a0208, 0x027102cb, 0x037703cc, 0x03e703f8, 0x03ff0000};	// 0.75

	const UINT	gnTblC1GmaBasic[9] = 	{0x00000011, 0x002d0060, 0x00bb0137, 0x01c8025e, 0x02c30312, 0x03560384, 0x03bb03d3, 0x03e703f2, 0x03ff0000};	// 0.45
	const UINT	gnTblC2GmaBasic[9] = 	{0x0000000d, 0x00190030, 0x00560096, 0x00f80192, 0x02120282, 0x02ea0330, 0x038f03c1, 0x03de03f2, 0x03ff0000};	// 0.75

#if(model_ISP_FUNC_AT==0)			// Surveillance

	#if(model_Sens_H_Sens)
	// Auto Gamma
	const UINT	gnTblY1Gma[9] = 	{0x00000007, 0x00130025, 0x004a0083, 0x00d40173, 0x01f00262, 0x02c3030f, 0x037b03bf, 0x03e703fa, 0x03ff0000};	//Y Day
	const UINT	gnTblY2Gma[9] = 	{0x00000008, 0x0011001d, 0x00350057, 0x00a10124, 0x019201fb, 0x025002aa, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

	const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00380061, 0x009d00ec, 0x015401e7, 0x025502a6, 0x02f10323, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Day
	const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

	const UINT	gnTblWdrY1Gma[9] =	{0x0000000a, 0x00140024, 0x003f0070, 0x00cc017e, 0x0224027c, 0x02a802c7, 0x03000335, 0x037703bd, 0x03ff0000};	//Y Day(Ref)
	const UINT	gnTblWdrY2Gma[9] = 	{0x0000001d, 0x0037004f, 0x007400a6, 0x011001bb, 0x02270276, 0x02b302d4, 0x03120351, 0x038d03cc, 0x03ff0000};	//Y Night (Ref)

	const UINT	gnTblWdrC1Gma[9] =	{0x00000009, 0x002c007f, 0x00cc0147, 0x01bb0245, 0x02a202f5, 0x03330363, 0x039803bd, 0x03d503eb, 0x03ff0000};	//C Day
	const UINT	gnTblWdrC2Gma[9] = 	{0x00000009, 0x0016002f, 0x005d009c, 0x012d01f9, 0x026d02b3, 0x02ec0321, 0x037b03b6, 0x03d703ef, 0x03ff0000};  	//C Night

	#elif(model_Sens_M_Sens)
	// Auto Gamma
	const UINT	gnTblY1Gma[9] = 	{0x00000007, 0x000f001e, 0x0038006d, 0x00c50156, 0x01e0025e, 0x02c3030f, 0x037b03bf, 0x03e703fa, 0x03ff0000};	//Y Day
	const UINT	gnTblY2Gma[9] = 	{0x00000008, 0x0011001d, 0x00350057, 0x00a10124, 0x019201fb, 0x025002aa, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

	const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00330061, 0x009900ed, 0x015f01f9, 0x027602df, 0x033e0386, 0x03cc03eb, 0x03ff03ff, 0x03ff0000};	//C Day
	const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

	const UINT	gnTblWdrY1Gma[9] =	{0x0000000a, 0x00140024, 0x003f0070, 0x00cc017e, 0x0224027c, 0x02a802c7, 0x03000335, 0x037703bd, 0x03ff0000};	//Y Day(Ref)
	const UINT	gnTblWdrY2Gma[9] = 	{0x0000001d, 0x0037004f, 0x007400a6, 0x011001bb, 0x02270276, 0x02b302d4, 0x03120351, 0x038d03cc, 0x03ff0000};	//Y Night (Ref)

	const UINT	gnTblWdrC1Gma[9] =	{0x00000009, 0x002c007f, 0x00cc0147, 0x01bb0245, 0x02a202f5, 0x03330363, 0x039803bd, 0x03d503eb, 0x03ff0000};	//C Day
	const UINT	gnTblWdrC2Gma[9] = 	{0x00000009, 0x0016002f, 0x005d009c, 0x012d01f9, 0x026d02b3, 0x02ec0321, 0x037b03b6, 0x03d703ef, 0x03ff0000};  	//C Night

	#elif(model_Sens_L_Sens)
	// Auto Gamma
	const UINT	gnTblY1Gma[9] = 	{0x00000007, 0x00130025, 0x004a0083, 0x00d40173, 0x01f00262, 0x02c3030f, 0x037b03bf, 0x03e703fa, 0x03ff0000};	//Y Day
	const UINT	gnTblY2Gma[9] = 	{0x00000008, 0x0011001d, 0x00350057, 0x00a10124, 0x019201fb, 0x025002aa, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

	const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00380061, 0x009d00ec, 0x015401e7, 0x025502a6, 0x02f10323, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Day
	const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

	const UINT	gnTblWdrY1Gma[9] =	{0x0000000a, 0x00140024, 0x003f0070, 0x00cc017e, 0x0224027c, 0x02a802c7, 0x03000335, 0x037703bd, 0x03ff0000};	//Y Day(Ref)
	const UINT	gnTblWdrY2Gma[9] = 	{0x0000001d, 0x0037004f, 0x007400a6, 0x011001bb, 0x02270276, 0x02b302d4, 0x03120351, 0x038d03cc, 0x03ff0000};	//Y Night (Ref)

	const UINT	gnTblWdrC1Gma[9] =	{0x00000009, 0x002c007f, 0x00cc0147, 0x01bb0245, 0x02a202f5, 0x03330363, 0x039803bd, 0x03d503eb, 0x03ff0000};	//C Day
	const UINT	gnTblWdrC2Gma[9] = 	{0x00000009, 0x0016002f, 0x005d009c, 0x012d01f9, 0x026d02b3, 0x02ec0321, 0x037b03b6, 0x03d703ef, 0x03ff0000};  	//C Night

	#else
	// Auto Gamma
	const UINT	gnTblY1Gma[9] = 	{0x00000007, 0x00130025, 0x004a0083, 0x00d40173, 0x01f00262, 0x02c3030f, 0x037b03bf, 0x03e703fa, 0x03ff0000};	//Y Day
	const UINT	gnTblY2Gma[9] = 	{0x00000008, 0x0011001d, 0x00350057, 0x00a10124, 0x019201fb, 0x025002aa, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

	const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00380061, 0x009d00ec, 0x015401e7, 0x025502a6, 0x02f10323, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Day
	const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

	const UINT	gnTblWdrY1Gma[9] =	{0x0000000a, 0x00140024, 0x003f0070, 0x00cc017e, 0x0224027c, 0x02a802c7, 0x03000335, 0x037703bd, 0x03ff0000};	//Y Day(Ref)
	const UINT	gnTblWdrY2Gma[9] = 	{0x0000001d, 0x0037004f, 0x007400a6, 0x011001bb, 0x02270276, 0x02b302d4, 0x03120351, 0x038d03cc, 0x03ff0000};	//Y Night (Ref)

	const UINT	gnTblWdrC1Gma[9] =	{0x00000009, 0x002c007f, 0x00cc0147, 0x01bb0245, 0x02a202f5, 0x03330363, 0x039803bd, 0x03d503eb, 0x03ff0000};	//C Day
	const UINT	gnTblWdrC2Gma[9] = 	{0x00000009, 0x0016002f, 0x005d009c, 0x012d01f9, 0x026d02b3, 0x02ec0321, 0x037b03b6, 0x03d703ef, 0x03ff0000};  	//C Night

	#endif

//****************************************************************************************
// Automotive
//****************************************************************************************
#elif(model_ISP_FUNC_AT==1)			// Surveillance
//#else

	#if(model_Sens_H_Sens)
	// Auto Gamma
	const UINT	gnTblY1Gma[9] = 	{0x00000012, 0x0029003e, 0x0067009e, 0x00f7019a, 0x02270289, 0x02c702f5, 0x033e037d, 0x03ab03d7, 0x03ff0000};	//Y Day
	const UINT	gnTblY2Gma[9] = 	{0x0000000d, 0x001a002c, 0x00470077, 0x00cc0154, 0x01bd0217, 0x026f02be, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

	const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00330061, 0x009900ed, 0x015f01f9, 0x027602df, 0x033e0386, 0x03cc03eb, 0x03ff03ff, 0x03ff0000};	//C Day
	const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

	const UINT	gnTblWdrY1Gma[9] =	{0x0000000a, 0x00140024, 0x003f0070, 0x00cc017e, 0x0224027c, 0x02a802c7, 0x03000335, 0x037703bd, 0x03ff0000};	//Y Day(Ref)
	const UINT	gnTblWdrY2Gma[9] = 	{0x0000001d, 0x0037004f, 0x007400a6, 0x011001bb, 0x02270276, 0x02b302d4, 0x03120351, 0x038d03cc, 0x03ff0000};	//Y Night (Ref)

	const UINT	gnTblWdrC1Gma[9] =	{0x00000009, 0x002c007f, 0x00cc0147, 0x01bb0245, 0x02a202f5, 0x03330363, 0x039803bd, 0x03d503eb, 0x03ff0000};	//C Day
	const UINT	gnTblWdrC2Gma[9] = 	{0x00000009, 0x0016002f, 0x005d009c, 0x012d01f9, 0x026d02b3, 0x02ec0321, 0x037b03b6, 0x03d703ef, 0x03ff0000};  	//C Night

	#elif(model_Sens_M_Sens)
	// Auto Gamma
	const UINT	gnTblY1Gma[9] = 	{0x00000007, 0x000f001e, 0x0038006d, 0x00c50156, 0x01e0025e, 0x02c3030f, 0x037b03bf, 0x03e703fa, 0x03ff0000};	//Y Day
	const UINT	gnTblY2Gma[9] = 	{0x00000008, 0x0011001d, 0x00350057, 0x00a10124, 0x019201fb, 0x025002aa, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

	const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00330061, 0x009900ed, 0x015f01f9, 0x027602df, 0x033e0386, 0x03cc03eb, 0x03ff03ff, 0x03ff0000};	//C Day
	const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

	const UINT	gnTblWdrY1Gma[9] =	{0x0000000a, 0x00140025, 0x00400072, 0x00d40196, 0x022f0281, 0x02af02ce, 0x02fc0321, 0x036503b2, 0x03ff0000};	//Y Day(Ref)
	const UINT	gnTblWdrY2Gma[9] = 	{0x0000001d, 0x0037004f, 0x007400a6, 0x011001bb, 0x02270276, 0x02b102d4, 0x02f90321, 0x036703b4, 0x03ff0000}; 	//Y Night (Ref)

	const UINT	gnTblWdrC1Gma[9] =	{0x00000009, 0x002c0078, 0x00c9012f, 0x01a10236, 0x029402db, 0x030d032e, 0x036c039c, 0x03c603eb, 0x03ff0000};	//C Day
	const UINT	gnTblWdrC2Gma[9] = 	{0x00000009, 0x0016002f, 0x005d009c, 0x012d01f9, 0x026d02b3, 0x02ec0321, 0x037b03b6, 0x03d703ef, 0x03ff0000};  	//C Night

	#elif(model_Sens_L_Sens)
	// Auto Gamma
	const UINT	gnTblY1Gma[9] = 	{0x00000007, 0x00130025, 0x004a0083, 0x00d40173, 0x01f00262, 0x02c3030f, 0x037b03bf, 0x03e703fa, 0x03ff0000};	//Y Day
	const UINT	gnTblY2Gma[9] = 	{0x00000008, 0x0011001d, 0x00350057, 0x00a10124, 0x019201fb, 0x025002aa, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

	const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00380061, 0x009d00ec, 0x015401e7, 0x025502a6, 0x02f10323, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Day
	const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

	const UINT	gnTblWdrY1Gma[9] =	{0x0000000a, 0x00140024, 0x003f0070, 0x00cc017e, 0x0224027c, 0x02a802c7, 0x03000335, 0x037703bd, 0x03ff0000};	//Y Day(Ref)
	const UINT	gnTblWdrY2Gma[9] = 	{0x0000001d, 0x0037004f, 0x007400a6, 0x011001bb, 0x02270276, 0x02b302d4, 0x03120351, 0x038d03cc, 0x03ff0000};	//Y Night (Ref)

	const UINT	gnTblWdrC1Gma[9] =	{0x00000009, 0x002c007f, 0x00cc0147, 0x01bb0245, 0x02a202f5, 0x03330363, 0x039803bd, 0x03d503eb, 0x03ff0000};	//C Day
	const UINT	gnTblWdrC2Gma[9] = 	{0x00000009, 0x0016002f, 0x005d009c, 0x012d01f9, 0x026d02b3, 0x02ec0321, 0x037b03b6, 0x03d703ef, 0x03ff0000};  	//C Night

	#else
	// Auto Gamma
	const UINT	gnTblY1Gma[9] = 	{0x00000007, 0x00130025, 0x004a0083, 0x00d40173, 0x01f00262, 0x02c3030f, 0x037b03bf, 0x03e703fa, 0x03ff0000};	//Y Day
	const UINT	gnTblY2Gma[9] = 	{0x00000008, 0x0011001d, 0x00350057, 0x00a10124, 0x019201fb, 0x025002aa, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

	const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00380061, 0x009d00ec, 0x015401e7, 0x025502a6, 0x02f10323, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Day
	const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

	const UINT	gnTblWdrY1Gma[9] =	{0x00000009, 0x00170027, 0x0045007c, 0x00d0016e, 0x01de021e, 0x0241025e, 0x029702db, 0x03250382, 0x03ff0000};	//Y Day(Ref)
	const UINT	gnTblWdrY2Gma[9] = 	{0x00000009, 0x00150031, 0x00590087, 0x00d40156, 0x01c4020c, 0x02360264, 0x029902e1, 0x032e038a, 0x03ff0000};	//Y Night (Ref)

	const UINT	gnTblWdrC1Gma[9] =	{0x00000019, 0x002b0046, 0x007400b8, 0x011f01bb, 0x0236029d, 0x02e60318, 0x037103ae, 0x03d403ef, 0x03ff0000};	//C Day
	const UINT	gnTblWdrC2Gma[9] = 	{0x0000000b, 0x00180029, 0x003c0081, 0x00f401a5, 0x02340290, 0x02e20326, 0x037b03b6, 0x03d703ef, 0x03ff0000};  	//C Night

	#endif

#else
	#include "FineTune/Sensor_FineTune_UD.h"
#endif

//====================================================================================================================================
//====================================================================================================================================


