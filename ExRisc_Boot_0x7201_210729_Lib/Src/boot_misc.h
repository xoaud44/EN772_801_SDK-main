/* **************************************************************************
 File Name	: 	boot_misc.h
 Description:	Boot function
 Designer	:	Kim, Sunghoon
 Date		:	14. 8. 8
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */


//*************************************************************************************************
// MISC
//-------------------------------------------------------------------------------------------------
// Type definition
typedef	unsigned char		BYTE;		// 8 bit
typedef	unsigned short		WORD;		// 16 bit
typedef	unsigned int		UINT;		// 16 bit or 32 bit according to system
typedef	unsigned long long	DWORD;		// 64 bit

typedef long long int			s64;
typedef long long unsigned int	u64;


#if model_Ram == 1 && model_Ispm == 1
	#define ISPMB	__attribute__((section(".ispmtext")))
	#define ISPM0	__attribute__((section(".ispmtext")))
	#define ISPM	//__attribute__((section(".ispmtext")))
#else
	#define ISPMB
	#define ISPM0
	#define ISPM
#endif


//-------------------------------------------------------------------------------------------------
// Macro
#define	_regs_					typedef	union{UINT a; struct{	// Register union start
#define	_rege_					}b;}							// Register union end

#define	_am(uon,base,addr)		((volatile uon*)(UINT*)(base+(addr)))->a		// All macro
#define	_bm(uon,base,addr,mne)	((volatile uon*)(UINT*)(base+(addr)))->b.mne	// Bit macro


#define	_wr8(a,d)				(*((volatile BYTE *)(a)) = (d))		// Write to peripheral	- Only used for Serial Flash Write
#define	_wr32(a,d)				(*((volatile UINT *)(a)) = (d))		//			"			- Always used for ISP Register Write

#define	_rd8(a)					(*((volatile BYTE *)(a)))				// Read from peripheral	- Only used for Serial Flash Read
#define	_rd32(a)				(*((volatile UINT *)(a)))				//			"			- Always used for ISP Register Read

#define sfw8(a,d)				_wr8( FLS_BASE | ((a)&FLASH_ADDR_MASK), d)
#define sfw32(a,d)				_wr32(FLS_BASE | ((a)&FLASH_ADDR_MASK), d)

#define sfr8(a)					_rd8( FLS_BASE | ((a)&FLASH_ADDR_MASK))
#define sfr32(a)				_rd32(FLS_BASE | ((a)&FLASH_ADDR_MASK))

#define	SetIsp(anAddr, anData)	(_wr32(ISP_REG_BASE+((UINT)(anAddr)<<2), (UINT)(anData)))	// Write to bridge(Isp,Aud)
#define	GetIsp(anAddr)			(_rd32(ISP_REG_BASE+((UINT)(anAddr)<<2))                )	// Read from bridge(Isp,Aud)

#define UNUSED_ARG(x)			(void)x


// Arithmetic
#define ABS(x)					( (x) >= 0  ? (x) : -(x) )
#define MIN(x,y)				( (x) < (y) ? (x) :  (y) )
#define MAX(x,y)				( (x) > (y) ? (x) :  (y) )
#define MINMAX(x,min,max)		MIN(MAX(x, min), max)

#define ABSDIFF(A,B)			( (A)>(B) ? (A)-(B) : (B)-(A) )

#define	UROUND_DIV(NUME,DENO)	((((NUME)<<1) / (DENO) + 1) >> 1)	// Division and Round off unsigned number

#define GetBit(V,HB,LB)		(((V)>>(LB))&((1<<((HB)-(LB)+1))-1))
#define SetBit(V,HB,LB,D)	(V) = (((V) & (~(((1<<((HB)-(LB)+1))-1)<<(LB)))) | ((D)<<(LB)))

#define numberof(Arr)			(sizeof(Arr)/sizeof(Arr[0]))


//-------------------------------------------------------------------------------------------------
// Misc
//#define NULL		0
//#define OK			1
//#define NG			0
//#define YES			OK
//#define NO			NG

#define BitMask_01			0x1
#define BitMask_02			0x3
#define BitMask_03			0x7
#define BitMask_04			0xf
#define BitMask_05			0x1f
#define BitMask_06			0x3f
#define BitMask_07			0x7f
#define BitMask_08			0xff
#define BitMask_09			0x1ff
#define BitMask_10			0x3ff
#define BitMask_11			0x7ff
#define BitMask_12			0xfff
#define BitMask_13			0x1fff
#define BitMask_14			0x3fff
#define BitMask_15			0x7fff
#define BitMask_16			0xffff
#define BitMask_17			0x1ffff
#define BitMask_18			0x3ffff
#define BitMask_19			0x7ffff
#define BitMask_20			0xfffff
#define BitMask_21			0x1fffff
#define BitMask_22			0x3fffff
#define BitMask_23			0x7fffff
#define BitMask_24			0xffffff
#define BitMask_25			0x1ffffff
#define BitMask_26			0x3ffffff
#define BitMask_27			0x7ffffff
#define BitMask_28			0xfffffff
#define BitMask_29			0x1fffffff
#define BitMask_30			0x3fffffff
#define BitMask_31			0x7fffffff
#define BitMask_32			0xffffffff

#define ValSft_R00(val)		((val)>> 0)
#define ValSft_R01(val)		((val)>> 1)
#define ValSft_R02(val)		((val)>> 2)
#define ValSft_R03(val)		((val)>> 3)
#define ValSft_R04(val)		((val)>> 4)
#define ValSft_R05(val)		((val)>> 5)
#define ValSft_R06(val)		((val)>> 6)
#define ValSft_R07(val)		((val)>> 7)
#define ValSft_R08(val)		((val)>> 8)
#define ValSft_R09(val)		((val)>> 9)
#define ValSft_R10(val)		((val)>>10)
#define ValSft_R11(val)		((val)>>11)
#define ValSft_R12(val)		((val)>>12)
#define ValSft_R13(val)		((val)>>13)
#define ValSft_R14(val)		((val)>>14)
#define ValSft_R15(val)		((val)>>15)
#define ValSft_R16(val)		((val)>>16)
#define ValSft_R17(val)		((val)>>17)
#define ValSft_R18(val)		((val)>>18)
#define ValSft_R19(val)		((val)>>19)
#define ValSft_R20(val)		((val)>>20)
#define ValSft_R21(val)		((val)>>21)
#define ValSft_R22(val)		((val)>>22)
#define ValSft_R23(val)		((val)>>23)
#define ValSft_R24(val)		((val)>>24)
#define ValSft_R25(val)		((val)>>25)
#define ValSft_R26(val)		((val)>>26)
#define ValSft_R27(val)		((val)>>27)
#define ValSft_R28(val)		((val)>>28)
#define ValSft_R29(val)		((val)>>29)
#define ValSft_R30(val)		((val)>>30)
#define ValSft_R31(val)		((val)>>31)

#define ValSft_L00(val)		((val)<< 0)
#define ValSft_L01(val)		((val)<< 1)
#define ValSft_L02(val)		((val)<< 2)
#define ValSft_L03(val)		((val)<< 3)
#define ValSft_L04(val)		((val)<< 4)
#define ValSft_L05(val)		((val)<< 5)
#define ValSft_L06(val)		((val)<< 6)
#define ValSft_L07(val)		((val)<< 7)
#define ValSft_L08(val)		((val)<< 8)
#define ValSft_L09(val)		((val)<< 9)
#define ValSft_L10(val)		((val)<<10)
#define ValSft_L11(val)		((val)<<11)
#define ValSft_L12(val)		((val)<<12)
#define ValSft_L13(val)		((val)<<13)
#define ValSft_L14(val)		((val)<<14)
#define ValSft_L15(val)		((val)<<15)
#define ValSft_L16(val)		((val)<<16)
#define ValSft_L17(val)		((val)<<17)
#define ValSft_L18(val)		((val)<<18)
#define ValSft_L19(val)		((val)<<19)
#define ValSft_L20(val)		((val)<<20)
#define ValSft_L21(val)		((val)<<21)
#define ValSft_L22(val)		((val)<<22)
#define ValSft_L23(val)		((val)<<23)
#define ValSft_L24(val)		((val)<<24)
#define ValSft_L25(val)		((val)<<25)
#define ValSft_L26(val)		((val)<<26)
#define ValSft_L27(val)		((val)<<27)
#define ValSft_L28(val)		((val)<<28)
#define ValSft_L29(val)		((val)<<29)
#define ValSft_L30(val)		((val)<<30)
#define ValSft_L31(val)		((val)<<31)


//-------------------------------------------------------------------------------------------------
// Test
#define write_UINT			1
#define read_UINT			1
#define BOOT_TEST_MODE		1
#define BootECM_DebugOn		0


#define InitIsp				isp(InitIsp)
#define InitPeri			isp(InitPeri)
#define IntIsp				isp(IntIsp)
#define gnTblIspDflt		isp(gnTblIspDflt)

#if((model_ISP==ISP_EN772)||(model_ISP==ISP_EN801))
#define gnTblInOutIntfDflt	isp(gnTblInOutIntfDflt)
#endif

