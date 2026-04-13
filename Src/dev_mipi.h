/* **************************************************************************
 File Name	: 	dev_mipi.h
 Description:	EN772 - for MIPI output
 Designer	:	Lee Gyu Hong
 Date		:	20. 12. 15
 Copyright ⓒ DCOD Co., Ltd. All Rights Reserved.
*************************************************************************** */

#if(model_IspO_MIPI)
// ======================================================================================================================
// MIPI TX
// ======================================================================================================================
#define MIPI_LANE  1  // 0 : 2LANE ,  1 : 4LANE
#define MIPI_MOD   2  // 0 : RAW 10,  1 : RAW16, 2 : YUV 8,  3 : YUV 10

#define MIPI_BYTE_CAL(WID)  ((!MIPI_MOD)?(((WID)*5)>>4):(MIPI_MOD==1||MIPI_MOD==2)?((WID)>>1):(((WID)*5)>>3))
//#define MIPI_FRQ   0  // 0 : 185.625, 1 : 371.25, 2 : 297    ,

#define MIPI_FN_INC_MODE		0		//*0 : Frame number fixed mode
										// 1 : Frame number increase mode
#define MIPI_FN_MAX				15		// Maximum Frame number

//*************************************************************************************************
// Application
//-------------------------------------------------------------------------------------------------
#define	model_USB_CX3			1		//*0 : OFF
										// 1 : ON

//****************************************************************************
// Extern function
//------------------------------------------------------
extern void ISPM2 ModeMipi(UINT anHtwo, UINT anVtwo, UINT anHwo, UINT anVwo);

#if(model_USB_CX3)
extern void USB_MenuCtrl_I2C(void);

#define ISP_KEY			0xE0
#define ISP_FREQ		0xE1
#define ISP_RES			0xE2
#define ISP_MIPI_RSTN	0xF0
#define ISP_TEST		0xFF

#endif

#endif

