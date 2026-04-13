/*****************************************
*****************************************/
#include "boot_main.h"

//*************************************************************************************************
// FLASH
//*************************************************************************************************

#define UART_STR(STR)	//TxStrNoIRQ(STR, 0, 0)/*uart_str(MSG)*/

void sfls_init(void)
{
	BYTE Manu, Type, Capa;

	// Get Flash Info
	SFLS_REG_CMD = 0x9f;
	SFLS_CMD = 0xf0021002;
	while(SFLS_REG_REQ);

	Manu = (SFLS_DATOUT & 0xFF000000)>>24;
	Type = (SFLS_DATOUT & 0x00FF0000)>>16;
	Capa = (SFLS_DATOUT & 0x0000FF00)>>8;
//	uart_printf("MANU : ",Manu);
//	uart_printf("TYPE : ",Type);
//	uart_printf("CAPA : ",Capa);
//	UART_STR("SerialFlash : ");

	switch(Manu)
	{
		case 0x1C:	//	EON
		{
			switch(Type)
			{
				case 0x30:	//	QUAD
				{
//					switch(Capa)
//					{
//						case 0x18:{UART_STR("EN25Q128-QUAD");break;}//	EN25Q128
//						case 0x17:{UART_STR("EN25Q64-QUAD"); break;}//	EN25Q64
//						case 0x16:{UART_STR("EN25Q32-QUAD"); break;}//	EN25Q32
//						case 0x14:{UART_STR("EN25Q80-QUAD"); break;}//	EN25Q80
//						case 0x13:{UART_STR("EN25Q40-QUAD"); break;}//	EN25Q40
//					}
					SFLS_REG_CMD = 0x38;
					SFLS_WB_RDCMD = 0xEB;		//	EQPI + QUAD
					SFLS_WB_WRCMD = 0x02;
					SFLS_WBCONT = 0x001EAAAA;
					SFLS_CMD = 0x10030000;
					while(SFLS_REG_REQ);
					break;
				}
				case 0x31:	//	SINGLE
				{
					switch(Capa)
					{
						case 0x16:{UART_STR("EN25F32-SINGLE"); break;}//	EN25F32
						case 0x15:{UART_STR("EN25F16-SINGLE"); break;}//	EN25F16
						case 0x14:{UART_STR("EN25F80-SINGLE"); break;}//	EN25F80
						case 0x13:{UART_STR("EN25F40-SINGLE"); break;}//	EN25F40
						case 0x12:{UART_STR("EN25F20-SINGLE"); break;}//	EN25F20
						case 0x11:{UART_STR("EN25F10-SINGLE"); break;}//	EN25F10
					}
					SFLS_CMD = 0x10020000;
					while(SFLS_REG_REQ);
					break;
				}
			}
			break;
		}
		case 0xEF:	//	Winbond
		{
			switch(Type)
			{
				case 0x30:	//	DUAL
				{
					switch(Capa)
					{
						case 0x13:{UART_STR("W25X40-DUAL");break;}	//	W25X20DV
						case 0x12:{UART_STR("W25X20-DUAL");break;}	//	W25X20DV
						case 0x11:{UART_STR("W25X10-DUAL");break;}	//	W25X10DV
					}
					SFLS_WB_RDCMD = 0x3B;		//	DUAL
					SFLS_WB_WRCMD = 0x02;
					SFLS_WBCONT = 0x00141000;
					SFLS_CMD = 0x10010000;
					while(SFLS_REG_REQ);
					break;
				}
				case 0x40:	//	QUAD
				{
					switch(Capa)
					{
						case 0x18:						//	W25Q128FV
						{
							UART_STR("W25Q128FV-QUAD");
							SFLS_REG_CMD = 0x06;
							SFLS_CMD = 0x10020000;		//	WE + MCK/2
							while(SFLS_REG_REQ);
							SFLS_REG_CMD = 0x31;
							SFLS_DATIN = 0x02000000;	//	QE
							SFLS_CMD = 0x10021C00;
							while(SFLS_REG_REQ);
//							SFLS_REG_CMD = 0x38;
//							SFLS_WB_RDCMD = 0xEB;		//	EQPI + QUAD
//							SFLS_WB_WRCMD = 0x02;
//							SFLS_WBCONT = 0x001EAAAA;
//							SFLS_CMD = 0x10030000; // 0x10030000
							while(SFLS_REG_REQ);
							SFLS_WB_RDCMD = 0xEB;		//	QUAD
							SFLS_WB_WRCMD = 0x32;
							SFLS_WBCONT = 0x001CA0A0;
							SFLS_CMD = 0x10010000; // 0x10030000
							while(SFLS_REG_REQ);
							break;
						}
						case (0x17):	//	W25Q64FV
						case (0x16):	//	W25Q32FV
						{
							if(Capa==0x17) { UART_STR("W25Q64FV-QUAD"); }
							else if(Capa==0x16) { UART_STR("W25Q32FV-QUAD"); }
							SFLS_REG_CMD = 0x06;
							SFLS_CMD = 0x10020000;		//	WE + MCK/2
							while(SFLS_REG_REQ);
							SFLS_REG_CMD = 0x01;
							SFLS_DATIN = 0x00020000;	//	QE
							SFLS_CMD = 0x10021C01;
							while(SFLS_REG_REQ);
							SFLS_WB_RDCMD = 0xEB;		//	QUAD
							SFLS_WB_WRCMD = 0x32;
							SFLS_WBCONT = 0x001CA0A0;
							SFLS_CMD = 0x10010000; // 0x10030000
							while(SFLS_REG_REQ);
							break;
						}
						case (0x15):	//	W25Q16DV
						case (0x14):	//	W25Q80DV
						case (0x13):	//	W25Q40CL
						case (0x12):	//	W25Q20CL
						{
							if(Capa==0x15) { UART_STR("W25Q16DV-QUAD"); }
							else if(Capa==0x14) { UART_STR("W25Q80DV-QUAD"); }
							else if(Capa==0x13) { UART_STR("W25Q40CL-QUAD"); }
							else if(Capa==0x12) { UART_STR("W25Q20CL-QUAD"); }
							SFLS_REG_CMD = 0x06;
							SFLS_CMD = 0x10020000;		//	WE + MCK/2
							while(SFLS_REG_REQ);
							SFLS_REG_CMD = 0x01;
							SFLS_DATIN = 0x00020000;	//	QE
							SFLS_CMD = 0x10021C01;
							while(SFLS_REG_REQ);
							SFLS_WB_RDCMD = 0xEB;		//	QUAD
							SFLS_WB_WRCMD = 0x32;
							SFLS_WBCONT = 0x001CA020;
							SFLS_CMD = 0x10010000;
							while(SFLS_REG_REQ);
							break;
						}
					}
					break;
				}
			}
			break;
		}
		case 0xBF:	//	SST
		{
			switch(Type)
			{
				case 0x25:	//	SINGLE
				{
					switch(Capa)
					{
						case 0x8D:{UART_STR("SST25VF040B-SINGLE");break;}	//	SST25VF040B
						case 0x8E:{UART_STR("SST25VF080B-SINGLE");break;}	//	SST25VF080B
						case 0x41:{UART_STR("SST25VF016B-SINGLE");break;}	//	SST25VF016B
						case 0x4A:{UART_STR("SST25VF032B-SINGLE");break;}	//	SST25VF032B
						case 0x4B:{UART_STR("SST25VF064C-SINGLE");break;}	//	SST25VF064C
					}
					SFLS_REG_CMD = 0x50;
					SFLS_CMD = 0x10020000;		//	WE + MCK/2
					while(SFLS_REG_REQ);
					SFLS_WB_RDCMD = 0x0B;		//	High speed Read Cmd
					SFLS_WB_WRCMD = 0x02;
					SFLS_WBCONT = 0x00140000;
					SFLS_CMD = 0x10010000;	//
					while(SFLS_REG_REQ);
					SFLS_REG_CMD = 0x01;
					SFLS_DATIN = 0x00000000;	//	Delete Write Protection
					SFLS_CMD = 0x10021C00;
					while(SFLS_REG_REQ);
					break;
				}
				case 0x26:	//	SINGLE
				{
					switch(Capa)
					{
						case 0x01:	//	SST26VF016
						case 0x02:	//	SST26VF032
						{
							if(Capa==0x01) { UART_STR("SST26VF016-SINGLE"); }
							else if(Capa==0x02) { UART_STR("SST26VF032-SINGLE"); }
							SFLS_REG_CMD = 0x50;
							SFLS_CMD = 0x10020000;		//	WE + MCK/2
							while(SFLS_REG_REQ);
							SFLS_WB_RDCMD = 0x0B;		//	High speed Read Cmd
							SFLS_WB_WRCMD = 0x02;
							SFLS_WBCONT = 0x00140000;
							SFLS_CMD = 0x10010000;	//
							while(SFLS_REG_REQ);
							SFLS_REG_CMD = 0x01;
							SFLS_DATIN = 0x00000000;	//	Delete Write Protection
							SFLS_CMD = 0x10021C00;
							while(SFLS_REG_REQ);
						}
					}
					break;
				}
			}
			break;
		}
		case 0x8C:	//	ESMT
		{
			switch(Type)
			{
				case 0x40:	//	QUAD
				{
					switch(Capa)
					{
						case 0x14:{UART_STR("F25L08QA-QUAD");break;}	//	F25L08QA
						case 0x15:{UART_STR("F25L16QA-QUAD");break;}	//	F25L16QA
					}
					SFLS_REG_CMD = 0x06;
					SFLS_CMD = 0x10020000;		//	WE + MCK/2
					while(SFLS_REG_REQ);
					SFLS_REG_CMD = 0x01;
					SFLS_DATIN = 0x40000000;	//	QE
					SFLS_CMD = 0x10021C00;
					while(SFLS_REG_REQ);
					SFLS_WB_RDCMD = 0xEB;		//	QUAD
					SFLS_WB_WRCMD = 0x32;
					SFLS_WBCONT = 0x001CA0A0;
					SFLS_CMD = 0x10010000; // 0x10030000
					while(SFLS_REG_REQ);
					break;
				}
				case 0x41:	//	QUAD
				{
					switch(Capa)
					{
						case 0x16:{UART_STR("F25L32QA-QUAD");break;}	//	F25L32QA
					}
					SFLS_REG_CMD = 0x06;
					SFLS_CMD = 0x10020000;		//	WE + MCK/2
					while(SFLS_REG_REQ);
					SFLS_REG_CMD = 0x01;
					SFLS_DATIN = 0x40000000;	//	QE
					SFLS_CMD = 0x10021C00;
					while(SFLS_REG_REQ);
					SFLS_WB_RDCMD = 0xEB;		//	QUAD
					SFLS_WB_WRCMD = 0x32;
					SFLS_WBCONT = 0x001CA0A0;
					SFLS_CMD = 0x10010000; // 0x10030000
					while(SFLS_REG_REQ);
					break;
				}
				case 0x30:	//	DUAL
				{
					switch(Capa)
					{
						case 0x10:{UART_STR("F25L05PA-DUAL");break;}	//	F25L05PA
						case 0x11:{UART_STR("F25L01PA-DUAL");break;}	//	F25L01PA
						case 0x12:{UART_STR("F25L02PA-DUAL");break;}	//	F25L02PA
						case 0x13:{UART_STR("F25L04PA-DUAL");break;}	//	F25L04PA
					}
					SFLS_WB_RDCMD = 0x3B;		//	DUAL
					SFLS_WB_WRCMD = 0x02;
					SFLS_WBCONT = 0x00141000;
					SFLS_CMD = 0x10010000;
					while(SFLS_REG_REQ);
					break;
				}
				case 0x20:	//	DUAL
				{
					switch(Capa)
					{
						case 0x16:{UART_STR("F25L32PA-DUAL");break;}	//	F25L32PA
						case 0x15:{UART_STR("F25L16PA-DUAL");break;}	//	F25L16PA
						case 0x14:{UART_STR("F25L08PA-DUAL");break;}	//	F25L08PA
						case 0x13:{UART_STR("F25L04PA-DUAL");break;}	//	F25L04PA
						case 0x12:{UART_STR("F25L02PA-DUAL");break;}	//	F25L02PA
						case 0x11:{UART_STR("F25L01PA-DUAL");break;}	//	F25L01PA
						case 0x10:{UART_STR("F25L05PA-DUAL");break;}	//	F25L05PA
					}
					break;
				}
				case 0x21:	//	DUAL
				{
					switch(Capa)
					{
						case 0x15:{UART_STR("F25L16PA-DUAL");break;}	//	F25L16PA
					}
					SFLS_WB_RDCMD = 0x3B;		//	DUAL
					SFLS_WB_WRCMD = 0x02;
					SFLS_WBCONT = 0x00141000;
					SFLS_CMD = 0x10010000;
					while(SFLS_REG_REQ);
					break;
				}
			}
			break;
		}
		case 0xC8:	  //	GigaDevice	// 170530 KSH
		{
			switch(Type)
			{
				case 0x40:	  //	QUAD
				{
					switch(Capa)
					{
						case 0x13:{UART_STR("GD25Q40B-QUAD");break;}	//	GD25Q40B
					}
					SFLS_REG_CMD = 0x06;
					SFLS_CMD = 0x10020000;		//	WE + MCK/2
					while(SFLS_REG_REQ);
					SFLS_REG_CMD = 0x01;
					SFLS_DATIN = 0x00020000;	//	QE
					SFLS_CMD = 0x10021C01;
					while(SFLS_REG_REQ);
					SFLS_WB_RDCMD =	0xEB;		//	QUAD read
					SFLS_WB_WRCMD =	0x02;		//	SINGLE write
					SFLS_WBCONT	= 0x001CA000;	//	WrEn + WaitEn + GapEn + Gap 3(M7-0) + Dummy2) -> WrEn = SFLS_WB_WR_EN, WaitEn = SFLS_WB_WAIT_EN
					SFLS_CMD = 0x10010000;		//	WB Update
					while(SFLS_REG_REQ);
					break;
				}
			}
			break;
		}
		default :	//	ETC
		{
			switch(Type)
			{
				case 0x30:	//	QUAD
				{
					SFLS_CMD = 0x10020000;
					while(SFLS_REG_REQ);
					break;
				}
				case 0x31:	//	SINGLE
				{
					SFLS_CMD = 0x10020000;
					while(SFLS_REG_REQ);
					break;
				}
			}
			break;
		}
	};
	return;
}


void ISPMB sfls_write_en(void)
{
	const UINT nIOM = SFLS_WB_RDCMD_IOM;

	SFLS_REG_CMD = 0x06;

	SFLS_CMD_GO(Req1,0,0,0,0,0,0,CmdIomA,0,0,0,0);
}

void ISPMB sfls_erase_sect(int Adr)
{
	const UINT nIOM = SFLS_WB_RDCMD_IOM;

	sfls_write_en();

	SFLS_REG_CMD = 0x20;
	SFLS_REG_ADR = (Adr & FLASH_ADDR_MASK);

	SFLS_CMD_GO(Req1,0,AdrEn1,0,0,WaitEn1,0,CmdIomA,AdrIomA,0,0,0);

#if 1
	//xFUNC_TIME_TX("DCACHE SET",
  #if 1
	int i=0;
	UINT *p = (UINT*)( FLS_BASE | (Adr&(~(FLASH_SECT_SIZE-1))) );
	for(i=0; i<(0x1000>>2); i++);
	{
		*p++ = 0xFFFFFFFF;
	}
  #else
	const UINT nAddr = FLS_BASE | (Adr&(~(FLASH_SECT_SIZE-1)));
	const UINT nStop = nAddr + 0x1000;

	//flush_dcache_range(nAddr, nStop);
	invalidate_dcache_range(nAddr, nStop);
	//invalidate_icache_range(nAddr, nStop);
  #endif
	//)
#endif
}

void sfls_write_reg(BYTE dat)
{
	const UINT nIOM = SFLS_WB_RDCMD_IOM;

	sfls_write_en();

	SFLS_REG_CMD = 0x01;

#if(model_Flash==0)  // 161103 HTY
// EON
	SFLS_DATIN = (dat<<24);
	SFLS_CMD_GO(Req1,0,0,0,DatEn1,WaitEn1,DatW,CmdIomA,0,DatIomA,0,0);
#else
// Winbond or GigaDevice	// 170530 KSH
	SFLS_DATIN = ((dat<<24)|(2<<16));
	SFLS_CMD_GO(Req1,0,0,0,DatEn1,WaitEn1,DatW,CmdIomA,0,DatIomA,0,1);
#endif
}

BYTE sfls_read_reg(void)
{
	const UINT nIOM = SFLS_WB_RDCMD_IOM;

	SFLS_REG_CMD = 0x05;

	SFLS_CMD_GO(Req1,0,0,0,DatEn1,WaitEn0,DatR,CmdIomA,0,DatIomA,0,0);

	return (SFLS_DATOUT>>24)&0xFF;
}

void ISPMB erase_sector(UINT sect, UINT cnt)
{
	BYTE bBuf;
	UINT i;
	for(i=0;i<cnt;i++) {
		i_uart_tx(1/*i*/);
		i_uart_rx0(&bBuf);	// for Watch Dog
		sfls_erase_sect((sect+i)*FLASH_SECT_SIZE);

		WDT_CNT_RST = 1;
	}
}

void ISPMB UccD_erase_sector(UINT sect, UINT cnt)
{
	UINT i;
	for(i=0;i<cnt;i++) {
		sfls_erase_sect((sect+i)*FLASH_SECT_SIZE);
		WDT_CNT_RST = 1;
	}
}


void ISPMB write_data(UINT addr, BYTE* buf, UINT len)
{
	//i_uart_tx(len-1);

	UINT i;

#if write_UINT == 1
	const UINT nPrelen = 4 - (addr%4);
	const UINT n4len = len - 3;

	for(i=0;i<nPrelen;i++) {
		_wr8(addr+i, buf[i]);
	}

	for(;i<n4len;i+=4) {
		//*(UINT*)(addr+i) = buf[i] + (buf[i+1]<<8) + (buf[i+2]<<16) + (buf[i+3]<<24);

		// 작은 자료형을 bit shift 하여 큰 자료형에 저장할 경우 오류 발생 가능 !!!
		*((volatile UINT *)(addr+i)) = (buf[i+3] + (buf[i+2]<<8) + (buf[i+1]<<16) + (buf[i+0]<<24));
		//*((volatile UINT *)(addr+i)) = (buf[i+3]&0xff) | ((buf[i+2]&0xff)<<8) | ((buf[i+1]&0xff)<<16) | ((buf[i]&0xff)<<24);

		//*((volatile UINT *)(addr+i)) = (buf[i+3]&0xff) | ((buf[i+2]<<8)&(0xff<<8)) | ((buf[i+1]<<16)&(0xff<<16)) | ((buf[i+0]<<24)&(0xff<<24));
		//volatile UINT nD = buf[i+3] | (buf[i+2]<<8) | (buf[i+1]<<16) | (buf[i]<<24);
		//_wr32(addr+i, nD);
	}

	for(;i<len;i++) {
		_wr8(addr+i, buf[i]);
	}
#else
	for(i=0;i<len;i++)
	{
		//*(BYTE*)(addr+i)=buf[i];
		_wr8(addr+i, buf[i]);
		//while(_rd8(addr+i) != buf[i]) _wr8(addr+i, buf[i]);
	}
#endif
}

//*************************************************************************************************
// Test Only
//*************************************************************************************************

#if (0)
void SerialFlashTest(void)
{
	#define TEST_SECTOR_START	40
	#define TEST_SECTOR_END		127

	UINT i, j, k;
	unsigned char databuf[MAX_DATA_LEN+24];
	for(i=0; i<sizeof(databuf); i++) databuf[i] = 0;

	//UINT addr_fsize = TEST_SECTOR_START * FLASH_SECT_SIZE;
	UINT datalen = MAX_DATA_LEN;

	erase_sector(TEST_SECTOR_START, TEST_SECTOR_END-TEST_SECTOR_START+1);

	for(i=TEST_SECTOR_START; i<=TEST_SECTOR_END; i++)
	{
		for(j=0; j<FLASH_SECT_SIZE; j++) {
			const UINT nAddr = FLS_BASE | (i*FLASH_SECT_SIZE + j);

			if(_rd8(nAddr) != 0xff) {
				TxStrNoIRQ2("Erase Error ", nAddr, 8, _rd8(nAddr), 8);
				goto SerialFlashTestEnd;
			}
		}

		TxStrNoIRQ("Sector Erase ", i, 2);
	}

	for(i=TEST_SECTOR_START; i<=TEST_SECTOR_END; i++)
	{
		for(j=0; j<FLASH_SECT_SIZE; j+=MAX_DATA_LEN) {
			const UINT nAddr = FLS_BASE | (i*FLASH_SECT_SIZE + j);
			write_data(nAddr, databuf, datalen);
		}

		TxStrNoIRQ("Sector Write ", i, 2);
	}

	for(i=TEST_SECTOR_START; i<=TEST_SECTOR_END; i++)
	{
		for(j=0; j<FLASH_SECT_SIZE; j+=MAX_DATA_LEN)
		{
			for(k=0; k<MAX_DATA_LEN; k++) {
				const UINT nAddr2 = FLS_BASE | (i*FLASH_SECT_SIZE + j + k);

				if(_rd8(nAddr2) != databuf[k]) {
					TxStrNoIRQ2("Write Error ", nAddr2, 8, _rd8(nAddr2), 8);
					goto SerialFlashTestEnd;
				}
			}
		}

		TxStrNoIRQ("Sector Read ", i, 2);
	}



SerialFlashTestEnd:

	return;
}

#endif