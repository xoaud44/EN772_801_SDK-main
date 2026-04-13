/* **************************************************************************
 File Name	:	EN772_SENS_OS02H10.c
 Description:	EN772 - OS02H10 2M Sensor device driver
 Designer	:	Jo, Hongrae
 Date		:	22. 05. 13
 Copyright ⓒ Dcod Co., Ltd. All Rights Reserved.
*************************************************************************** */

#undef model_Sens
#include "../Src/dev.h"
#define model_Sens	SENS_OS02H10
#include "../Src/dev.h"
#include "SENS_Common.h"

// -----------------------------------------------------------------------------------------
// pre define & table
// -----------------------------------------------------------------------------------------
#define gwTblSens0			Sens(gwTblSens0)
#define gTblSensEa			Sens(gTblSensEa)

#define gbAeHssFltTbl		Sens(gbAeHssFltTbl)
#define gnAeShtTbl			Sens(gnAeShtTbl)
#define LibAeShtIntp		Sens(LibAeShtIntp)

#define gbAeGainTbl			Sens(gbAeGainTbl)
#define gTblSensEa_LWDR		Sens(gTblSensEa_LWDR)
#define gwTblSens0_LWDR		Sens(gwTblSens0_LWDR)

extern BYTE gbInModeRes;

#define AE_SHTMAX_OFST	17 // Maximum Exposure(Need Check)
#define AE_SHTMIN_OFST	1 // Minimum Exposure

#define AE_SHTMAX		(nMok-AE_SHTMAX_OFST)

// Gain Max : Analog x15.5 (23.8 + 0.2) + Digital x31 (30.08)
#define AE_GAIN_UNIT_MAX		(243/*(AGC_EXT)*/) //  														// Sensor gain step by Unit
#define AE_GAIN_UNIT_EA			(1)																			// Sensor gain Unit EA
#define AE_GAIN_UNIT_OVR		(304/*DGC (304EA)*/)														// Sensor gain extended step
#define AE_GAIN_UNIT_OVR2		(140)    																		// ISP gain extended step

const int Sens(AE_GAIN_TOTAL) = ((((AE_GAIN_UNIT_MAX*AE_GAIN_UNIT_EA)+AE_GAIN_UNIT_OVR)+AE_GAIN_UNIT_OVR2)*1.0);
const int Sens(AE_GAIN_TOTAL2) = 0;

#define AE_GAIN_DENORMAL(val)	(ifdiv8(val*(int)(1.0f*256.f)))		// 171211 LH : int floating

#define AE_HSS_FLT_EA		(sizeof(gbAeHssFltTbl))
#define AE_SHT_TBL_EA		(sizeof(gnAeShtTbl)/8)


// -----------------------------------------------------------------------------------------
// LINE-WDR Configuration
// -----------------------------------------------------------------------------------------

#define AE_LWDR_2P_RHS1			(0x13)

#define AE_LWDR_2P_L0_MAX		(gnInModeVtw - 17 - AE_LWDR_2P_S1_MAX)		// L0 Max shutter line at DOL 2P
#define AE_LWDR_2P_L0_MIN		(1)											// L0 Max shutter line at DOL 2P

#define AE_LWDR_2P_S1_MAX		(18)										// S1 Max shutter line at DOL 2P
#define AE_LWDR_2P_S1_MIN		(1)											// S1 Max shutter line at DOL 2P


// -----------------------------------------------------------------------------------------
// initial

	// Sensor Master (Device ID : 0x78)
	// MIPI 2 Lane
	// INCK : 27MHz

	// Normal Initial
	// ACTIVE : 1928 x 1088
	// V Total : 1125
	// Output Format : RAW12
	const WORD gwTblSens0[][5] = {//adr  25p	 30p	 50p	 60p
								{0xfd,	0x00,	0x00,	0x00,	0x00},
								{0x20,	0x00,	0x00,	0x00,	0x00},
								{0x53,	0xfe,	0xfe,	0xfe,	0xfe},
								{0x54,	0x7f,	0x7f,	0x7f,	0x7f},
								{0x61,	0x7a,	0x96,	0x4e,	0x60},	// mpll_divp_8lsb //a8
								{0x62,	0x00,	0x00,	0x00,	0x00},	// mpll_divp_2msb
								{0x63,	0x05,	0x05,	0x03,	0x03},	// mpll_prediv
								{0x64,	0x01,	0x01,	0x00,	0x00},	// mpll_divout
								{0x65,	0x00,	0x00,	0x00,	0x00},	// mpll_divsys
								{0x66,	0x03,	0x03,	0x03,	0x03},	// mpll_divbit
								{0x67,	0x00,	0x00,	0x00,	0x00},	// mpll_predivp
								{0x8d,	0x00,	0x00,	0x00,	0x00},	// mipi_rst.mipi_pd
								{0x8e,	0x07,	0x07,	0x07,	0x07},	// mipi_hsize_4msb
								{0x8f,	0x88,	0x88,	0x88,	0x88},	// mipi_hsize_8lsb
								{0x90,	0x04,	0x04,	0x04,	0x04},	// mipi_vsize_4msb
								{0x91,	0x40,	0x40,	0x40,	0x40},	// mipi_vsize_8lsb
								{0x95,	0x56,	0x56,	0x88,	0x88},
								{0x98,	0x78,	0x78,	0x88,	0x88},
								{0x97,	0x2c,	0x2c,	0x2c,	0x2c},	// data id for long frame raw1
								{0x99,	0x2c,	0x2c,	0x2c,	0x2c},	// data id for emb, raw12
								{0x9a,	0x2c,	0x2c,	0x2c,	0x2c},	// data id for short frame raw
								{0xa1,	0x02,	0x02,	0x05,	0x05},	//
								{0xb6,	0x40,	0x40,	0x40,	0x40},	// mipi 2lane
								{0x23,	0x00,	0x00,	0x00,	0x00},	// pll_predivp
								{0x24,	0x05,	0x05,	0x05,	0x05},	// pll_prediv
								{0x26,	0x44,	0x45,	0x44,	0x44},	// pll_divp //4d
								{0x29,	0x00,	0x00,	0x00,	0x00},	// pll_divdac
								{0x2a,	0x03,	0x03,	0x03,	0x03},	// pll_divpump
								{0x31,	0x80,	0x80,	0x90,	0x90},	// clk_mode
								{0x32,	0x04,	0x04,	0x04,	0x04},	// clk_mode2
								{0x33,	0x00,	0x00,	0x00,	0x00},	// ao_mode_en
								{0x38,	0x00,	0x00,	0x00,	0x00},	// lvds_en
								{0x55,	0x00,	0x00,	0x00,	0x00},	// pclk_in_sel
								{0xf5,	0x01,	0x01,	0x01,	0x01},	// osc_cal_en
								{0xfd,	0x01,	0x01,	0x01,	0x01},
								{0x03,	0x00,	0x00,	0x00,	0x00},	// exp1 msb
								{0x04,	0x04,	0x04,	0x04,	0x04},	// exp1 lsb
								{0x06,	0x00,	0x00,	0x00,	0x00},
								{0x09,	0x00,	0x00,	0x01,	0x01},
								{0x0a,	0xd0,	0xd0,	0x00,	0x00},
								{0x24,	0xff,	0xff,	0xff,	0xff},	// again
//								{0x3e,	0x34,	0x34,	0x34,	0x34},	// HCG
								{0x3e,	0x30,	0x30,	0x30,	0x30},	// LCG
								{0x3f,	0x01,	0x01,	0x01,	0x01},	// mirror
								{0x01,	0x01,	0x01,	0x01,	0x01},
								{0x11,	0x40,	0x40,	0x40,	0x40},	// [6]db_shutter
								{0x14,	0x65,	0x65,	0x65,	0x65},
								{0x15,	0x00,	0x00,	0x00,	0x00},
								{0x16,	0x95,	0x95,	0x95,	0x95},
								{0x18,	0xf3,	0xf3,	0xf3,	0xf3},
								{0x19,	0x47,	0x47,	0x47,	0x47},
								{0x1a,	0x03,	0x03,	0x03,	0x03},	// 01
								{0x1b,	0x50,	0x50,	0x50,	0x50},	// 70
								{0x1c,	0xf0,	0xf0,	0xf0,	0xf0},	// f2  // icomp1/icomp2
								{0x1d,	0x3d,	0x3d,	0x3d,	0x3d},
								{0x1e,	0x00,	0x00,	0x00,	0x00},	// col_comp1_cap_sel
								{0x1f,	0x27,	0x27,	0x27,	0x27},	// ipix
								{0x21,	0x74,	0x74,	0x74,	0x74},	// ramp bias sel
								{0x22,	0x90,	0x90,	0x90,	0x90},	// vrhv
								{0x25,	0x00,	0x00,	0x00,	0x00},
								{0x26,	0x77,	0x77,	0x77,	0x77},	// vrnv1/vrnv2
								{0x27,	0xf9,	0xf9,	0xf9,	0xf9},	// vcap
								{0x2a,	0x4e,	0x4e,	0x4e,	0x4e},	// ramp_cur_code(adc_range)
								{0x2e,	0x28,	0x28,	0x28,	0x28},
								{0x34,	0xf6,	0xf6,	0xf6,	0xf6},	// vbl up/dn
								{0x35,	0x22,	0x22,	0x22,	0x22},	//
								{0x36,	0xa2,	0xa2,	0xa2,	0xa2},	//
								{0x50,	0x00,	0x00,	0x00,	0x00},	// p0
								{0x51,	0x08,	0x08,	0x08,	0x08},	// p1
								{0x52,	0x07,	0x07,	0x07,	0x07},	// P2
								{0x53,	0x00,	0x00,	0x00,	0x00},	// p3
								{0x55,	0x35,	0x35,	0x35,	0x35},
								{0x56,	0x01,	0x01,	0x01,	0x01},
								{0x57,	0x0a,	0x0a,	0x0a,	0x0a},
								{0x59,	0x01,	0x01,	0x01,	0x01},
								{0x5a,	0x01,	0x01,	0x00,	0x00},
								{0x5b,	0x4d,	0x4e,	0x21,	0x19},	//
								{0x5d,	0x08,	0x08,	0x08,	0x08},
								{0x5e,	0x00,	0x00,	0x00,	0x00},	// p12,rowsg
								{0x5f,	0x1d,	0x1d,	0x1d,	0x1d},	// p13,rowsel
								{0x60,	0x1e,	0x1e,	0x1e,	0x1e},	// p14,scg
								{0x68,	0x05,	0x05,	0x05,	0x05},
								{0x69,	0x04,	0x04,	0x04,	0x04},	// p24
								{0x6a,	0x00,	0x00,	0x00,	0x00},
								{0x70,	0x64,	0x64,	0x64,	0x64},	// p31,rst_d0
								{0x71,	0x15,	0x15,	0x15,	0x15},	// p32,rst_d1
								{0x72,	0x42,	0x42,	0x42,	0x42},	// p33,sig_d0
								{0x7b,	0x40,	0x40,	0x40,	0x40},	// p43
								{0x80,	0x08,	0x08,	0x08,	0x08},
								{0x83,	0x04,	0x04,	0x08,	0x08},
								{0x85,	0x04,	0x04,	0x14,	0x14},
								{0x86,	0x2d,	0x2d,	0x2d,	0x2d},
								{0x8a,	0xf9,	0xf9,	0xf9,	0xf9},
								{0x95,	0x25,	0x25,	0x25,	0x25},
								{0x97,	0x10,	0x10,	0x10,	0x10},
								{0x99,	0x30,	0x30,	0x30,	0x30},
								{0x9f,	0x10,	0x10,	0x10,	0x10},	// p90,rowsel
								{0xa8,	0x10,	0x10,	0x10,	0x10},	// p99,rowsg
								{0xad,	0x00,	0x00,	0x00,	0x00},	// p106,restg
								{0xb0,	0x63,	0x63,	0x63,	0x63},	// sc1_1
								{0xb1,	0x63,	0x63,	0x63,	0x63},	// sc1_2
								{0xb2,	0x63,	0x63,	0x63,	0x63},	// sc1_3
								{0xb3,	0x63,	0x63,	0x63,	0x63},	// sc1_4
								{0xb4,	0x61,	0x61,	0x61,	0x61},	// sc2_1
								{0xb5,	0x61,	0x61,	0x61,	0x61},	// sc2_2
								{0xb6,	0x61,	0x61,	0x61,	0x61},	// sc2_3
								{0xb7,	0x61,	0x61,	0x61,	0x61},	// sc2_4
								{0xb8,	0x77,	0x77,	0x77,	0x77},	// vbl_1/2_scg0
								{0xb9,	0x66,	0x66,	0x66,	0x66},	// vbl_3/4_scg0
								{0xba,	0x07,	0x07,	0x07,	0x07},	// vofs_1
								{0xbb,	0x07,	0x07,	0x07,	0x07},	// vofs_2
								{0xbc,	0x07,	0x07,	0x07,	0x07},	// vofs_3
								{0xbd,	0x07,	0x07,	0x07,	0x07},	// vofs_4
								//psrr
								{0x29,	0x0a,	0x0a,	0x0a,	0x0a},	// ramp_psrr_sw_gain
								{0x2b,	0x03,	0x03,	0x03,	0x03},	// ramp_psrr_bias_sel
								{0x30,	0x04,	0x04,	0x04,	0x04},	// ramp_psnc_cap2_ctrl
								{0x92,	0x05,	0x05,	0x05,	0x05},
								{0xc4,	0x00,	0x00,	0x00,	0x00},	//
								{0xc5,	0x00,	0x00,	0x00,	0x00},	//
								{0xc6,	0x13,	0x13,	0x13,	0x13},	//
								{0xc7,	0x6d,	0x6d,	0x6d,	0x6d},	//
								{0xc9,	0x00,	0x00,	0x00,	0x00},	//

								{0xd0,	0x77,	0x77,	0x77,	0x77},	// vbl_1/2_scg1
								{0xd1,	0x66,	0x66,	0x66,	0x66},	// vbl_3/4_scg1
								{0xd5,	0x0e,	0x11,	0x0f,	0x12},	// col_en1_num_8lsb //11
								{0xd7,	0x35,	0x40,	0x36,	0x43},	// col_en2_num_8lsb //40
								{0xdc,	0x01,	0x01,	0x01,	0x01},	// ulp pwd en
								{0xdd,	0x01,	0x01,	0x01,	0x01},	// ulp start
								{0xde,	0x04,	0x04,	0x04,	0x04},	// ulp end
								{0xfd,	0x02,	0x02,	0x02,	0x02},
								{0x68,	0x02,	0x02,	0x02,	0x02},	// [1]high/low 8 bit
								{0x6d,	0x5d,	0x5d,	0x5d,	0x5d},	// blc en
								{0x6e,	0xdc,	0xdc,	0xdc,	0xdc},	// auto trigger
								{0x78,	0x70,	0x70,	0x70,	0x70},	// blc k
								{0x79,	0x70,	0x70,	0x70,	0x70},
								{0x7a,	0x70,	0x70,	0x70,	0x70},
								{0x7b,	0x70,	0x70,	0x70,	0x70},
								{0x80,	0x60,	0x60,	0x60,	0x60},
								{0x81,	0x60,	0x60,	0x60,	0x60},
								{0x82,	0x12,	0x12,	0x12,	0x12},
								{0x83,	0x60,	0x60,	0x60,	0x60},
								{0x84,	0x60,	0x60,	0x60,	0x60},
								{0x9f,	0x12,	0x12,	0x12,	0x12},

								{0x72,	0x00,	0x00,	0x00,	0x00},	// black offset
								{0x73,	0x00,	0x00,	0x00,	0x00},
								{0x74,	0x00,	0x00,	0x00,	0x00},
								{0x75,	0x00,	0x00,	0x00,	0x00},
								// temperature sensor
								{0xfd,	0x06,	0x06,	0x06,	0x06},
								{0x00,	0x04,	0x04,	0x04,	0x04},	// r_tmp_slope_h[7:0]
								{0x01,	0x7c,	0x7c,	0x7c,	0x7c},	// r_tmp_slope_l[7:0]
								{0x02,	0xbf,	0xbf,	0xbf,	0xbf},	// r_tmp_offset_3[7:0]
								{0x03,	0x86,	0x86,	0x86,	0x86},	// r_tmp_offset_2[7:0]
								{0x04,	0xbd,	0xbd,	0xbd,	0xbd},	// r_tmp_offset_1[7:0]
								{0x05,	0x02,	0x02,	0x02,	0x02},	// r_tmp_offset_0[7:0]
								{0xfd,	0x02,	0x02,	0x02,	0x02},
								{0x52,	0xff,	0xff,	0xff,	0xff},
								{0xfd,	0x01,	0x01,	0x01,	0x01},
								{0xfd,	0x00,	0x00,	0x00,	0x00},
								{0xb1,	0x02,	0x02,	0x02,	0x02},	// [1]mipi_en
								{0xfd,	0x01,	0x01,	0x01,	0x01}
								};

	// LWDR Table
	// ACTIVE : 1928 x 1088
	// V Total : 1125
	// Output Format : RAW10
	const WORD gwTblSens0_LWDR[][3] = {
								//ADDR	25p		30p
								{0xfd,	0x00,	0x00},
								{0x20,	0x00,	0x00},
								{0x53,	0xfe,	0xfe},
								{0x54,	0x7f,	0x7f},
								{0x61,	0x68,	0x4e},
								{0x63,	0x05,	0x03},
								{0x64,	0x00,	0x00},
								{0x65,	0x00,	0x00},
								{0x66,	0x02,	0x02},
								{0x67,	0x00,	0x00},
								{0x8d,	0x00,	0x00},
								{0x8e,	0x07,	0x07},
								{0x8f,	0x88,	0x88},
								{0x90,	0x04,	0x04},
								{0x91,	0x40,	0x40},
								{0x95,	0x88,	0x88},
								{0x98,	0x88,	0x88},
								{0x9a,	0x2b,	0x2b},
								{0xb6,	0x40,	0x40},
								{0x23,	0x00,	0x00},
								{0x24,	0x05,	0x05},
								{0x26,	0x44,	0x49},
								{0x29,	0x00,	0x00},
								{0x2a,	0x03,	0x03},
								{0x31,	0x90,	0x90},
								{0x32,	0x04,	0x04},
								{0x33,	0x00,	0x00},
								{0x38,	0x00,	0x00},
								{0x55,	0x00,	0x00},
								{0xf5,	0x01,	0x01},
								{0xfd,	0x01,	0x01},
								{0x03,	0x01,	0x01},
								{0x04,	0x00,	0x00},
								{0x4c,	0x00,	0x00},
								{0x4d,	0x04,	0x04},
								{0x24,	0xff,	0xff},
								{0x45,	0xff,	0xff},
								{0x09,	0x00,	0x00},
								{0x0a,	0x00,	0x00},
								{0x31,	0x60,	0x60}, // [6] : 0 - Variable, 1 - Fixed HDR
//								{0x3e,	0x3c,	0x3c},	// 0x3C : HCG
								{0x3e,	0x30,	0x30},	// 0x30 : LCG
								{0x3f,	0x01,	0x01},
								{0x01,	0x01,	0x01},
								{0x11,	0x40,	0x40},
								{0x14,	0x65,	0x65},
								{0x15,	0x00,	0x00},
								{0x16,	0x95,	0x95},
								{0x18,	0xf3,	0xf3},
								{0x19,	0x47,	0x47},
								{0x1a,	0x03,	0x03},
								{0x1b,	0x50,	0x50},
								{0x1c,	0xf0,	0xf0},
								{0x1d,	0x3d,	0x3d},
								{0x1e,	0x00,	0x00},
								{0x1f,	0x27,	0x27},
								{0x21,	0x74,	0x74},
								{0x22,	0x90,	0x90},
								{0x25,	0x00,	0x00},
								{0x26,	0x77,	0x77},
								{0x27,	0xf9,	0xf9},
								{0x2a,	0x4e,	0x4e},
								{0x2e,	0x28,	0x28},
								{0x34,	0xf6,	0xf6},
								{0x35,	0x22,	0x22},
								{0x36,	0xa2,	0xa2},
								{0x50,	0x00,	0x00},
								{0x51,	0x08,	0x08},
								{0x52,	0x07,	0x07},
								{0x53,	0x00,	0x00},
								{0x55,	0x35,	0x35},
								{0x56,	0x01,	0x01},
								{0x57,	0x0a,	0x0a},
								{0x59,	0x01,	0x01},
								{0x5b,	0x1c,	0x19},
								{0x5d,	0x08,	0x08},
								{0x5e,	0x00,	0x00},
								{0x5f,	0x1d,	0x1d},
								{0x60,	0x1e,	0x1e},
								{0x68,	0x05,	0x05},
								{0x69,	0x04,	0x04},
								{0x6a,	0x00,	0x00},
								{0x70,	0x64,	0x64},
								{0x71,	0x15,	0x15},
								{0x72,	0x42,	0x42},
								{0x7b,	0x40,	0x40},
								{0x80,	0x08,	0x08},
								{0x86,	0x2d,	0x2d},
								{0x8a,	0xf9,	0xf9},
								{0x95,	0x25,	0x25},
								{0x97,	0x10,	0x10},
								{0x99,	0x30,	0x30},
								{0x9f,	0x10,	0x10},
								{0xa8,	0x10,	0x10},
								{0xad,	0x00,	0x00},
								{0xb0,	0x63,	0x63},
								{0xb1,	0x63,	0x63},
								{0xb2,	0x63,	0x63},
								{0xb3,	0x63,	0x63},
								{0xb4,	0x61,	0x61},
								{0xb5,	0x61,	0x61},
								{0xb6,	0x61,	0x61},
								{0xb7,	0x61,	0x61},
								{0xb8,	0x77,	0x77},
								{0xb9,	0x66,	0x66},
								{0xba,	0x07,	0x07},
								{0xbb,	0x07,	0x07},
								{0xbc,	0x07,	0x07},
								{0xbd,	0x07,	0x07},
								{0x29,	0x0a,	0x0a},
								{0x2b,	0x03,	0x03},
								{0x30,	0x04,	0x04},
								{0x92,	0x05,	0x05},
								{0xc4,	0x00,	0x00},
								{0xc5,	0x00,	0x00},
								{0xc6,	0x13,	0x13},
								{0xc7,	0x6d,	0x6d},
								{0xc9,	0x00,	0x00},
								{0xd0,	0x77,	0x77},
								{0xd1,	0x66,	0x66},
								{0xd5,	0x10,	0x10},
								{0xd7,	0x3a,	0x3d},
								{0xdc,	0x00,	0x00},
								{0xdd,	0x01,	0x01},
								{0xde,	0x04,	0x04},
								{0xfd,	0x02,	0x02},
								{0x68,	0x02,	0x02},
								{0x6d,	0x5d,	0x5d},
								{0x6e,	0xdc,	0xdc},
								{0x78,	0x70,	0x70},
								{0x79,	0x70,	0x70},
								{0x7a,	0x70,	0x70},
								{0x7b,	0x70,	0x70},
								{0x80,	0x60,	0x60},
								{0x81,	0x60,	0x60},
								{0x82,	0x12,	0x12},
								{0x83,	0x60,	0x60},
								{0x84,	0x60,	0x60},
								{0x9f,	0x12,	0x12},

								{0x72,	0x00,	0x00},
								{0x73,	0x00,	0x00},
								{0x74,	0x00,	0x00},
								{0x75,	0x00,	0x00},

								{0xf4,	0x00,	0x00},
								{0xfd,	0x06,	0x06},
								{0x00,	0x04,	0x04},
								{0x01,	0x7c,	0x7c},
								{0x02,	0xbf,	0xbf},
								{0x03,	0x86,	0x86},
								{0x04,	0xbd,	0xbd},
								{0x05,	0x02,	0x02},
								{0xfd,	0x02,	0x02},
								{0x52,	0xff,	0xff},
								{0xfd,	0x01,	0x01},
								{0xfd,	0x00,	0x00},
								{0xb1,	0x02,	0x02},
								{0xfd,	0x01,	0x01}
							};


//----------------------------------------------------------------------------------------

const UINT gTblSensEa		= numberof(gwTblSens0);
const UINT gTblSensEa_LWDR  = numberof(gwTblSens0_LWDR);

// -----------------------------------------------------------------------------------------
// Gain //3e, 3f, 40
// -----------------------------------------------------------------------------------------
	const BYTE 	gbAeGainTbl[][3]   = {
	// x1 = F_1
	// x2, x3 = F_2
	// x4, x5, x6, x7 = F_4
	// x8, x9, x10, x11, x12, x13, x14, x15, x16 = F_8
	// : 0 ~ 24 dB
	// N[7:4], F[3:0], ISP_Gain(0.1dB*n)          dB
									{1 , 0	, 0},	// 0
									{1 , 0	, 1},	// 0.1
									{1 , 0	, 2},	// 0.2
									{1 , 0	, 3},	// 0.3
									{1 , 0	, 4},	// 0.4
									{1 , 1	, 0},	// 0.527
									{1 , 1	, 1},	// 0.627
									{1 , 1	, 2},	// 0.727
									{1 , 1	, 3},	// 0.827
									{1 , 1	, 4},	// 0.927
									{1 , 2	, 0},	// 1.023
									{1 , 2	, 1},	// 1.123
									{1 , 2	, 2},	// 1.223
									{1 , 2	, 3},	// 1.323
									{1 , 2	, 4},	// 1.423
									{1 , 3	, 0},	// 1.493
									{1 , 3	, 1},	// 1.593
									{1 , 3	, 2},	// 1.693
									{1 , 3	, 3},	// 1.793
									{1 , 4	, 0},	// 1.938
									{1 , 4	, 1},	// 2.038
									{1 , 4	, 2},	// 2.138
									{1 , 4	, 3},	// 2.238
									{1 , 5	, 0},	// 2.362
									{1 , 5	, 1},	// 2.462
									{1 , 5	, 2},	// 2.562
									{1 , 5	, 3},	// 2.662
									{1 , 6	, 0},	// 2.766
									{1 , 6	, 1},	// 2.866
									{1 , 6	, 2},	// 2.966
									{1 , 6	, 3},	// 3.066
									{1 , 7	, 0},	// 3.152
									{1 , 7	, 1},	// 3.252
									{1 , 7	, 2},	// 3.352
									{1 , 7	, 3},	// 3.452
									{1 , 8	, 0},	// 3.522
									{1 , 8	, 1},	// 3.622
									{1 , 8	, 2},	// 3.722
									{1 , 9	, 0},	// 3.876
									{1 , 9	, 1},	// 3.976
									{1 , 9	, 2},	// 4.076
									{1 , 9	, 3},	// 4.176
									{1 , 10 , 0},	// 4.217
									{1 , 10 , 1},	// 4.317
									{1 , 10 , 2},	// 4.417
									{1 , 11 , 0},	// 4.545
									{1 , 11 , 1},	// 4.645
									{1 , 11 , 2},	// 4.745
									{1 , 12 , 0},	// 4.861
									{1 , 12 , 1},	// 4.961
									{1 , 12 , 2},	// 5.061
									{1 , 13 , 0},	// 5.166
									{1 , 13 , 1},	// 5.266
									{1 , 13 , 2},	// 5.366
									{1 , 14 , 0},	// 5.46
									{1 , 14 , 1},	// 5.56
									{1 , 14 , 2},	// 5.66
									{1 , 15 , 0},	// 5.745
									{1 , 15 , 1},	// 5.845
									{1 , 15 , 2},	// 5.945
									{2 , 0	, 0},	// 6.021
									{2 , 0	, 1},	// 6.121
									{2 , 0	, 2},	// 6.221
									{2 , 1	, 3},	// 6.288
									{2 , 1	, 4},	// 6.388
									{2 , 2	, 0},	// 6.547
									{2 , 2	, 1},	// 6.647
									{2 , 2	, 2},	// 6.747
									{2 , 3	, 3},	// 6.799
									{2 , 3	, 4},	// 6.899
									{2 , 4	, 0},	// 7.044
									{2 , 4	, 1},	// 7.144
									{2 , 4	, 2},	// 7.244
									{2 , 5	, 3},	// 7.282
									{2 , 5	, 4},	// 7.382
									{2 , 6	, 0},	// 7.513
									{2 , 6	, 1},	// 7.613
									{2 , 7	, 2},	// 7.739
									{2 , 7	, 3},	// 7.839
									{2 , 8	, 0},	// 7.959
									{2 , 8	, 1},	// 8.059
									{2 , 8	, 2},	// 8.159
									{2 , 9	, 3},	// 8.173
									{2 , 10 , 0},	// 8.383
									{2 , 10 , 1},	// 8.483
									{2 , 11 , 2},	// 8.587
									{2 , 11 , 3},	// 8.687
									{2 , 12 , 0},	// 8.787
									{2 , 12 , 1},	// 8.887
									{2 , 13 , 2},	// 8.982
									{2 , 13 , 3},	// 9.082
									{2 , 14 , 0},	// 9.173
									{2 , 14 , 1},	// 9.273
									{2 , 15 , 2},	// 9.36
									{2 , 15 , 3},	// 9.46
									{3 , 0	, 0},	// 9.542
									{3 , 1	, 1},	// 9.722
									{3 , 1	, 2},	// 9.822
									{3 , 1	, 3},	// 9.822
									{3 , 2	, 0},	// 9.897
									{3 , 2	, 1},	// 9.997
									{3 , 3	, 2},	// 10.069
									{3 , 3	, 3},	// 10.169
									{3 , 4	, 1},	// 10.338
									{3 , 5	, 2},	// 10.403
									{3 , 5	, 3},	// 10.503
									{3 , 6	, 0},	// 10.565
									{3 , 7	, 1},	// 10.725
									{3 , 7	, 2},	// 10.825
									{3 , 8	, 0},	// 10.881
									{3 , 9	, 1},	// 11.035
									{3 , 9	, 2},	// 11.135
									{3 , 9	, 3},	// 11.235
									{3 , 10 , 1},	// 11.286
									{3 , 10 , 2},	// 11.386
									{3 , 11 , 3},	// 11.535
									{3 , 12 , 1},	// 11.581
									{3 , 13 , 2},	// 11.724
									{3 , 14 , 0},	// 11.765
									{3 , 15 , 1},	// 11.904
									{3 , 15 , 2},	// 11.904
									{3 , 15 , 3},	// 11.904
									{4 , 0	, 0},	// 12.041
									{4 , 0	, 1},	// 12.141
									{4 , 1	, 2},	// 12.176
									{4 , 2	, 3},	// 12.308
									{4 , 3	, 4},	// 12.439
									{4 , 4	, 0},	// 12.568
									{4 , 5	, 1},	// 12.695
									{4 , 6	, 2},	// 12.82
									{4 , 7	, 3},	// 12.943
									{4 , 7	, 4},	// 12.943
									{4 , 8	, 0},	// 13.064
									{4 , 8	, 1},	// 13.164
									{4 , 9	, 2},	// 13.184
									{4 , 10 , 3},	// 13.302
									{4 , 11 , 4},	// 13.419
									{4 , 12 , 0},	// 13.534
									{4 , 13 , 1},	// 13.647
									{4 , 14 , 2},	// 13.759
									{4 , 14 , 3},	// 13.859
									{4 , 15 , 4},	// 13.87
									{5 , 0	, 0},	// 13.979
									{5 , 1	, 1},	// 14.087
									{5 , 2	, 2},	// 14.194
									{5 , 3	, 3},	// 14.299
									{5 , 4	, 0},	// 14.403
									{5 , 5	, 1},	// 14.506
									{5 , 6	, 2},	// 14.608
									{5 , 7	, 3},	// 14.708
									{5 , 8	, 0},	// 14.807
									{5 , 9	, 1},	// 14.905
									{5 , 10 , 2},	// 15.002
									{5 , 11 , 3},	// 15.098
									{5 , 12 , 0},	// 15.193
									{5 , 13 , 1},	// 15.287
									{5 , 14 , 2},	// 15.38
									{5 , 15 , 3},	// 15.472
									{6 , 1	, 0},	// 15.653
									{6 , 2	, 1},	// 15.742
									{6 , 3	, 2},	// 15.83
									{6 , 4	, 0},	// 15.918
									{6 , 5	, 1},	// 16.004
									{6 , 6	, 2},	// 16.09
									{6 , 9	, 0},	// 16.341
									{6 , 10 , 1},	// 16.424
									{6 , 11 , 2},	// 16.505
									{6 , 12 , 0},	// 16.586
									{6 , 13 , 1},	// 16.666
									{6 , 14 , 2},	// 16.745
									{7 , 0	, 0},	// 16.902
									{7 , 2	, 1},	// 17.056
									{7 , 2	, 2},	// 17.156
									{7 , 4	, 0},	// 17.207
									{7 , 6	, 1},	// 17.355
									{7 , 6	, 2},	// 17.455
									{7 , 8	, 0},	// 17.501
									{7 , 8	, 1},	// 17.601
									{7 , 10 , 2},	// 17.645
									{7 , 12 , 0},	// 17.786
									{7 , 14 , 1},	// 17.925
									{7 , 14 , 2},	// 17.925
									{7 , 14 , 3},	// 17.925
									{7 , 14 , 4},	// 17.925
									{8 , 0	, 0},	// 18.062
									{8 , 1	, 1},	// 18.130
									{8 , 2	, 2},	// 18.196
									{8 , 4	, 3},	// 18.329
									{8 , 5	, 4},	// 18.395
									{8 , 8	, 0},	// 18.588
									{8 , 10 , 1},	// 18.715
									{8 , 12 , 2},	// 18.84
									{8 , 14 , 3},	// 18.963
									{8 , 14	, 4},	// 18.988
									{9 , 0	, 0},	// 19.085
									{9 , 0	, 1},	// 19.145
									{9 , 2	, 2},	// 19.205
									{9 , 4	, 3},	// 19.323
									{9 , 6	, 4},	// 19.439
									{9 , 8	, 0},	// 19.554
									{9 , 9	, 1},	// 19.61143
									{9 , 11 , 2},	// 19.724
									{9 , 12 , 3},	// 19.78
									{10, 0	, 0},	// 20
									{10, 2	, 1},	// 20.108
									{10, 4	, 2},	// 20.214
									{10, 6	, 3},	// 20.32
									{10, 8	, 0},	// 20.424
									{10, 10 , 1},	// 20.527
									{10, 12 , 2},	// 20.628
									{10, 14 , 3},	// 20.729
									{11, 0	, 0},	// 20.828
									{11, 2	, 1},	// 20.926
									{11, 4	, 2},	// 21.023
									{11, 6	, 3},	// 21.119
									{11, 8	, 0},	// 21.214
									{11, 10 , 1},	// 21.308
									{11, 12 , 2},	// 21.401
									{11, 14 , 3},	// 21.493
									{12, 0	, 0},	// 21.584
									{12, 3	, 1},	// 21.718
									{12, 5	, 2},	// 21.807
									{12, 7	, 3},	// 21.894
									{12, 10 , 0},	// 22.025
									{12, 12 , 1},	// 22.11
									{12, 14 , 2},	// 22.195
									{13, 1	, 0},	// 22.320
									{13, 3	, 1},	// 22.403
									{13, 6	, 2},	// 22.526
									{13, 8	, 0},	// 22.607
									{13, 10 , 1},	// 22.687
									{13, 10 , 2},	// 22.687
									{14, 0	, 0},	// 22.923
									{14, 3	, 1},	// 23.038
									{14, 5	, 2},	// 23.114
									{14, 8	, 0},	// 23.227
									{14, 10 , 1},	// 23.302
									{15, 0	, 0},	// 23.522
									{15, 2	, 1},	// 23.594
									{15, 5	, 2},	// 23.701
									{15, 8	, 0},	// 23.807
									{15, 8	, 1},	// 23.907
									{15, 8	, 2}	// 24.007
								};

	// Digital Gain Table (304 EA)
	const BYTE 	gbAeGainTbl_Dgc[][2]   = {
							//  N   F
								{1 , 0 },
								{1 , 1 },
								{1 , 2 },
								{1 , 3 },
								{1 , 4 },
								{1 , 5 },
								{1 , 6 },
								{1 , 7 },
								{1 , 8 },
								{1 , 9 },
								{1 , 10},
								{1 , 11},
								{1 , 12},
								{1 , 13},
								{1 , 14},
								{1 , 15},
								{1 , 16},
								{1 , 17},
								{1 , 18},
								{1 , 19},
								{1 , 20},
								{1 , 21},
								{1 , 22},
								{1 , 23},
								{1 , 24},
								{1 , 25},
								{1 , 26},
								{1 , 27},
								{1 , 28},
								{1 , 29},
								{1 , 30},
								{1 , 31},
								{1 , 32},
								{1 , 33},
								{1 , 34},
								{1 , 35},
								{1 , 36},
								{1 , 37},
								{1 , 38},
								{1 , 39},
								{1 , 40},
								{1 , 41},
								{1 , 42},
								{1 , 43},
								{1 , 44},
								{1 , 45},
								{1 , 46},
								{1 , 47},
								{1 , 48},
								{1 , 49},
								{1 , 50},
								{1 , 51},
								{1 , 52},
								{1 , 53},
								{1 , 54},
								{1 , 55},
								{1 , 56},
								{1 , 57},
								{1 , 58},
								{1 , 59},
								{1 , 61},
								{1 , 63},
								{2 , 1 },
								{2 , 3 },
								{2 , 5 },
								{2 , 7 },
								{2 , 9 },
								{2 , 11},
								{2 , 13},
								{2 , 15},
								{2 , 17},
								{2 , 19},
								{2 , 21},
								{2 , 23},
								{2 , 25},
								{2 , 27},
								{2 , 29},
								{2 , 31},
								{2 , 33},
								{2 , 35},
								{2 , 37},
								{2 , 39},
								{2 , 41},
								{2 , 43},
								{2 , 45},
								{2 , 47},
								{2 , 49},
								{2 , 51},
								{2 , 53},
								{2 , 55},
								{2 , 57},
								{2 , 59},
								{2 , 61},
								{2 , 63},
								{3 , 1 },
								{3 , 3 },
								{3 , 5 },
								{3 , 7 },
								{3 , 9 },
								{3 , 11},
								{3 , 13},
								{3 , 15},
								{3 , 17},
								{3 , 19},
								{3 , 21},
								{3 , 23},
								{3 , 25},
								{3 , 27},
								{3 , 29},
								{3 , 31},
								{3 , 33},
								{3 , 35},
								{3 , 38},
								{3 , 41},
								{3 , 44},
								{3 , 47},
								{3 , 50},
								{3 , 53},
								{3 , 56},
								{3 , 59},
								{3 , 62},
								{4 , 1 },
								{4 , 4 },
								{4 , 7 },
								{4 , 10},
								{4 , 13},
								{4 , 16},
								{4 , 19},
								{4 , 22},
								{4 , 25},
								{4 , 28},
								{4 , 31},
								{4 , 34},
								{4 , 37},
								{4 , 40},
								{4 , 43},
								{4 , 46},
								{4 , 49},
								{4 , 52},
								{4 , 55},
								{4 , 58},
								{4 , 62},
								{5 , 2 },
								{5 , 6 },
								{5 , 10},
								{5 , 14},
								{5 , 18},
								{5 , 22},
								{5 , 26},
								{5 , 30},
								{5 , 34},
								{5 , 38},
								{5 , 42},
								{5 , 46},
								{5 , 50},
								{5 , 54},
								{5 , 58},
								{5 , 62},
								{6 , 2 },
								{6 , 6 },
								{6 , 10},
								{6 , 14},
								{6 , 18},
								{6 , 23},
								{6 , 28},
								{6 , 33},
								{6 , 38},
								{6 , 43},
								{6 , 48},
								{6 , 53},
								{6 , 58},
								{6 , 63},
								{7 , 4 },
								{7 , 9 },
								{7 , 14},
								{7 , 19},
								{7 , 24},
								{7 , 29},
								{7 , 34},
								{7 , 39},
								{7 , 44},
								{7 , 49},
								{7 , 55},
								{7 , 61},
								{8 , 3 },
								{8 , 9 },
								{8 , 15},
								{8 , 21},
								{8 , 27},
								{8 , 33},
								{8 , 39},
								{8 , 45},
								{8 , 52},
								{8 , 59},
								{9 , 2 },
								{9 , 9 },
								{9 , 16},
								{9 , 23},
								{9 , 30},
								{9 , 37},
								{9 , 44},
								{9 , 51},
								{9 , 59},
								{10, 3 },
								{10, 11},
								{10, 19},
								{10, 27},
								{10, 35},
								{10, 43},
								{10, 51},
								{10, 59},
								{11, 3 },
								{11, 11},
								{11, 19},
								{11, 28},
								{11, 37},
								{11, 46},
								{11, 55},
								{12, 0 },
								{12, 9 },
								{12, 18},
								{12, 27},
								{12, 37},
								{12, 47},
								{12, 57},
								{13, 3 },
								{13, 13},
								{13, 23},
								{13, 33},
								{13, 43},
								{13, 53},
								{13, 63},
								{14, 9 },
								{14, 19},
								{14, 29},
								{14, 39},
								{14, 50},
								{14, 61},
								{15, 8 },
								{15, 19},
								{15, 31},
								{15, 43},
								{15, 55},
								{16, 3 },
								{16, 15},
								{16, 27},
								{16, 39},
								{16, 51},
								{16, 63},
								{17, 12},
								{17, 25},
								{17, 38},
								{17, 51},
								{18, 0 },
								{18, 13},
								{18, 27},
								{18, 41},
								{18, 55},
								{19, 5 },
								{19, 20},
								{19, 35},
								{19, 50},
								{20, 1 },
								{20, 16},
								{20, 31},
								{20, 46},
								{20, 61},
								{21, 13},
								{21, 29},
								{21, 45},
								{21, 61},
								{22, 13},
								{22, 29},
								{22, 46},
								{22, 63},
								{23, 16},
								{23, 33},
								{23, 50},
								{24, 3 },
								{24, 21},
								{24, 39},
								{24, 57},
								{25, 12},
								{25, 31},
								{25, 50},
								{26, 5 },
								{26, 24},
								{26, 43},
								{26, 63},
								{27, 19},
								{27, 39},
								{27, 60},
								{28, 17},
								{28, 38},
								{28, 59},
								{29, 16},
								{29, 38},
								{29, 60},
								{30, 18},
								{30, 40},
								{30, 63},
								{31, 22},
								{31, 45},
								{31, 63}
								};

// -----------------------------------------------------------------------------------------
// AE
// -----------------------------------------------------------------------------------------

	const BYTE 	gbAeHssFltTbl[]   = {
					               	0,
									68,
									41,
									28,
									22,
									17,
									15,
									14,
									13,
									12,
									10,
									9 ,
									8 ,
									7 ,
									6 ,
									6 ,
									6 ,
									6 ,
									6 ,
									6 ,
									6 ,
									5 ,
									5 ,
									5 ,
									5 ,
									4 ,
									4 ,
									4 ,
									4 ,
									4 ,
									4 ,
									3 ,
									3 ,
									3 ,
									3 ,
									3 ,
									3 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									1 ,
									1 ,
									1 ,
									1
									};

	const UINT	gnAeShtTbl[][2]   = {
									{0	, 128	  },
									{14 , 150	  },
									{28 , 176	  },
									{42 , 207	  },
									{56 , 243	  },
									{70 , 286	  },
									{84 , 336	  },
									{98 , 395	  },
									{112, 464	  },
									{126, 546	  },
									{140, 641	  },
									{154, 753	  },
									{168, 885	  },
									{182, 1040	  },
									{196, 1222	  },
									{210, 1436	  },
									{224, 1687	  },
									{238, 1982	  },
									{252, 2329	  },
									{266, 2736	  },
									{280, 3215	  },
									{294, 3777	  },
									{308, 4438	  },
									{322, 5214	  },
									{336, 6126	  },
									{350, 7197	  },
									{364, 8456	  },
									{378, 9935	  },
									{392, 11673   },
									{406, 13715   },
									{420, 16114   },
									{434, 18932   },
									{448, 22243   },
									{462, 26134   },
									{476, 30705   },
									{490, 36075   },
									{504, 42384   },
									{518, 49797   },
									{532, 58507   },
									{546, 68740   },
									{560, 80762   },
									{574, 94887   },
									{588, 111483  },
									{602, 130981  },
									{616, 153889  },
									{630, 180804  },
									{644, 212427  },
									{658, 249580  },
									{672, 293231  },
									{686, 344516  },
									{700, 404771  },
									{714, 475565  },
									{728, 558740  },
									{742, 656462  },
									{756, 771276  },
									{770, 906170  },
									{784, 1064657 },
									{798, 1250863 },
									{812, 1469636 },
									{826, 1726672 },
									{840, 2028663 },
									{854, 2383471 },
									{868, 2800334 },
									{882, 3290106 },
									{896, 3865538 },
									{910, 4541611 },
									{924, 5335928 },
									{938, 6269168 },
									{952, 7365631 },
									{966, 8653862 },
									{980, 10167401}
									};

// -----------------------------------------------------------------------------------------
// Functions
// -----------------------------------------------------------------------------------------
void LibRdesIsp(int aiResMode, int aiWdrMode)
{
	UNUSED_ARG(aiResMode);

	// MIPI RX Configuration
	LibISPtoSENS_Intf(\
		/* MIPI or LVDS */\
		(MIPI),\
		/* 1, 2, 4 LANE */\
		(_2LANE),\
		/* 12BIT(Nor) or 10BIT(WDR) */\
		(aiWdrMode == MN_OFF) ? (_12BIT) : (_10BIT),\
		/* 3210, 10, 0 */\
		(_10),\
		/* Word Count */\
		(aiWdrMode == MN_OFF) ? (0xB4C) : (0x96A),\
		/* MIPI Line information or Virtual channel mode */\
		(_MIPI_VC),\
		(aiWdrMode));
}

void LibInitSens(int aiMode, int aiOption)
{	// OS02H10, Sensor Master mode
	// aiMode   - 0 : Normal 30p, 1 : normal 60p
	// aiOption - 0 : OFF, 1 : DOL 2P

	UINT i;
	static BYTE bInitSet = 0x1;

	if(bInitSet){
		// Sensor - H/W Reset
		GpioSetLo(GPIO_SRSTN);	WaitUs(10000);		GpioSetHi(GPIO_SRSTN);	WaitUs(10000);

		for(i=0; i<10; i++) {
			if(i2c_write(SENS_OMNI_DEV,1,0) == 0) {
				gbSensorOff = 0;
				TxStrNoIRQ("SI2C connected.", 0, 0);
				break;
			}
			WaitUs(1000);
		}
		if(gbSensorOff) TxStrNoIRQ("SI2C not connected.", 0, 0);

		bInitSet = 0x0;
	}

	// ISP - LVDS / MIPI Set
//	TxStrNoIRQ("aiMode ", aiMode, 2);
//	TxStrNoIRQ("aiOption ", aiOption, 2);

	LibRdesIsp(aiMode, aiOption);

	// Shutter Speed Max
	gnAeNorMax = gnInModeVtw-AE_SHTMAX_OFST;

//	Table Address :						0		1		2		3		4
//	const WORD gwTblSens0[][5] = 	  //adr 	25p	 	30p	 	50p	 	60p
//	const WORD gwTblSens0_LWDR[][3] = //ADDR	25p		30p

	// Table Mapping
	BYTE bMode = 0;

	switch(aiMode)
	{
		case 0: // 25p, 30p
			bMode = MODE_SYSFREQ(2, 1); // (60Hz ? A : B)
			break;
		case 1: // 50p, 60p
			bMode = (aiOption)? MODE_SYSFREQ(2, 1) : MODE_SYSFREQ(4, 3); // (60Hz ? A : B)
			break;
	};

	// Sensor - Adapt Initial Table
	if(aiOption) // WDR
	{
		for (i=0; i<gTblSensEa_LWDR; i++)	{SetSens(gwTblSens0_LWDR[i][0], (BYTE)gwTblSens0_LWDR[i][bMode]);}

		// L-S Distance(ReadOut)
		SetSens(0xfd, 0x1);
		SetSens(0xd8, 0x0);
		SetSens(0xd9, AE_LWDR_2P_RHS1); // Max 18 Line

		if (aiOption==1) {			// DOL 2P
//			gnAeLWdrMaxL0	= 1090/*1125 - 17 - S_MAX = 1108 - S_MAX*/;
			gnAeLWdrMaxL0	= AE_LWDR_2P_L0_MAX;
			gnAeLWdrMaxS1	= AE_LWDR_2P_S1_MAX;  /*Page1, 0xd8, 0xd9*/;

			gnAeLWdrMinL0	= AE_LWDR_2P_L0_MIN;
			gnAeLWdrMinS1	= AE_LWDR_2P_S1_MIN;
		}
//		TxStrNoIRQ("HDR Mode : ", aiMode, 2);
	}
	else // Normal
	{
		for (i=0; i<gTblSensEa; i++)	{SetSens(gwTblSens0[i][0], (BYTE)gwTblSens0[i][bMode]);}
//		TxStrNoIRQ("Nor Mode : ", aiMode, 2);
	}

	WaitUs(1000); // delay for stabilize
}

void ISPM Sens(AE_SHTLw)(UINT val)
{
	SetSens(0xfd, 0x1);	// Page 1
	SetSens(0x03, (val>>8) & 0xff);
	SetSens(0x04, (val & 0xff));
	SetSens(0x1,   0x1); // Mirror, Flip, Gain, Shutter Update Enable
}

void ISPM Sens(AE_SHTSw)(UINT val)
{
	SetSens(0xfd, 0x1); // Page 1
	SetSens(0x4c, (val>>8) & 0xff);
	SetSens(0x4d, (val & 0xff));
	SetSens(0x1,   0x1); // Mirror, Flip, Gain, Shutter Update Enable
}

// Normal AGC
void ISPM Sens(AE_AGCw)(UINT val)
{
	static UINT dgcb, b_dgcb_L, b_dgcb_S; // ISP Gain

	// Sensor Gain
	SetSens(0xfd, 0x1); // Page 1

	dgcb = MAX(0x100, (0x100 + (gbAeGainTbl[val][2]*3)));

	SetSens(0x24, ((gbAeGainTbl[val][0]<<4) | gbAeGainTbl[val][1]) ); // Long Sensor N[7:4] | Sensor F[3:0]
	SetIsp(0x138, ((b_dgcb_L<<16) | b_dgcb_L));
	SetIsp(0x139, ((b_dgcb_L<<16) | b_dgcb_L));
	b_dgcb_L = dgcb; // Delay 1 Frame

	if(gbModeWdrOn_L){
	SetSens(0x45, ((gbAeGainTbl[val][0]<<4) | gbAeGainTbl[val][1])); // Sensor N[7:4] | // Sensor F[3:0]
	SetIsp(0x13a, ((b_dgcb_S<<16) | b_dgcb_S));
	SetIsp(0x13b, ((b_dgcb_S<<16) | b_dgcb_S));
	b_dgcb_S = dgcb; // Delay 1 Frame
	}

	SetSens(0x1,   0x1); // Mirror, Flip, Gain, Shutter Update Enable
}

void ISPM Sens(AE_DGCw)(UINT val)
{
	static UINT DGain_N = 0, DGain_F = 0;

	// Sensor DGC
	SetSens(0xfd, 0x1); // Page 1
	DGain_N = gbAeGainTbl_Dgc[val][0]; // 5bit
	DGain_F = gbAeGainTbl_Dgc[val][1]; // 6bit

	// Long
	SetSens(0xcd, ((DGain_N<<6)|DGain_F) & 0xff); //[7:0] - Long Digital Gain LSB [7:0] - 1x ~ 32x [Calc : (Val/64)]
	SetSens(0xcf, ((DGain_N<<2) & 0x70)); //[6:4] - Long Digital Gain MSB [10:8]

	if(gbModeWdrOn_L){
	SetSens(0xce, ((DGain_N<<6)|DGain_F) & 0xff); //[7:0] - Short Digital Gain LSB [7:0] - 1x ~ 32x [Calc : (Val/64)]
	DGain_N = (DGain_N>>2);
	DGain_N = ((DGain_N<<4)|(DGain_N));
	SetSens(0xcf, DGain_N & 0xFF); //[6:4] - Long Digital Gain MSB [10:8]
	}

	SetSens(0x1,   0x1); // Mirror, Flip, Gain, Shutter Update Enable
}

void ISPM Sens(AE_FREQw)(UINT val, UINT val1)
{
	UNUSED_ARG(val); // VMAX
	UNUSED_ARG(val1);// HMAX
	#if(0)
	UINT nHTotal = 0, nVTotal = 0;
	SetSens(0xfd, 0x1); // Select Page 1

	//Horizontal Total (Read Only)
	nHTotal = ((GetSens(0xda)<<8) | (GetSens(0xdb)));
	TxStrNoIRQ("nHTotal : ",nHTotal, 4);
	//Vertical Total (Read Only)
	nVTotal = ((GetSens(0x4e)<<8) | (GetSens(0x4f)));
	TxStrNoIRQ("nVTotal : ",nVTotal, 4);
	#endif
}

//----------------------------------------------------------------------------------------

UINT ISPM LibAeShtLine(UINT anLine)	// Fixed
{
	UINT i;
	UINT nShtDb = 0;
	const UINT nShtLine = anLine * 0x80;

	for(i=1; i<AE_SHT_TBL_EA; i++) {
		if (nShtLine<gnAeShtTbl[i][1]) {
			nShtDb = LibUtlInterp1D (nShtLine, gnAeShtTbl[i-1][1], gnAeShtTbl[i][1], gnAeShtTbl[i-1][0], gnAeShtTbl[i][0]);
			break;
		}
	}
	return nShtDb;
}

void ISPM LibAeShtIntp(int aiVal, const UINT anTblEa, const UINT anFltEa, UINT* apnShtFlt, UINT* apnShtInt)	// Fixed
{
 	UINT	nShtFlt=0;
	UINT	nShtInt=0;
	UINT 	i;

	for(i=1; i<anTblEa; i++) {
		if (aiVal<(int)gnAeShtTbl[i][0]) {
			nShtFlt = LibUtlInterp1D (aiVal, gnAeShtTbl[i-1][0], gnAeShtTbl[i][0], gnAeShtTbl[i-1][1], gnAeShtTbl[i][1]);
			nShtInt = nShtFlt>>7;

			if (nShtInt<anFltEa)		nShtFlt = LibUtlInterp1D (nShtFlt, (nShtInt<<7), (nShtInt<<7)+0x80, 0, gbAeHssFltTbl[nShtInt]);
			else 						nShtFlt = 0;

			break;
		}
	}
	*apnShtFlt = nShtFlt;
	*apnShtInt = nShtInt;
}

WORD ISPM AeSHT(int aiVal, UINT anManual, UINT anManualVal)
{	// Shutter driver
//** Sensor Spec : Shutter 1 to 1110(VMAX - 15)
	UINT	nMok = gnInModeVtw;
	UINT	nRem = 0;
	UINT	nShtMax = 0;
	static 	UINT	gnShtFlt = 0;
	UINT	nShtInt = 0;

	if (gnAeState==0){ // High Shutter - Only ISP Gain
		AE_AGCw(0x0);
		AE_DGCw(0x0);
		LibAePrgain_L(LibAePrgainIntp(gnShtFlt));
	}

	LibAeShtIntp (aiVal, AE_SHT_TBL_EA, AE_HSS_FLT_EA, &gnShtFlt, &nShtInt);

	if(anManual){	// Shutter : Manual
	  nMok 	= (UINT)(MAX(((int)anManualVal - AE_SHTMAX_OFST), (int)0))/gnInModeVtw;
	  nMok 	= ((nMok*gnInModeVtw)+gnInModeVtw);

	  nShtMax = AE_SHTMAX;
	  nRem = MINMAX(anManualVal, AE_SHTMIN_OFST, nShtMax);
	}
	else { // Shutter : Auto
	  nMok 	= gnInModeVtw; // 1125
	  nShtMax = AE_SHTMAX; // 15
	  nRem 	= MINMAX(nShtInt, AE_SHTMIN_OFST, nShtMax); // 1 ~ 1110
	}

	AE_SHTLw(nRem);

	DebugDisp(gbAeDebugOn, Dec, "SHT_int__d", 1, 24, nRem		)
	DebugDisp(gbAeDebugOn, Dec, "SHT_flt__d", 2, 24, gnShtFlt	)

	return ((WORD)(nRem));
}

void ISPM AeAGC(int aiVal)
{	// AGC driver
   	static int	giAgc;
	static int  iChk;
	const UINT nAGC_LMT = AE_GAIN_DENORMAL(AE_SENS_AGC_LMT_NOR);
	static UINT nLWdrGain;
	static UINT nDgc;

#if(0)
	giAgc = AE_GAIN_DENORMAL(aiVal);
	giAgc = MINMAX(giAgc, 0, (AE_GAIN_UNIT_MAX*AE_GAIN_UNIT_EA)+AE_GAIN_UNIT_OVR);

	// WDR GAIN
	if(giAgc <= (int)nAGC_LMT){
		giAeLWdrGain = 0x0;
	}
	else
	{
		LibAeGainIntp((aiVal-nAGC_LMT), &nLWdrGain);			//Calculation 0.1dB
		giAeLWdrGain = (int)nLWdrGain;
	}

	// AGC, DGC
	if(giAgc >= AE_GAIN_UNIT_MAX) // Sensor AGC
	{
		nDgc = giAgc - AE_GAIN_UNIT_MAX;
		giAgc = (AE_GAIN_UNIT_MAX-1);
	}
	else
	{
		nDgc = 0;
	}
#else
	giAgc = AE_GAIN_DENORMAL(aiVal);		// 171211 LH
	giAgc = MINMAX(giAgc, 0, ((AE_GAIN_UNIT_MAX*AE_GAIN_UNIT_EA)+AE_GAIN_UNIT_OVR+AE_GAIN_UNIT_OVR2));

	if(giAgc <= (int)nAGC_LMT){												//AGC+HCG

		if ((giAgc-AE_GAIN_UNIT_OVR2) >= 0) {
			giAgc = giAgc - AE_GAIN_UNIT_OVR2;
			iChk = 1;

			if(giAgc >= AE_GAIN_UNIT_MAX) // Sensor AGC
			{
				nDgc = giAgc - AE_GAIN_UNIT_MAX;
				giAgc = (AE_GAIN_UNIT_MAX-1);
			}
			else	nDgc = 0;
		}
		else 	iChk = 0;

		giAeLWdrGain = 0x0;
	}

	else{
		if ((giAgc-AE_GAIN_UNIT_OVR2) >= 0)		iChk = 1;

		LibAeGainIntp((aiVal-AE_SENS_AGC_LMT_WDR), &nLWdrGain);			//Calculation 0.1dB
		giAeLWdrGain = (int)nLWdrGain;
		giAgc = (nAGC_LMT - AE_GAIN_UNIT_OVR2);							//AGC MAX
	}

	SetSens(0xFD, 0x01);
	SetSens(0x3E, ((iChk)?(0x34):(0x30)));
	SetSens(0x01, 0x1); // Gain Update Enable

#endif

	// Adapt Gain
	if (gnAeState!=0)	{
		AE_AGCw(giAgc);
		AE_DGCw(MAX(nDgc, 0));
	}

	DebugDisp(gbAeDebugOn, Hex, "AGC0____", 5, 24, (iChk<<16)|giAgc)
	DebugDisp(gbAeDebugOn, Hex, "DGC_____", 6, 24, nDgc )
	DebugDisp(gbAeDebugOn, Hex, "WDR_GAIN", 7, 24, giAeLWdrGain)
}


// -------------------------------------------------------------------------------------
// LINE WDR
WORD ISPM AeSHT_LWDR(int aiMode, int aiVal, int aiVal1)
{	// Shutter driver for Line WDR
	// aiMode : 0 : off, 1: 2 page
	// aiVal  : Long
	// aiVal1 : short1
	UNUSED_ARG(aiMode);

	static	UINT	gnShtFlt_L, gnShtFlt_S = 0;
	UINT	nShtInt;
	int tgt_L ;
	int tgt_S1;

	if (gnAeState==0){
		AE_AGCw(0x0);
		AE_DGCw(0x0);
		LibAePrgain_L(MAX(gnAgc_L, 0x100));
		LibAePrgain_S(MAX(gnAgc_S1, 0x100));
	}

	// - Calc Flt, Shutter
	// Long
	LibAeShtIntp (aiVal, AE_SHT_TBL_EA, AE_HSS_FLT_EA, &gnShtFlt_L, &nShtInt); // Flt_Agc
	tgt_L = (int)nShtInt;
	gnSht_L		= tgt_L;	// Long   Exposure Shutter line
	gnAgc_L = LibAePrgainIntp(gnShtFlt_L); // L_Flt_Table

	//Short
	LibAeShtIntp (aiVal1, AE_SHT_TBL_EA, AE_HSS_FLT_EA, &gnShtFlt_S, &nShtInt);
	tgt_S1 = (int)nShtInt;
	gnSht_S1	= tgt_S1;   // Short1 Exposure Shutter line
	gnAgc_S1 = LibAePrgainIntp(gnShtFlt_S); // S1_Flt_Table


	// Adapt L, S Shutter
	AE_SHTLw(tgt_L );
	AE_SHTSw(tgt_S1);

	if (PAR0F==0x3530) {
		DebugDisp(gbAeDebugOn, Dec, "SHT0___d", 0, 24, tgt_L  	)
		DebugDisp(gbAeDebugOn, Dec, "SHT1___d", 1, 24, tgt_S1 	)
	} else {
		DebugDisp(gbAeDebugOn, Dec, "SHT0___d", 0, 24, gnSht_L 	)
		DebugDisp(gbAeDebugOn, Dec, "SHT1___d", 1, 24, gnSht_S1	)
	}

	DebugDisp(gbAeDebugOn, Dec, "SHT_fltL_d", 2, 24, gnShtFlt_L	)
	DebugDisp(gbAeDebugOn, Dec, "SHT_fltL_d", 3, 24, gnShtFlt_S	)

	return (0);		// LH TMP

}

void ISPM AeAGC_LWDR(int aiMode, int aiVal, int aiVal1)
{
	// AGC driver for Line WDR
	// aiMode : 0: off, 1: 2 page
	// aiVal : Long
	// aiVal1 : short1

	UNUSED_ARG(aiMode);
	UNUSED_ARG(aiVal1);

//	status = GetSens(0x3e);
	//N[8], N[7:4], F[3:0], ISP_Gain(0.1dB*n)          dB
	//{0,	1 ,	0  , 0},	// 0
//	status = ((status & ~0x10) | (gbAeGainTbl[val][0]<<4)); // x2 bit
//	SetSens(0x3e, status); // Sensor N[8] = 0xaa = x10.625, (Gain X2 = x)

	static int	giAgcL, giAgcS1;
	static int  iChk;
	static UINT nLWdrGain;
	static UINT nDgc;

	const UINT nLWDR_AGC_LMT = AE_GAIN_DENORMAL(AE_SENS_AGC_LMT_WDR);

	// Calc Gain
	// WDR GAIN
#if(0)
	if(giAgcL <= (int)nLWDR_AGC_LMT){												//AGC+HCG
		giAeLWdrGain = 0x0;
	}
	else{
		LibAeGainIntp((aiVal-AE_SENS_AGC_LMT_WDR), &nLWdrGain); 					//Calculation 0.1dB
		giAeLWdrGain = (int)nLWdrGain;
//		giAgcL = (nLWDR_AGC_LMT - AE_GAIN_UNIT_OVR);							//AGC MAX
	}

	// Long
	giAgcL = AE_GAIN_DENORMAL(aiVal);		// 171211 LH
	giAgcL = MINMAX(giAgcL, 0, (AE_GAIN_UNIT_MAX*AE_GAIN_UNIT_EA)+AE_GAIN_UNIT_OVR);

	// AGC, DGC
	if(giAgcL >= AE_GAIN_UNIT_MAX) // Sensor AGC
	{
		nDgc = giAgcL - AE_GAIN_UNIT_MAX;
		giAgcL = (AE_GAIN_UNIT_MAX-1);
	}
	else	nDgc = 0;
#else

	giAgcL = AE_GAIN_DENORMAL(aiVal);		// 171211 LH
	giAgcL = MINMAX(giAgcL, 0, ((AE_GAIN_UNIT_MAX*AE_GAIN_UNIT_EA)+AE_GAIN_UNIT_OVR+AE_GAIN_UNIT_OVR2));

	if(giAgcL <= (int)nLWDR_AGC_LMT){												//AGC+HCG

		if ((giAgcL-AE_GAIN_UNIT_OVR2) >= 0) {
			giAgcL = giAgcL - AE_GAIN_UNIT_OVR2;
			iChk = 1;

			if(giAgcL >= AE_GAIN_UNIT_MAX) // Sensor AGC
			{
				nDgc = giAgcL - AE_GAIN_UNIT_MAX;
				giAgcL = (AE_GAIN_UNIT_MAX-1);
			}
			else	nDgc = 0;
		}
		else 	iChk = 0;

		giAeLWdrGain = 0x0;
	}

	else{
		if ((giAgcL-AE_GAIN_UNIT_OVR2) >= 0)		iChk = 1;

		LibAeGainIntp((aiVal-AE_SENS_AGC_LMT_WDR), &nLWdrGain);						//Calculation 0.1dB
		giAeLWdrGain = (int)nLWdrGain;
		giAgcL = (nLWDR_AGC_LMT - AE_GAIN_UNIT_OVR2);							//AGC MAX
	}

	SetSens(0xFD, 0x01);
	SetSens(0x3E, ((iChk)?(0x3C):(0x30)));
	SetSens(0x01, 0x1); // Gain Update Enable

#endif

	// Short
	giAgcS1 = giAgcL;

	if (gnAeState!=0){
		// Long - 0xcd : [7:6] + 0xcf [6:4] = x31
//		LibAePrgain_L(0x100);
//		LibAePrgain_S(0x100);

		AE_AGCw(giAgcL);
		AE_DGCw(MAX(nDgc, 0));
	}

	DebugDisp(gbAeDebugOn, Hex, "AGC0____", 5, 24, (iChk<<16)|giAgcL)
	DebugDisp(gbAeDebugOn, Hex, "DGC_____", 6, 24, nDgc )
	DebugDisp(gbAeDebugOn, Hex, "WDR_GAIN", 7, 24, (giAeLWdrGain))
}
// -----------------------------------------------------------------------------------------
// AWB
// -----------------------------------------------------------------------------------------
	//Designer 	:
	//Date		:
	const s64 glMtxCf[9][6] =		{	// RT, Y 350
									{		  37775768524347LL, 	   -125046378515LL, 	   -205316951752LL, 		  -288230791LL, 		  -160587428LL, 		   -60895279LL},
									{		   9774170568803LL, 		  5817670480LL, 		 28980430425LL, 			35552954LL, 			-3343185LL, 			 6308543LL},
									{		  93296543869357LL, 		400450369966LL, 		451130345567LL, 		  1227950615LL, 		   715815188LL, 		   792875845LL},
									{		 -37246468554120LL, 		-74441862060LL, 	   -138662554715LL, 		  -309275096LL, 		  -104262982LL, 		  -191054252LL},
									{		 124731863585928LL, 		208743154460LL, 		242344750033LL, 		   540872346LL, 		   226848258LL, 		   312837330LL},
									{		  24877863727647LL, 		 65734004053LL, 		232996295665LL, 		   392303063LL, 		   162089800LL, 		   474775737LL},
									{		   5401268207314LL, 		 19237412594LL, 		-70961883891LL, 		   -55564483LL, 			46481258LL, 		   -68015440LL},
									{		 -30812920218670LL, 	   -258989899000LL, 	   -250117762458LL, 		  -772474973LL, 		  -466754477LL, 		  -483673535LL},
									{		 344573439318293LL, 	   1567057688152LL, 	   1987127695948LL, 		  5217581454LL, 		  2715767281LL, 		  3657468577LL}
									};


// -----------------------------------------------------------------------------------------
// MIRROR & FLIP
// -----------------------------------------------------------------------------------------

BYTE gbMir = 0, gbFlp = 0;
BYTE gbMirFlp = 0;

// VSPI, HSPI
void Sens(SENS_MIRw)(BYTE abOn){
	gbMir = !abOn;
}

void Sens(SENS_FLPw)(BYTE abOn){
	gbFlp = abOn;
	gbMirFlp = ((gbFlp<<1)|(gbMir));

	if(gbModeWdrOn_L){
		ICSELw(gbMirFlp);
		DFS_RBG_SELw(!(gbFlp^gbMir));
		DNR_CSELw((gbMir)?(0x3):(0x0));
	}
	else{
		ICSELw(((gbFlp<<1)|(!gbMir)));
		DFS_RBG_SELw(gbFlp^gbMir);
		DNR_CSELw((!gbMir)?(0x3):(0x0));
	}

	WDR_CSELw(0x0);
	DNR_RCSELw(0x0);

	SetSens(0xfd, 0x1); // Page 1
	SetSens(0x3f, ((GetSens(0x3f)&(~ValSft_L00(BitMask_03)))|ValSft_L00((gbMirFlp)&BitMask_03)));
	SetSens(0x01, 0x1); // Mirror, Flip, Gain, Shutter Update Enable
}
