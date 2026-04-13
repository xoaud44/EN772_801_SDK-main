/* **************************************************************************
 File Name	  :	EN772_SENS_GC4663.c
 Description  :	EN772 -GC4663 device driver
 Designer	  :	Han Tian Yong
 Date		  :	21. 03. 02
 Copyright ⓒ DCOD Co., Ltd. All Rights Reserved.
*************************************************************************** */

#undef model_Sens
#include "../Src/dev.h"
#define model_Sens	SENS_GC4663
#include "../Src/dev.h"
#include "SENS_Common.h"

// -----------------------------------------------------------------------------------------
// pre define & table
// -----------------------------------------------------------------------------------------

//#define gnTblIspModeSensor	Sens(gnTblIspModeSensor)

#define gwTblSens0			Sens(gwTblSens0)
#define gTblSensEa			Sens(gTblSensEa)

#define gbAeHssFltTbl		Sens(gbAeHssFltTbl)
#define gnAeShtTbl			Sens(gnAeShtTbl)

#define LibAeShtIntp		Sens(LibAeShtIntp)

#define AE_SHTMAX_OFST			10
#define AE_SHTMIN_OFST			3

#define AE_SHTMAX				(nMok-AE_SHTMAX_OFST)

#define AE_GAIN_UNIT_MAX		(370*3)//x256  350*3//x128  					// Sensor gain step by Unit
#define AE_GAIN_UNIT_EA			(1)

const int Sens(AE_GAIN_TOTAL) = (AE_GAIN_UNIT_MAX*AE_GAIN_UNIT_EA);
const int Sens(AE_GAIN_TOTAL2) = 0;

#define AE_GAIN_DENORMAL(val)	(ifdiv8(val*(int)(0.33f*256.f)))		// 171211 LH : int floating

#define AE_HSS_FLT_EA		(sizeof(gbAeHssFltTbl))
#define AE_SHT_TBL_EA		(sizeof(gnAeShtTbl)/8)

// -----------------------------------------------------------------------------------------
// LINE-WDR Configuration
// -----------------------------------------------------------------------------------------

#define AE_LWDR_2P_RHS1		 	((gbInModeRes==0)?(58):(58))				// RHS1 (gbInModeRes==0 ? 4M30 : 5M)

#define AE_LWDR_FSC				(gnInModeVtw*2)

#define AE_LWDR_2P_L0MIN_OFST	(  18)
#define AE_LWDR_2P_L0MAX_OFST	(	4)

#define AE_LWDR_2P_S1MIN_OFST	(  18)
#define AE_LWDR_2P_S1MAX_OFST	(	4)

#define AE_LWDR_2P_L0_MAX		(AE_LWDR_FSC - AE_LWDR_2P_L0MAX_OFST)			// L0 Max shutter line at DOL 2P
#define AE_LWDR_2P_L0_MIN		(AE_LWDR_2P_RHS1 + AE_LWDR_2P_L0MIN_OFST)		// L0 Max shutter line at DOL 2P

#define AE_LWDR_2P_S1_MAX		(AE_LWDR_2P_RHS1 - AE_LWDR_2P_S1MAX_OFST)		// S1 Max shutter line at DOL 2P
#define AE_LWDR_2P_S1_MIN		(AE_LWDR_2P_S1MIN_OFST)							// S1 Max shutter line at DOL 2P

BYTE gbGC4663WdrOnFlg;

// -----------------------------------------------------------------------------------------
// initial

	// Sensor Master
	// MIPI 4 Lane
	// INCK : 27MHz

	const WORD gwTblSens0[][2] = {	//ADDR	 Nor 4M30P	 Dol 4M30P
						{0x03fe, 0xf0},
						{0x03fe, 0x00},
						{0x0317, 0x00},
						{0x0320, 0x77},
						{0x0324, 0xc8},
						{0x0325, 0x06},
						{0x0326, 0x60},
						{0x0327, 0x03},
						{0x0334, 0x40},
						{0x0336, 0x60},
						{0x0337, 0x82},
						{0x0315, 0x25},
						{0x031c, 0xc6},

						/****************************************/
						/*frame structure*/
						/****************************************/
						{0x0287, 0x18},
						{0x0084, 0x00},
						{0x0087, 0x50},
						{0x029d, 0x08},
						{0x0290, 0x00},

						/**********AHD 30 other need change ******************/
						{0x0340, 0x05},
						{0x0341, 0xdc},
						{0x0345, 0x06},
						{0x034b, 0xb0},

						/****************************************/
						/*ANALOG CIRCUIT*/
						/****************************************/
						{0x02d1, 0xe0},
						{0x0223, 0xf2},
						{0x0238, 0xa4},
						{0x02ce, 0x7f},
						{0x0232, 0xc4},
						{0x02d3, 0x05},
						{0x0243, 0x06},
						{0x02ee, 0x30},
						{0x026f, 0x70},
						{0x0257, 0x09},
						{0x0211, 0x02},
						{0x0219, 0x09},
						{0x023f, 0x2d},
						{0x0518, 0x00},
						{0x0519, 0x01},
						{0x0515, 0x08},
						{0x02d9, 0x3f},
						{0x02da, 0x02},
						{0x02db, 0xe8},
						{0x02e6, 0x20},
						{0x021b, 0x10},
						{0x0252, 0x22},
						{0x024e, 0x22},
						{0x02c4, 0x01},
						{0x021d, 0x17},
						{0x024a, 0x01},
						{0x02ca, 0x02},
						{0x0262, 0x10},
						{0x029a, 0x20},
						{0x021c, 0x0e},
						{0x0298, 0x03},
						{0x029c, 0x00},
						{0x027e, 0x14},
						{0x02c2, 0x10},
						{0x0540, 0x20},
						{0x0546, 0x01},
						{0x0548, 0x01},
						{0x0544, 0x01},
						{0x0242, 0x1b},
						{0x02c0, 0x1b},
						{0x02c3, 0x20},
						{0x02e4, 0x10},
						{0x022e, 0x00},
						{0x027b, 0x3f},
						{0x0269, 0x0f},
						{0x000f, 0x00},
						{0x02d2, 0x40},
						{0x027c, 0x08},
						{0x023a, 0x2e},
						{0x0245, 0xce},
						{0x0530, 0x20},
						{0x0531, 0x02},
						{0x0228, 0x50},
						{0x02ab, 0x00},
						{0x0250, 0x00},
						{0x0221, 0x50},
						{0x02ac, 0x00},
						{0x02a5, 0x02},
						{0x0260, 0x0b},
						{0x0216, 0x04},
						{0x0299, 0x1C},
						{0x02bb, 0x0d},
						{0x02a3, 0x02},
						{0x02a4, 0x02},
						{0x021e, 0x02},
						{0x024f, 0x08},
						{0x028c, 0x08},
						{0x0532, 0x3f},
						{0x0533, 0x02},
						{0x0277, 0xc0},
						{0x0276, 0xc0},
						{0x0239, 0xc0},

						/*exp*/
						{0x0202, 0x03},
						{0x0203, 0x84},

						/*GAIN*/
						{0x0205, 0xc0},
						{0x02b0, 0x68},

						/*DPC*/
						{0x0002, 0xa9},
						{0x0004, 0x01},
						{0x021a, 0x98},
						{0x0266, 0xa0},
						{0x0020, 0x01},
						{0x0021, 0x03},
						{0x0022, 0x00},
						{0x0023, 0x04},

						//2576*1456//////
						{0x0352, 0x00},
						{0x0354, 0x00},
						{0x034c, 0x0a},
						{0x034d, 0x10},
						{0x034e, 0x05},
						{0x034f, 0xb0},

						/****************************************/
						/*mipi*/
						/****************************************/
						/*********** AHD 30 ******************/
						/*30fps*/
						{0x0342, 0x06},
						{0x0343, 0x40},
						{0x03fe, 0x10},
						{0x03fe, 0x00},
						{0x0106, 0x78},
						{0x0108, 0x0c},
						{0x0114, 0x01},  			// 2 lane
						{0x0115, 0x12},
						{0x0180, 0x46},
						{0x0181, 0x30},
						{0x0182, 0x05},
						{0x0185, 0x01},
						{0x03fe, 0x10},
						{0x03fe, 0x00},
						{0x0100, 0x09},

						//otp
						{0x0080, 0x02},
						{0x0097, 0x0a},
						{0x0098, 0x10},
						{0x0099, 0x05},
						{0x009a, 0xb0},
						{0x0317, 0x08},
						{0x0a67, 0x80},
						{0x0a70, 0x03},
						{0x0a82, 0x00},
						{0x0a83, 0x10},
						{0x0a80, 0x2b},
						{0x05be, 0x00},
						{0x05a9, 0x01},
						{0x0313, 0x80},
						{0x05be, 0x01},
						{0x0317, 0x00},
						{0x0a67, 0x00}
						};

	const WORD gwTblGC4663Wdr[][2] = {
						{0x03fe, 0xf0},
						{0x03fe, 0x00},
						{0x0317, 0x00},
						{0x0320, 0x77},
						{0x0324, 0xc4},
						{0x0325, 0x04},			// Add
						{0x0326, 0x3b},
						{0x0327, 0x03},
						{0x0321, 0x10},
						{0x0314, 0x50},
						{0x0334, 0x40},
						{0x0335, 0xd1},
						{0x0336, 0x62},
						{0x0337, 0x82},
						{0x0315, 0x33},
						{0x031c, 0xce},
						{0x0287, 0x18},
						{0x0084, 0x00},
						{0x0087, 0x50},
						{0x029d, 0x08},
						{0x0290, 0x00},
						{0x0340, 0x05},
						{0x0341, 0xdc},
						{0x0345, 0x06},
						{0x034b, 0xb0},
						{0x02d1, 0xc0},
						{0x023c, 0x04},
						{0x0238, 0xb4},
						{0x0223, 0xfb},
						{0x0232, 0xc4},
						{0x0279, 0x53},
						{0x02d3, 0x01},
						{0x0243, 0x06},
						{0x02ce, 0xbf},
						{0x02ee, 0x30},
						{0x026f, 0x70},
						{0x0257, 0x09},
						{0x0211, 0x02},
						{0x0219, 0x09},
						{0x023f, 0x2d},
						{0x0518, 0x00},
						{0x0519, 0x14},
						{0x0515, 0x18},
						{0x02d9, 0x50},
						{0x02da, 0x02},
						{0x02db, 0xe8},
						{0x02e6, 0x20},
						{0x021b, 0x10},
						{0x0252, 0x22},
						{0x024e, 0x22},
						{0x02c4, 0x01},
						{0x021d, 0x17},
						{0x024a, 0x01},
						{0x02ca, 0x02},
						{0x0262, 0x10},
						{0x029a, 0x20},
						{0x021c, 0x0e},
						{0x0298, 0x03},
						{0x029c, 0x00},
						{0x027e, 0x14},
						{0x02c2, 0x10},
						{0x0540, 0x20},
						{0x0546, 0x01},
						{0x0548, 0x01},
						{0x0544, 0x01},
						{0x0242, 0x36},
						{0x02c0, 0x36},
						{0x02c3, 0x4d},
						{0x02e4, 0x10},
						{0x022e, 0x00},
						{0x027b, 0x3f},
						{0x0269, 0x0f},
						{0x02d2, 0x40},
						{0x027c, 0x08},
						{0x023a, 0x2e},
						{0x0245, 0xce},
						{0x0530, 0x3f},
						{0x0531, 0x02},
						{0x0228, 0x50},
						{0x02ab, 0x00},
						{0x0250, 0x00},
						{0x0221, 0x50},
						{0x02ac, 0x00},
						{0x02a5, 0x02},
						{0x0260, 0x0b},
						{0x0216, 0x04},
						{0x0299, 0x1C},

						{0x021a, 0x98},
						{0x0266, 0xd0},
						{0x0020, 0x01},
						{0x0021, 0x05},
						{0x0022, 0xc0},
						{0x0023, 0x08},
						{0x0098, 0x10},
						{0x009a, 0xb0},


						{0x02bb, 0x0d},
						{0x02a3, 0x02},
						{0x02a4, 0x02},
						{0x021e, 0x02},
						{0x024f, 0x08},
						{0x028c, 0x08},
						{0x0532, 0x3f},
						{0x0533, 0x02},
						{0x0277, 0x70},
						{0x0276, 0xc0},
						{0x0239, 0xc0},
						{0x0200, 0x00},
						{0x0201, 0x04},
						{0x0202, 0x00},
						{0x0203, 0x0c},
						{0x0205, 0xc0},
						{0x02b0, 0x68},
						{0x000f, 0x00},
						{0x0006, 0xe0},
						{0x0002, 0xa9},
						{0x0004, 0x01},
						{0x000f, 0x00},
						{0x0060, 0x40},

						//2576*1456
						{0x0352, 0x00},
						{0x0354, 0x00},
						{0x034c, 0x0a},
						{0x034d, 0x10},
						{0x034e, 0x05},
						{0x034f, 0xb0},
						{0x0218, 0x12},
						{0x0342, 0x05}, 			// HB
						{0x0343, 0xC3}, 			// HB
						{0x03fe, 0x10},
						{0x03fe, 0x00},
						{0x0106, 0x78},
						{0x0107, 0x89},
						{0x0108, 0x0c},
						{0x0114, 0x01},  			// 2 lane
						{0x0115, 0x12},
						{0x0180, 0x4f},
						{0x0181, 0x30},
						{0x0182, 0x05},
						{0x0185, 0x01},
						{0x03fe, 0x10},
						{0x03fe, 0x00},
						{0x0100, 0x09},

						//otp
						{0x0080, 0x02},
						{0x0097, 0x0a},
						{0x0098, 0x10},
						{0x0099, 0x05},
						{0x009a, 0xb0},
						{0x0317, 0x08},
						{0x0a67, 0x80},
						{0x0a70, 0x03},
						{0x0a82, 0x00},
						{0x0a83, 0x10},
						{0x0a80, 0x2b},
						{0x05be, 0x00},
						{0x05a9, 0x01},
						{0x0313, 0x80},
						{0x05be, 0x01},
						{0x0317, 0x00},
						{0x0a67, 0x00}
						};

//----------------------------------------------------------------------------------------

const UINT gTblSensEa		= numberof(gwTblSens0);
const UINT gTblGC4663WdrEa	= numberof(gwTblGC4663Wdr);

const WORD gbGC4663AGainTbl[26][7] =
{//   2b3    2b4    2b8    2b9    515    519    2d9
    {0x00,  0x00,  0x01,  0x00,  0x30,  0x1e,  0x5C},
    {0x20,  0x00,  0x01,  0x0B,  0x30,  0x1e,  0x5C},
    {0x01,  0x00,  0x01,  0x19,  0x30,  0x1d,  0x5B},
    {0x21,  0x00,  0x01,  0x2A,  0x30,  0x1e,  0x5C},
    {0x02,  0x00,  0x02,  0x00,  0x30,  0x1e,  0x5C},
    {0x22,  0x00,  0x02,  0x17,  0x30,  0x1d,  0x5B},
    {0x03,  0x00,  0x02,  0x33,  0x20,  0x16,  0x54},
    {0x23,  0x00,  0x03,  0x14,  0x20,  0x17,  0x55},
    {0x04,  0x00,  0x04,  0x00,  0x20,  0x17,  0x55},
    {0x24,  0x00,  0x04,  0x2F,  0x20,  0x19,  0x57},
    {0x05,  0x00,  0x05,  0x26,  0x20,  0x19,  0x57},
    {0x25,  0x00,  0x06,  0x28,  0x20,  0x1b,  0x59},
    {0x0c,  0x00,  0x08,  0x00,  0x20,  0x1d,  0x5B},
    {0x2C,  0x00,  0x09,  0x1E,  0x20,  0x1f,  0x5D},
    {0x0D,  0x00,  0x0B,  0x0C,  0x20,  0x21,  0x5F},
    {0x2D,  0x00,  0x0D,  0x11,  0x20,  0x24,  0x62},
    {0x1C,  0x00,  0x10,  0x00,  0x20,  0x26,  0x64},
    {0x3C,  0x00,  0x12,  0x3D,  0x18,  0x2a,  0x68},
    {0x5C,  0x00,  0x16,  0x19,  0x18,  0x2c,  0x6A},
    {0x7C,  0x00,  0x1A,  0x22,  0x18,  0x2e,  0x6C},
    {0x9C,  0x00,  0x20,  0x00,  0x18,  0x32,  0x70},
    {0xBC,  0x00,  0x25,  0x3A,  0x18,  0x35,  0x73},
    {0xDC,  0x00,  0x2C,  0x33,  0x10,  0x36,  0x74},
    {0xFC,  0x00,  0x35,  0x05,  0x10,  0x38,  0x76},
    {0x1C,  0x01,  0x40,  0x00,  0x10,  0x3c,  0x7A},
    {0x3C,  0x01,  0x4B,  0x35,  0x10,  0x42,  0x80},
};

const UINT gnGC4663gainTable[][2] = {
			 {0  , 	64  },
			 {10 , 	75  },
			 {20 , 	89  },
			 {30 , 	106 },
			 {40 , 	128 },
			 {50 , 	151 },
			 {60 , 	179 },
			 {70 , 	212 },
			 {80 , 	256 },
			 {90 , 	303 },
			 {100, 	358 },
			 {110, 	424 },
			 {120, 	512 },
			 {130, 	606 },
			 {140, 	716 },
			 {150, 	849 },
			 {160, 	1024},
			 {170, 	1213},
			 {180, 	1433},
			 {190, 	1698},
			 {200, 	2048},
			 {210, 	2426},
			 {230, 	2867},
			 {250, 	3397},
			 {280, 	4096},
	 		 {330, 	4853},
	 		 {400, 	0x8000}
         };

// -----------------------------------------------------------------------------------------
// AE
// -----------------------------------------------------------------------------------------
	const BYTE 	gbAeHssFltTbl[]   = {
					                 0,		// 0
									55,		// 1
									35,		// 2
									28,		// 3
									21,		// 4
									16,		// 5
									11,		// 6
									10,		// 7
									9 ,		// 8
									8 ,		// 9
									8 ,
									7 ,
									7 ,
									6 ,
									5 ,
									5 ,
									5 ,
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
									3 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									2 ,
									1 ,
									1 ,
									1
									};


	const UINT	gnAeShtTbl[][2]   = {
									{0	 ,128      },
									{14  ,150      },
									{28  ,176      },
									{42  ,207      },
									{56  ,243      },
									{70  ,286      },
									{84  ,336      },
									{98  ,395      },
									{112 ,464      },
									{126 ,546      },
									{140 ,641      },
									{154 ,753      },
									{168 ,885      },
									{182 ,1040     },
									{196 ,1222     },
									{210 ,1436     },
									{224 ,1687     },
									{238 ,1982     },
									{252 ,2329     },
									{266 ,2736     },
									{280 ,3215     },
									{294 ,3777     },
									{308 ,4438     },
									{322 ,5214     },
									{336 ,6126     },
									{350 ,7197     },
									{364 ,8456     },
									{378 ,9935     },
									{392 ,11673    },
									{406 ,13715    },
									{420 ,16114    },
									{434 ,18932    },
									{448 ,22243    },
									{462 ,26134    },
									{476 ,30705    },
									{490 ,36075    },
									{504 ,42384    },
									{518 ,49797    },
									{532 ,58507    },
									{546 ,68740    },
									{560 ,80762    },
									{574 ,94887    },
									{588 ,111483   },
									{602 ,130981   },
									{616 ,153889   },
									{630 ,180804   },
									{644 ,212427   },
									{658 ,249580   },
									{672 ,293231   },
									{686 ,344516   },
									{700 ,404771   },
									{714 ,475565   },
									{728 ,558740   },
									{742 ,656462   },
									{756 ,771276   },
									{770 ,906170   },
									{784 ,1064657  },
									{798 ,1250863  },
									{812 ,1469636  },
									{826 ,1726672  },
									{840 ,2028663  },
									{854 ,2383471  },
									{868 ,2800334  },
									{882 ,3290106  },
									{896 ,3865538  },
									{910 ,4541611  },
									{924 ,5335928  },
									{938 ,6269168  },
									{952 ,7365631  },
									{966 ,8653862  },
									{980 ,10167401 },
									{994 ,11945655 },
									{1008,14034920 },
									{1022,16489594 }
									};

// -----------------------------------------------------------------------------------------
// Functions
// -----------------------------------------------------------------------------------------
void LibRdesIsp(int aiResMode, int aiWdrMode)
{	// MIPI RX Configuration
	LibISPtoSENS_Intf(\
					/* MIPI or LVDS */\
					MIPI,\
					/* 1, 2, 4 LANE */\
					(_2LANE),\
					/* 12BIT or 10BIT */\
					((aiWdrMode==MN_OFF)?(_10BIT):(_10BIT)),\
					/* 3210, 10, 0 */\
					(_10),\
					/* Word Count */\
					((aiWdrMode==MN_OFF) ?	((aiResMode==MD_4M_FPS_25_30)?(0xC94):(0xC94)):\
											((aiResMode==MD_4M_FPS_25_30)?(0xC94):(0xC94))),\
					/* MIPI Line information or Virtual channel mode */\
					_MIPI_VC,\
					aiWdrMode);
}


void LibInitSens(int aiMode, int aiOption)
{	// GC4663, Sensor Master mode

	UINT i;
	static BYTE bInitSet = 0x1;

	if(bInitSet){
		// Sensor H/W Reset
		GpioSetLo(GPIO_SRSTN);	WaitUs(10000);	GpioSetHi(GPIO_SRSTN);	WaitUs(10000);

		for(i=0; i<10; i++) {
			if(i2c_write(SENS_GLXCOR_DEV,1,0) == 0) {
				gbSensorOff = 0;
				TxStrNoIRQ("SI2C connected.", 0, 0);
				break;
			}
			WaitUs(1000);
		}
		if(gbSensorOff) TxStrNoIRQ("SI2C not connected.", 0, 0);

		bInitSet = 0x0;
	}

	LibRdesIsp(aiMode, aiOption);

	if(!aiOption)	{ for (i=0; i<gTblSensEa; i++)        {SetSens(gwTblSens0[i][0], (BYTE)gwTblSens0[i][1]);}  		gbGC4663WdrOnFlg=0; }
	else            { for (i=0; i<gTblGC4663WdrEa; i++)   {SetSens(gwTblGC4663Wdr[i][0], (BYTE)gwTblGC4663Wdr[i][1]);}  gbGC4663WdrOnFlg=0; }

	//Shutter Speed Max
	gnAeNorMax = gnInModeVtw-AE_SHTMAX_OFST;

	SetSens(0x0060, 0x00); // Black Offset

	if (aiOption==1) {			// DOL 2P
         // short_exp<vb,long_exp+short_ep<frame length
		gnAeLWdrMaxL0	= 800;// 1125-short    (AE_LWDR_2P_L0_MAX - AE_LWDR_2P_RHS1)-AE_LWDR_2P_L0MIN_OFST;
		gnAeLWdrMaxS1	= 8;     // 1125-1088(active)-20    (AE_LWDR_2P_S1_MAX)-AE_LWDR_2P_S1MIN_OFST;

		gnAeLWdrMinL0	= 1;//(AE_LWDR_2P_L0_MIN - AE_LWDR_2P_RHS1)-AE_LWDR_2P_L0MIN_OFST;
		gnAeLWdrMinS1	= 1;//(AE_LWDR_2P_S1_MIN)-AE_LWDR_2P_S1MIN_OFST;
	}
}

void ISPM Sens(AE_SHTLw)(UINT val)
{
	SetSens(0x0202, (val>>8)&0x3F);
	SetSens(0x0203, (val>>0)&0xFF);
}

void ISPM Sens(AE_SHTSw)(UINT val)
{
	SetSens(0x0200, (val>>8)&0x3F);
	SetSens(0x0201, (val>>0)&0xFF);
}

void ISPM Sens(AE_AGCw)(UINT val)
{
	int i;
    const UINT nTblLength=sizeof(gnGC4663gainTable) / sizeof(gnGC4663gainTable[0]);
	UINT nGainVal;
    UINT tol_dig_gain = 0;

    for (i = 0; i < nTblLength-1; i++)
    {
       if(val<gnGC4663gainTable[i+1][0]) break;
    }

    nGainVal  =LibUtlInterp1D(val,gnGC4663gainTable[i][0],gnGC4663gainTable[i+1][0],gnGC4663gainTable[i][1],gnGC4663gainTable[i+1][1]);

    tol_dig_gain = nGainVal*64/gnGC4663gainTable[i][1];

    SetSens(0x02b3,gbGC4663AGainTbl[i][0]);
    SetSens(0x02b4,gbGC4663AGainTbl[i][1]);
    SetSens(0x02b8,gbGC4663AGainTbl[i][2]);
    SetSens(0x02b9,gbGC4663AGainTbl[i][3]);
    SetSens(0x0515,gbGC4663AGainTbl[i][4]);
	SetSens(0x0519,gbGC4663AGainTbl[i][5]);
	SetSens(0x02d9,gbGC4663AGainTbl[i][6]);

    SetSens(0x020e,(tol_dig_gain>>6));
    SetSens(0x020f,((tol_dig_gain&0x3f)<<2));
}

void ISPM Sens(AE_FREQw)(UINT val, UINT val1)
{
	UNUSED_ARG(val);
#if(1)
	SetSens(0x0340, ((val>>8)&0x3F));
	SetSens(0x0341, ((val>>0)&0xFF));

	SetSens(0x033F, ((val1>>8)&0x0F));
	SetSens(0x033E, ((val1>>0)&0xFF));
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
//			nShtFlt = MIN(nShtFlt, 0x80);
			break;
		}
	}
	*apnShtFlt = nShtFlt;
	*apnShtInt = nShtInt;
}

WORD ISPM AeSHT(int aiVal, UINT anManual, UINT anManualVal)
{	// Shutter driver

	UINT	nMok = gnInModeVtw;
	UINT	nRem = 0;
	UINT	nShtMax = 0;
	static 	UINT	gnShtFlt = 0;
	UINT	nShtInt = 0;

	if (gnAeState==0){
		gnShtFlt = AE_GAIN_DENORMAL(gnShtFlt);
		gnShtFlt = MIN(gnShtFlt,(UINT)(AE_GAIN_TOTAL));
		gnShtFlt = MAX(gnShtFlt,0);

 		AE_AGCw(gnShtFlt);				//Shutter Control State, AGC
	}

	LibAeShtIntp (aiVal, AE_SHT_TBL_EA, AE_HSS_FLT_EA, &gnShtFlt, &nShtInt);

	if(anManual){
	  nMok 	= (UINT)(MAX(((int)anManualVal - AE_SHTMAX_OFST), (int)0))/gnInModeVtw;
	  nMok 	= ((nMok*gnInModeVtw)+gnInModeVtw);

	  nShtMax = AE_SHTMAX;
	  nRem = MINMAX(anManualVal, AE_SHTMIN_OFST, nShtMax);
	}

	//Shutter Control State
	else {
	  nMok 	= gnInModeVtw;
	  nShtMax = AE_SHTMAX;
	  nRem 	= MINMAX(nShtInt, AE_SHTMIN_OFST, nShtMax);
	}

	AE_SHTLw(nRem);

	DebugDisp(gbAeDebugOn, Dec, "SHT_int__d", 1, 24, nRem		)
	DebugDisp(gbAeDebugOn, Dec, "SHT_flt__d", 2, 24, gnShtFlt	)

	return ((WORD)(nRem));
}

void ISPM AeAGC(int aiVal)
{	// AGC driver
	aiVal = MINMAX(aiVal, 0, (AE_GAIN_UNIT_MAX*AE_GAIN_UNIT_EA));
    aiVal=AE_GAIN_DENORMAL(aiVal);

	if (gnAeState!=0)	AE_AGCw(aiVal);

	DebugDisp(gbAeDebugOn, Hex, "AGC_____", 5, 24, aiVal);
	DebugDisp(gbAeDebugOn, Hex, "DGC_____", 6, 24, (aiVal>0x121) ? aiVal-0x121:0);
}

// -------------------------------------------------------------------------------------
// LINE WDR

WORD ISPM AeSHT_LWDR(int aiMode, int aiVal, int aiVal1)
{	// 180806 LH : DOL

	// Shutter driver for Line WDR
	// aiMode : 0 : off, 1: 2 page
	// aiVal  : Long
	// aiVal1 : short1

	UNUSED_ARG(aiMode);

	static	UINT	gnShtFlt_L, gnShtFlt_S = 0;
	UINT	nShtInt;
	int tgt_L ;
	int tgt_S1;

	if (gnAeState==0){
//		LibAePrgain_L(MAX(gnAgc_L, 0x100));
//		LibAePrgain_S(MAX(gnAgc_S1, 0x100));
		AE_AGCw(0x0);
	}

	//Long
	LibAeShtIntp (aiVal, AE_SHT_TBL_EA, AE_HSS_FLT_EA, &gnShtFlt_L, &nShtInt);
	tgt_L = (int)nShtInt;
	gnSht_L	 = tgt_L;	// Long   Exposure Shutter line
	gnAgc_L = LibAePrgainIntp(gnShtFlt_L);

	//Short
	LibAeShtIntp (aiVal1, AE_SHT_TBL_EA, AE_HSS_FLT_EA, &gnShtFlt_S, &nShtInt);
	tgt_S1 = (int)nShtInt;
	gnSht_S1 = tgt_S1;   // Short1 Exposure Shutter line
	gnAgc_S1 = LibAePrgainIntp(gnShtFlt_S);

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

	return (0);		// LH TMP

}

void ISPM AeAGC_LWDR(int aiMode, int aiVal, int aiVal1)
{
	// AGC driver for Line WDR
	// aiMode : 0: off, 1: 2 page, 2: 3 page
	// aiVal : Long
	// aiVal1 : short1
	// aiVal2 : short2

	static int	giAgcL, giAgcS1;

	UNUSED_ARG(aiMode);
	UNUSED_ARG(aiVal1);

	giAgcL = AE_GAIN_DENORMAL(aiVal);		// 171211 LH
	giAgcL  = MINMAX(giAgcL, 0, (AE_GAIN_UNIT_MAX*AE_GAIN_UNIT_EA));

	giAgcS1 = giAgcL;

	if (gnAeState!=0)	AE_AGCw(aiVal);

	DebugDisp(gbAeDebugOn, Dec, "AGC_____", 5, 24, aiVal  )
	DebugDisp(gbAeDebugOn, Dec, "DGC_____", 6, 24, (aiVal>0x121) ? aiVal-0x121:0)
}

// -----------------------------------------------------------------------------------------
// AWB
// -----------------------------------------------------------------------------------------
	//Designer 	: Jang, Jae Hoon
	//Date		: 18.04.05
	const s64 glMtxCf[9][6] =		{	// RT, Y 350
									{	      22695483697866LL,	         23701120498LL,	        -72944980691LL,	           147825823LL,	           121436471LL,	           104173451LL},
									{	       8588627888601LL,	        -52795318987LL,	        -15948462242LL,	          -229096987LL,	          -191300916LL,	          -130818541LL},
									{	     103145510216102LL,	        367696760176LL,	        538213473337LL,	          1336981772LL,	           776355269LL,	          1049356265LL},
									{	     -36464757315385LL,	        -45114600904LL,	        -74797880146LL,	           -89253419LL,	           -26486941LL,	           -80170079LL},
									{	      81153681294572LL,	        137766359304LL,	         95296910132LL,	           169148022LL,	           115971406LL,	            46712181LL},
									{	      83713685487925LL,	        219550233809LL,	        577456656092LL,	          1135777896LL,	           424105556LL,	          1123639479LL},
									{	     -18889777868456LL,	         -4733312062LL,	        -58748360831LL,	           -14052889LL,	            31594229LL,	           -69057817LL},
									{	      -6152829989232LL,	       -166971983298LL,	       -145412987256LL,	          -553295810LL,	          -406761735LL,	          -333955868LL},
									{	     247462517344228LL,	       1077348555166LL,	       1400105948071LL,	          3641686091LL,	          2149215343LL,	          2711127227LL}
									};

// -----------------------------------------------------------------------------------------
// MIRROR & FLIP
// -----------------------------------------------------------------------------------------

BYTE gbGC4663MirrFlgA=0;

void Sens(SENS_MIRw)(BYTE abOn){
//	SetSens(0x0101,((GetSens(0x101)&(~ValSft_L00(BitMask_01)))|ValSft_L00(abOn)));
//	gbGC4663MirrFlgA=abOn;
}

void Sens(SENS_FLPw)(BYTE abOn){
#if(0)
	SetSens(0x0101,((gbGC4663MirrFlgA&(~ValSft_L01(BitMask_01)))|ValSft_L01(abOn)));

	static BYTE bBuf=0xf,bBuf1=0xf;
	static UINT nVLOCKL_POS=0,nVLOCKS_POS=0;

	if(gbGC4663WdrOnFlg!=bBuf1){
		nVLOCKL_POS=VLOCKL_POSr;
		if(gbGC4663WdrOnFlg) nVLOCKS_POS=VLOCKS_POSr;
		bBuf1=gbGC4663WdrOnFlg; bBuf=0xf;
	}
	if(bBuf!=abOn){
		if(gbGC4663WdrOnFlg)	VLOCKS_POSw(nVLOCKS_POS+abOn);
		VLOCKL_POSw(nVLOCKL_POS+abOn);
		bBuf=abOn;
	}
#endif
}


