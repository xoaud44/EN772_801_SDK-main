/* **************************************************************************
 File Name	: 	Sensor_IMX335_UD.h
 Description	:	Image Fine-tune user data(open setting value)
 Designer		:	Lee, Gyu Hong
 Date		:	22. 04. 19
 Copyright ⓒ DCOD  Co., Ltd. All Rights Reserved.
*************************************************************************** */

//******************************************************
// Gamma
//------------------------------------------------------

const UINT	gnTblY1Gma[9] = 	{0x00000012, 0x0029003e, 0x0067009e, 0x00f7019a, 0x02270289, 0x02c702f5, 0x033e037d, 0x03ab03d7, 0x03ff0000};	//Y Day
const UINT	gnTblY2Gma[9] = 	{0x0000000d, 0x001a002c, 0x00470077, 0x00cc0154, 0x01bd0217, 0x026f02be, 0x03330391, 0x03cd03ec, 0x03ff0000};	//Y Night

const UINT	gnTblC1Gma[9] = 	{0x00000019, 0x00330061, 0x009900ed, 0x015f01f9, 0x027602df, 0x033e0386, 0x03cc03eb, 0x03ff03ff, 0x03ff0000};	//C Day
const UINT	gnTblC2Gma[9] = 	{0x0000000b, 0x001b0031, 0x0055009c, 0x011601b4, 0x0227027e, 0x02c7030b, 0x037b03b6, 0x03d703ef, 0x03ff0000};	//C Night

const UINT	gnTblWdrY1Gma[9] =	{0x0000000c, 0x001c003d, 0x006b00a4, 0x01020198, 0x01ff025b, 0x029402ba, 0x02ec0321, 0x035e03ab, 0x03ff0000};	//Y_Day
const UINT	gnTblWdrY2Gma[9] =  {0x0000000b, 0x0019002e, 0x00550091, 0x00f30184, 0x01da0220, 0x0255027c, 0x02c30307, 0x035603a5, 0x03ff0000}; 	//Y_Night

const UINT	gnTblWdrC1Gma[9] = 	{0x0000000d, 0x001a0034, 0x006400cc, 0x0170020a, 0x02640294, 0x02c302ea, 0x03330374, 0x03ad03e0, 0x03ff0000};	//C Day
const UINT	gnTblWdrC2Gma[9] = 	{0x00000005, 0x0009001f, 0x0048009e, 0x011201b2, 0x02110253, 0x029002c3, 0x03280369, 0x03a003d5, 0x03ff0000};	//C Night

