/* **************************************************************************
 File Name	: 	BOOT_LIB_EN772.c
 Description	:	ISP
 Designer		:	Lee, Gyu Hong
 Date		:	20. 12. 01
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */

#include "spr_defs.h"
#undef model_ISP
#include "../Src/boot_main.h"
#define model_ISP	ISP_EN772
#include "../Src/boot_main.h"

//*************************************************************************************************
// EN772 Reg macro define
//-------------------------------------------------------------------------------------------------
#define _REG_BASE_				ISP_REG_BASE

#define CLI_VLOCKLr				(ValSft_R31(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_VLOCKLw(val)		_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L31(BitMask_01)))|ValSft_L31((val)&BitMask_01)))

#define CLI_VLOCKWr				(ValSft_R30(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_VLOCKWw(val)		_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L30(BitMask_01)))|ValSft_L30((val)&BitMask_01)))

#define CLI_VLOCKOr				(ValSft_R29(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_VLOCKOw(val)		_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L29(BitMask_01)))|ValSft_L29((val)&BitMask_01)))

#define CLI_UIRQF0r				(ValSft_R26(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_UIRQF0w(val)		_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L26(BitMask_01)))|ValSft_L26((val)&BitMask_01)))

#define CLI_UIRQF1r				(ValSft_R25(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_UIRQF1w(val)		_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L25(BitMask_01)))|ValSft_L25((val)&BitMask_01)))

#define CLI_UIRQP0r				(ValSft_R24(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_UIRQP0w(val)		_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L24(BitMask_01)))|ValSft_L24((val)&BitMask_01)))

#define CLI_UIRQP1r				(ValSft_R23(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_UIRQP1w(val)		_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L23(BitMask_01)))|ValSft_L23((val)&BitMask_01)))

#define CLI_ADCr				(ValSft_R20(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_ADCw(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L20(BitMask_01)))|ValSft_L20((val)&BitMask_01)))

#define CLI_MANUALr				(ValSft_R19(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_MANUALw(val)		_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L19(BitMask_01)))|ValSft_L19((val)&BitMask_01)))

#define CLI_B8UDr				(ValSft_R18(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define CLI_B8UDw(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L18(BitMask_01)))|ValSft_L18((val)&BitMask_01)))

#define VIRQI_ENr				(ValSft_R15(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define VIRQI_ENw(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L15(BitMask_01)))|ValSft_L15((val)&BitMask_01)))

#define VIRQW_ENr				(ValSft_R14(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define VIRQW_ENw(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L14(BitMask_01)))|ValSft_L14((val)&BitMask_01)))

#define VIRQO_ENr				(ValSft_R13(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define VIRQO_ENw(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L13(BitMask_01)))|ValSft_L13((val)&BitMask_01)))

#define VIRQF_EN0r				(ValSft_R10(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define VIRQF_EN0w(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L10(BitMask_01)))|ValSft_L10((val)&BitMask_01)))

#define VIRQF_EN1r				(ValSft_R09(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define VIRQF_EN1w(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L09(BitMask_01)))|ValSft_L09((val)&BitMask_01)))

#define VIRQP_EN0r				(ValSft_R08(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define VIRQP_EN0w(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L08(BitMask_01)))|ValSft_L08((val)&BitMask_01)))

#define VIRQP_EN1r				(ValSft_R07(_rd32(_REG_BASE_+(0x00fa<<2)))&BitMask_01)
#define VIRQP_EN1w(val)			_wr32(_REG_BASE_+(0x00fa<<2),(UINT)((_rd32(_REG_BASE_+(0x00fa<<2))&(~ValSft_L07(BitMask_01)))|ValSft_L07((val)&BitMask_01)))

#define CLI_CXALr				(ValSft_R27(_rd32(_REG_BASE_+(0x065e<<2)))&BitMask_01)
#define CLI_CXALw(val)			_wr32(_REG_BASE_+(0x065e<<2),(UINT)((_rd32(_REG_BASE_+(0x065e<<2))&(~ValSft_L27(BitMask_01)))|ValSft_L27((val)&BitMask_01)))

#define INT_ENr					(ValSft_R31(_rd32(_REG_BASE_+(0x0661<<2)))&BitMask_01)
#define INT_ENw(val)			_wr32(_REG_BASE_+(0x0661<<2),(UINT)((_rd32(_REG_BASE_+(0x0661<<2))&(~ValSft_L31(BitMask_01)))|ValSft_L31((val)&BitMask_01)))

#define INT_VALIDr				(ValSft_R30(_rd32(_REG_BASE_+(0x0661<<2)))&BitMask_01)
#define INT_VALIDw(val)			_wr32(_REG_BASE_+(0x0661<<2),(UINT)((_rd32(_REG_BASE_+(0x0661<<2))&(~ValSft_L30(BitMask_01)))|ValSft_L30((val)&BitMask_01)))

#define EXRISC_IRQr				(ValSft_R00(_rd32(_REG_BASE_+(0x0800<<2)))&BitMask_11)

#define OBUF_AUTO_FRST_ONr		(ValSft_R10(_rd32(_REG_BASE_+(0x0749<<2)))&BitMask_01)
#define OBUF_AUTO_FRST_ONw(val)	_wr32(_REG_BASE_+(0x0749<<2),(UINT)((_rd32(_REG_BASE_+(0x0749<<2))&(~ValSft_L10(BitMask_01)))|ValSft_L10((val)&BitMask_01)))

#define PPCK_PDr				(ValSft_R07(_rd32(_REG_BASE_+(0x0012<<2)))&BitMask_01)
#define PPCK_PDw(val)			_wr32(_REG_BASE_+(0x0012<<2),(UINT)((_rd32(_REG_BASE_+(0x0012<<2))&(~ValSft_L07(BitMask_01)))|ValSft_L07((val)&BitMask_01)))

#define TSDI_DO_OFFr			(ValSft_R02(_rd32(_REG_BASE_+(0x0744<<2)))&BitMask_01)
#define TSDI_DO_OFFw(val)		_wr32(_REG_BASE_+(0x0744<<2),(UINT)((_rd32(_REG_BASE_+(0x0744<<2))&(~ValSft_L02(BitMask_01)))|ValSft_L02((val)&BitMask_01)))

#define EXE_ANC_SELr			(ValSft_R02(_rd32(_REG_BASE_+(0x0701<<2)))&BitMask_01)
#define EXE_ANC_SELw(val)		_wr32(_REG_BASE_+(0x0701<<2),(UINT)((_rd32(_REG_BASE_+(0x0701<<2))&(~ValSft_L02(BitMask_01)))|ValSft_L02((val)&BitMask_01)))

#define ENC_ANC0_SELr			(ValSft_R01(_rd32(_REG_BASE_+(0x0701<<2)))&BitMask_01)
#define ENC_ANC0_SELw(val)		_wr32(_REG_BASE_+(0x0701<<2),(UINT)((_rd32(_REG_BASE_+(0x0701<<2))&(~ValSft_L01(BitMask_01)))|ValSft_L01((val)&BitMask_01)))

#define SDI_ENC_ANCI0_PNr		(ValSft_R12(_rd32(_REG_BASE_+(0x0747<<2)))&BitMask_12)
#define SDI_ENC_ANCI0_PNw(val)	_wr32(_REG_BASE_+(0x0747<<2),(UINT)((_rd32(_REG_BASE_+(0x0747<<2))&(~ValSft_L12(BitMask_12)))|ValSft_L12((val)&BitMask_12)))

#define SDI_ENC_ANCI0_LNr		(ValSft_R00(_rd32(_REG_BASE_+(0x0747<<2)))&BitMask_11)
#define SDI_ENC_ANCI0_LNw(val)	_wr32(_REG_BASE_+(0x0747<<2),(UINT)((_rd32(_REG_BASE_+(0x0747<<2))&(~ValSft_L00(BitMask_11)))|ValSft_L00((val)&BitMask_11)))

#define DS_ANC_ON_Ar			(ValSft_R31(_rd32(_REG_BASE_+(0x0757<<2)))&BitMask_01)
#define DS_ANC_ON_Aw(val)		_wr32(_REG_BASE_+(0x0757<<2),(UINT)((_rd32(_REG_BASE_+(0x0757<<2))&(~ValSft_L31(BitMask_01)))|ValSft_L31((val)&BitMask_01)))

#define R_URT0_ONr				(ValSft_R24(_rd32(_REG_BASE_+(0x0380<<2)))&BitMask_02)
#define R_URT0_ONw(val)			_wr32(_REG_BASE_+(0x0380<<2),(UINT)((_rd32(_REG_BASE_+(0x0380<<2))&(~ValSft_L24(BitMask_02)))|ValSft_L24((val)&BitMask_02)))

//PCHAN 21.1.29 macro add
#define LSPI_ONr				(ValSft_R31(_rd32(_REG_BASE_+(0x0380<<2)))&BitMask_01)
#define LSPI_ONw(val)			_wr32(_REG_BASE_+(0x0380<<2),(UINT)((_rd32(_REG_BASE_+(0x0380<<2))&(~ValSft_L31(BitMask_01)))|ValSft_L31((val)&BitMask_01)))

#define DUCC_MUXr				(ValSft_R12(_rd32(_REG_BASE_+(0x0380<<2)))&BitMask_02)
#define DUCC_MUXw(val)			_wr32(_REG_BASE_+(0x0380<<2),(UINT)((_rd32(_REG_BASE_+(0x0380<<2))&(~ValSft_L12(BitMask_02)))|ValSft_L12((val)&BitMask_02)))

#define R_URT1_ONr				(ValSft_R22(_rd32(_REG_BASE_+(0x0380<<2)))&BitMask_02)
#define R_URT1_ONw(val)			_wr32(_REG_BASE_+(0x0380<<2),(UINT)((_rd32(_REG_BASE_+(0x0380<<2))&(~ValSft_L22(BitMask_02)))|ValSft_L22((val)&BitMask_02)))

#define STX_UCC_MUXr			(ValSft_R08(_rd32(_REG_BASE_+(0x0380<<2)))&BitMask_02)
#define STX_UCC_MUXw(val)		_wr32(_REG_BASE_+(0x0380<<2),(UINT)((_rd32(_REG_BASE_+(0x0380<<2))&(~ValSft_L08(BitMask_02)))|ValSft_L08((val)&BitMask_02)))

#define MASK_CHADr				(ValSft_R16(_rd32(_REG_BASE_+(0x022e<<2)))&BitMask_09)
#define MASK_CHADw(val)			_wr32(_REG_BASE_+(0x022e<<2),(UINT)((_rd32(_REG_BASE_+(0x022e<<2))&(~ValSft_L16(BitMask_09)))|ValSft_L16((val)&BitMask_09)))

#define SPACE_CHAR_ID			' '


//----------------------------------------------------------------------------------------
#define ISP_IRQ_VLOCKL			0			// VLOCKI, Sensor 입력 Sync 기준
#define ISP_IRQ_VLOCKW			1			// VLOCKW, Sensor 입력 Sync 기준 (WDR 기준 Sync)
#define ISP_IRQ_VLOCKO			2			// VLOCKO, ISP 출력 Sync 기준(Low Shutter 제외하고는 VLOKCI와 VLOCKO가 동일 함.)
#define ISP_IRQ_USERI0			3			// User Interrupt I 0 (VLOCKI 기준)
#define ISP_IRQ_USERI1			4			// User Interrupt I 1 (VLOCKI 기준)
#define ISP_IRQ_USERO0			5			// User Interrupt O 0 (VLOCKO 기준)
#define ISP_IRQ_USERO1			6			// User Interrupt O 1 (VLOCKO 기준)
#define ISP_IRQ_COAX			7			// Coaxial Comm.
#define ISP_IRQ_ADC				8			// ADC

//	#define ISP_IRQ_UPST			8			// Upstream
//  #define ISP_IRQ_UPEND 			// ast, ihw, hl, milf, wldl, hh3,
//  #define ISP_IRQ_POS				// ry, 300
//  #define interrupt rqst 		4	// No.


//*************************************************************************************************
// EN772 functions
//-------------------------------------------------------------------------------------------------
#if 0
void WaitXus(UINT anUs)
{	// Wait X usec (Accuracy is low, Approximated )
	volatile UINT	i, j;

	for(j=0; j<anUs; j++){
		for(i=0; i<2; i++){
			asm("l.nop" : :);
		}
	}
}
#endif

#define POWER_ON_POST	    {PPCK_PDw(0);}
#define POWER_OFF_POST		{PPCK_PDw(1);}

#if(0)
#define POWER_ON_SDI        {TSDI_STX_POw(1); TSDI_DO_OFFw(0); ENC_ENw(1);}
#define POWER_OFF_SDI       {TSDI_STX_POw(0); TSDI_DO_OFFw(1); ENC_ENw(0);}

#define POWER_ON_EXSDI      POWER_ON_SDI {EXE_A_ENw(1); EXM_A_ENw(1);}
#define POWER_OFF_EXSDI     POWER_OFF_SDI {EXE_A_ENw(0); EXM_A_ENw(0);}
#endif

void isp(InitIsp)(void)
{


//PCHAN 21.1.29 settings for UART/ucc download

	// 2M 30P OUTPUT
	SetIsp(0x0,0xb233bc00);
	SetIsp(0x1,0xc0000000) ;
	SetIsp(0x12,0x3);
	SetIsp(0x20,0xa325700f);

	SetIsp(0x22,0x7000000f);
	SetIsp(0x23,0x3210);
	SetIsp(0x24,0x222);

	SetIsp(0x26,0x79c);
	SetIsp(0x27,0x1c);
	SetIsp(0x28,0x1c0000);
	SetIsp(0x29,0xb80000);
	SetIsp(0x2a,0x1);
	SetIsp(0x2b,0x2c);
	SetIsp(0x2c,0x370000);
	SetIsp(0x2d,0x2c0037);
	SetIsp(0x2f,0x0);


	SetIsp(0x59,0xe0300003);
	SetIsp(0x5a,0x8960464);
	SetIsp(0x5b,0x790448);
	SetIsp(0x5c,0x7a00000);
	SetIsp(0x5d,0x1000f);
	SetIsp(0x5e,0x0);
	SetIsp(0x5f,0xc000035f);

	 // ISP - EXSDI VER2.1 135M
	SetIsp(0x0013 , 0x00000002);
	SetIsp(0x0701 , 0x00000001);
	SetIsp(0x0744 , 0x00000002);
	SetIsp(0x0749 , 0x00003c38);
	SetIsp(0x0751 ,  0x28000000);
	SetIsp(0x0752 ,  0x00000230);
	SetIsp(0x0753 ,  0x01808800);
	SetIsp(0x0754 ,  0x02000080);
	SetIsp(0x0757 ,  0x80800000);
	SetIsp(0x074d ,  0x00000980);
	SetIsp(0x0764 ,  0x2b808476);
	SetIsp(0x0765 ,  0x07400820);
	SetIsp(0x0766 ,  0xc1000000);

	//BOX,FONT FOR UCC DOWNLOAD
	SetIsp(0x0271, 0x0	); // PCHAN 21.02.23
	SetIsp(0x0276, 0x7		);
	SetIsp(0x0280, 0x8000a0);
	SetIsp(0x0281, 0x1000000);
	SetIsp(0x0282, 0x8000a0);
	SetIsp(0x0283, 0x10006ba);
	SetIsp(0x0284, 0x204d7	);
	SetIsp(0x0285, 0x20900	);
	SetIsp(0x02c0, 0x807080 );
	SetIsp(0x02c1, 0x608080 );
	SetIsp(0x02c2, 0x40807a );
	SetIsp(0x0227, 0xe0020002);


    //UCC
    SetIsp(0x701,0x4 );
	SetIsp(0x738, 0x2001f0);
	SetIsp(0x739, 0xf001);
	SetIsp(0x73A, 0x20000094);
	SetIsp(0x73F, 0x80000000);

	STX_UCC_MUXw(0x3);
	MASK_CHADw(SPACE_CHAR_ID);

#if(0)
	POWER_OFF_EXSDI;
    POWER_OFF_POST;
    POWER_OFF_SDI;

	// BOX
	SetIsp(0x0271, 0x5      ); //
	SetIsp(0x0276, 0x7      ); //
	SetIsp(0x0282, 0x8000a0); //
	SetIsp(0x0283, 0x1000000); //
	SetIsp(0x0284, 0x8000a0); //
	SetIsp(0x0285, 0x10006ba); //
	SetIsp(0x0286, 0x204d7  ); //
	SetIsp(0x0287, 0x207b8  ); //
	SetIsp(0x02D0, 0x807080 ); //
	SetIsp(0x02D1, 0x608080 ); //
	SetIsp(0x02D2, 0x40807a ); //

	SetIsp(0x0227, 0x60020002); //
	SetIsp(0x0091, 0x00001f80); //

	// 720 60p setting
	SetIsp(0x0012, 0x11000000);
	SetIsp(0x0062, 0x08960464);
	SetIsp(0x0063, 0x07900448);
	SetIsp(0x0064, 0x0790000c);
	SetIsp(0x0065, 0x00020002);
	SetIsp(0x0066, 0x000003ca);
	SetIsp(0x0071, 0x80000000);

	SetIsp(0x0013, 0x13000000);
	SetIsp(0x0073, 0x0014001a);
	SetIsp(0x0074, 0x050002d0);
	SetIsp(0x0072, 0x867182ed);

	SetIsp(0x007b, 0x00000401);

	SetIsp(0x038d, 0x00002788);
	SetIsp(0x0622, 0x00000400);
	SetIsp(0x0684, 0x00000630);

    POWER_ON_POST;

    //EX-SID 135M setting
    SetIsp(0x001d, 0x00000017);
	SetIsp(0x001e, 0x00000d00);
	SetIsp(0x001f, 0x87078004);
	SetIsp(0x0674, 0x00000808);
	SetIsp(0x0622, 0x00000405);
	SetIsp(0x0681, 0x00024803);
	SetIsp(0x0684, 0x00003e38);
	SetIsp(0x0623, 0x00000000);
	SetIsp(0x001a, 0x01011501);
	SetIsp(0x0020, 0x25400157);
	SetIsp(0x0021, 0x00000000);
	SetIsp(0x0629, 0x00000001);
	SetIsp(0x06a1, 0x28000000);
	SetIsp(0x06a2, 0x00000230);
	SetIsp(0x06a3, 0x01808800);
	SetIsp(0x06a4, 0x02000080);
	SetIsp(0x06a5, 0x00933200);
	SetIsp(0x06a7, 0x80800000);
	SetIsp(0x0698, 0x00000980);
	SetIsp(0x06b4, 0x2b80847f);
	SetIsp(0x06b5, 0x07400820);
	SetIsp(0x06b6, 0x00000000);

	TSDI_PLL_BWw(0x5);
	TSDI_PLL_RESw(0x7);
	TSDI_SDI_SWGw(0x5);
	TSDI_RATEw(0x0);

    POWER_ON_EXSDI;

    //UCC ON
    //UCCI_ONw(1);
    //VT_ONw(1);
    VT_AO_SELw(0);
    EXRISC_RXVTw(1);
    VT_A_MAX_THw(0x200);
    VT_A_UPPER_THw(0x1F0);
    VT_A_LOWER_THw(0xF);
    VT_A_LATCH_CNTw_M(0x1);

	EXE_ANC_A_SELw_M(2);
	DS_ANC_ON_Aw_M(1);

//    SetIsp(0xA0, GetIsp(0xA0) | 0xA00A000A);//AUTO_ANCI_ONw(0);   ANCI_ONw(1);   ANCI_LINE0w(10);   ANCI_LINE1w(10);    DS_ANC_ONw(1);
//    SetIsp(0xA1, GetIsp(0xA1) | 0x00016002);//ANCI_HSTw(2/*8*/);   ANCI_WDw(22/*16*/);
#endif
}

void isp(InitPeri)(void)
{
	//MUX
	R_URT0_ONw(0x3);		//UART RX,TX Enable


	//PCHAN 21.1.29 settings for UART/ucc download
	LSPI_ONw(0x0);
	DUCC_MUXw(0x2);


}

void ISPM0 isp(IntIsp)(void)
{
	CLI_VLOCKLw(1);	VIRQI_ENw(0);
	CLI_VLOCKWw(1);	VIRQW_ENw(0);
	CLI_VLOCKOw(1);	VIRQO_ENw(0);
	CLI_UIRQF0w(1);	VIRQF_EN0w(0);
	CLI_UIRQF1w(1);	VIRQF_EN1w(0);
	CLI_UIRQP0w(1);	VIRQP_EN0w(0);
	CLI_UIRQP1w(1);	VIRQP_EN1w(0);
	CLI_CXALw(1);	INT_VALIDw(0);	INT_ENw(0);

	//CLI_ADCw(1);	ADC_INT_ENw(0);
	if(EXRISC_IRQr&(0x1<<ISP_IRQ_ADC   )) { CLI_ADCw(1); extern void ISPM0 IsrAdc(void); IsrAdc();}
}

