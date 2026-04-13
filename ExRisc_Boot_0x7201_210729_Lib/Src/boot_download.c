/* **************************************************************************
 File Name	: 	Boot_Download.c
 Description:	EN772/801 - F/W download using communication (UART, UCC)
 Designer	:	Park, Chanbin
 Date		:	20. 12. 01
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */

#include "boot_main.h"

extern const UINT _main_s;
extern const UINT _flag_addr;

//*************************************************************************************************
// UART Download
//-------------------------------------------------------------------------------------------------
//	PCHAN 21.1.29 UART DOWNLOAD variables

UINT DOWNbuf =0;
UINT BOXbuf=0;
UINT Box_cnt = 0;
UINT BUF_cnt = 0;

void ISPMB UART_Download(void)
{
	UINT i=0;
	unsigned char databuf[MAX_DATA_LEN+24];


	WDT_CNT_LMT = WDT_TIME * (MCLK/1000);
	WDT_CNT_EN = 1;

	i_uart_tx('-');

	while(1)
	{
		WDT_CNT_RST = 1;

		i_uart_rx0(databuf);	// cmd

		switch(databuf[0])
		{
		case PC_STX:		i=1; continue;
		case PC_CMD_DOWN:	if(i!=1) break; else i=2; continue;
		case PC_ETX:		if(i==2) i=3; break;
		default:			break;
		}

		if(i == 3)		{ i_uart_tx('+'); break; }
		else if(i!=0)	{ i_uart_tx('-'); i=0; }
	}

	while(1)
	{
		WDT_CNT_RST = 1;

		i_uart_rx0(databuf);	// cmd

		switch(databuf[0])
		{
		case CMD_FILE_SIZE:
		case CMD_WRITE:
		case CMD_READ:
		case CMD_RESET:		break;
		default:			i_uart_tx('-');	continue;
		}

		for(i=1;i<5;i++)
		{
			i_uart_rx0(databuf+i);
		}
		const UINT datalen = databuf[1] + (databuf[2]<<8) + (databuf[3]<<16) + (databuf[4]<<24);

		//address or file size
		for(i=0;i<datalen;i++)
		{
			i_uart_rx0(databuf+5+i);
		}
		//LSB first
		const UINT addr_fsize = databuf[5] + (databuf[6]<<8) + (databuf[7]<<16) + (databuf[8]<<24);

		switch(databuf[0])
		{
		case CMD_FILE_SIZE: {
			const UINT WRITE_START_SECTOR = (datalen == 8) ?
											(UINT)databuf[9] + (databuf[10]<<8) + (databuf[11]<<16) + (databuf[12]<<24) :
											((_main_s&FLASH_ADDR_MASK) / FLASH_SECT_SIZE)	/*APP_START_SECTOR*/ ;	// 2013.03.01 WRITE_START_SECTOR

			const UINT cnt = (addr_fsize/FLASH_SECT_SIZE) + ((addr_fsize%FLASH_SECT_SIZE) ? 1 : 0) ;
			BUF_cnt = cnt; // PCHAN 21.1.29 UART download variable

			/*sfls_erase_sect(0x70000);
			sfw32(0x70000, datalen);
			sfw32(0x70004, addr_fsize);
			sfw32(0x70008, WRITE_START_SECTOR);
			sfw32(0x7000c, cnt);*/

			erase_sector(WRITE_START_SECTOR,cnt);	// 2013.03.01 WRITE_START_SECTOR

			}
			break;
		case CMD_WRITE:
			write_data(FLS_BASE | addr_fsize, &databuf[9], datalen-4);

		//	PCHAN 21.1.29 UART download box display

			#define Box0Adrr  (0x0281)
			#define Box1Adrr  (0x0283)


			BOXbuf = (addr_fsize-0x8000)/0x1000;
			Box_cnt++;
			if(Box_cnt==BUF_cnt) DOWNbuf=BOXbuf;

			#define DispStep_Uart  (((GetIsp(Box1Adrr)&0xffff)-((GetIsp(Box1Adrr)>>16)&0xffff))*0x100 / (82*FLASH_SECT_SIZE/0x1000))
			#define BarLengTh_Uart (((GetIsp(Box1Adrr)>>16)&0xffff) + (DispStep_Uart+0x540)*(BOXbuf)/0x100/2)
			SetIsp(Box0Adrr, (GetIsp(Box0Adrr)&0xffff0000)|(BarLengTh_Uart>(GetIsp(Box1Adrr)&0xffff)?(GetIsp(Box1Adrr)&0xffff):BarLengTh_Uart));
			DispStr("UART downloading..Please Wait",4,4,29);
			break;
		case CMD_READ: {
			const UINT len = databuf[9] + (databuf[10]<<8) + (databuf[11]<<16) + (databuf[12]<<24);

#if read_UINT == 1
			const UINT nPrelen = 4 - (addr_fsize%4);
			const UINT n4len = len - 3;
			for(i=0;i<nPrelen;i++) {
				i_uart_tx(_rd8(FLS_BASE | (addr_fsize+i)));
			}

			for(;i<n4len;i+=4) {
				const UINT nBuf = _rd32(FLS_BASE | (addr_fsize+i));
				i_uart_tx(nBuf>>24);
				i_uart_tx(nBuf>>16);
				i_uart_tx(nBuf>>8);
				i_uart_tx(nBuf);
			}

			for(;i<len;i++) {
				i_uart_tx(_rd8(FLS_BASE | (addr_fsize+i)));
			}


			// PCHAN 21.1.29 UART download box display
			BOXbuf = (addr_fsize- 0x8000)/0x1000 + DOWNbuf;
			SetIsp(Box0Adrr, (GetIsp(Box0Adrr)&0xffff0000)|(BarLengTh_Uart>(GetIsp(Box1Adrr)&0xffff)?(GetIsp(Box1Adrr)&0xffff):BarLengTh_Uart));

#else
			for(i=0;i<len;i++) {
				//volatile const BYTE FlashData = *(volatile BYTE*)(addr_fsize+i);
				//volatile int j;
				//for( j=0; j<0x200/*0x1fab*/; j++) { asm("nop"); asm("nop"); asm("nop"); asm("nop"); }
				//i_uart_tx(*(char*)(addr_fsize+i));
				i_uart_tx(_rd8(FLS_BASE | (addr_fsize+i)));
				///*volatile*/ int j;
				//for( j=0; j<0x8/*0x1fab*/; j++) { asm("nop"); asm("nop"); asm("nop"); asm("nop"); }
			}
#endif
			}
			break;
		case CMD_RESET:
			SetIsp(0x271, 0x0);  // // PCHAN 21.02.23
			sfls_erase_sect(_flag_addr);
			WDT_CNT_LMT = 500 * (MCLK/1000);	// 500ms
			WDT_CNT_EN = 1;
			WDT_CNT_RST = 1;
			i_uart_tx('+');
			while(1);
			break;
		default:
			i_uart_tx('-');
			continue;
		}

		i_uart_tx('+');
	}
}

int UART_DownloadOn(void)
{

	const BYTE WriteFlg = _rd8(_flag_addr);

	if(WriteFlg == 0x80)
	{

		SetIsp(0x271, 0x7);  // // PCHAN 21.02.23
		//----------------------------------------------------------------------------------------
		// Flash Initilize
		#if model_FlashQuad == 1
			sfls_init();
		#else
			SFLS_CLKDIV = 1;		// Quad Read Mode에 비해 2배 정도 느림. SFLS_CLKDIV = 2로 하면 3배 정도 느림.
			SFLS_REG_WB_REQ = 1;
		#endif
		SFLS_WB_WAIT_EN = 1;
		SFLS_WB_WR_EN = 1;


		//----------------------------------------------------------------------------------------
		// Flash Block Protection
		//SFLS_BP_SET(1,0,1,1);
		SFLS_BP_SET(0,0,0,0);
		const BYTE bSF_Status = sfls_read_reg();

		//----------------------------------------------------------------------------------------
		// UART Download Run
		TxStrNoIRQ("Please Run the UART Download.", bSF_Status, 2);	// PC에서 대기중일 수 있으므로 '+' or '-' 전송 금지

		return 1;
	}
	return 0;
}


//*************************************************************************************************
// EX-SDI UCC Download
//-------------------------------------------------------------------------------------------------
#define DownLoadMsgOn       1      // Display Downloading Message on OSD & Downloading Error Message on ECM String.  0: off,  1: on

enum {
	CKS_Err0=0,  // CheckSum Error0
	CKS_Err1,    // CheckSum Error1
	CKS_Ok0,     // CheckSum Ok0
	CKS_Ok1,     // CheckSum Ok1
	ETX,         // Exit DownLoad Mode
	READY=8,     // Camera Ready
};

struct {
	BYTE Err : 1 ;
	BYTE Ok  : 1 ;
} FlgChng;

#define _READY_         bFlag= READY;  GpioSetLo(GPIO_LED)
#define CKS_Err 		bFlag= FlgChng.Err ? CKS_Err0 : CKS_Err1; FlgChng.Err++; GpioSetHi(GPIO_LED)
#define CKS_Ok	 		bFlag= FlgChng.Ok  ? CKS_Ok0  : CKS_Ok1 ; FlgChng.Ok++;  if(gnaddr_fsize%2 == 0) GpioSetLo(GPIO_LED); else GpioSetHi(GPIO_LED)
#define EXT_DownMode  	bFlag= ETX

#define Error		    ((bFlag==CKS_Err0)||(bFlag==CKS_Err1))
#define DATA_LEN  	256
BYTE gbSectSize=0;
UINT gnaddr_fsize=0;

//---------------------------
void AncDataSend(BYTE gbFlag)
{
#if(0)
  #if model_ISP == ISP_EN779
	SetIsp(0xA9, gbFlag);
  #elif model_ISP == ISP_EN771
  	SetIsp(0xE7, gbFlag);
  #elif model_ISP == ISP_EN781
	SetIsp(0x635, gbFlag<<12);
  #endif

#endif
	SetIsp(0x725, gbFlag); //	PCHAN 21.1.29 ancillary data send


}

void DownLoadStateMsg(BYTE STG, BYTE bErr)
{
    switch(STG)
    {
        case CHECK:
               if(bErr)	   TxStrNoIRQ("###Stable Check Sum Error###", 0, 0);
               break;
        case START:
               if(bErr)    TxStrNoIRQ("###STX Check Sum Error###", 0, 0);
               break;
        case _EXIT_:
               if(bErr)    TxStrNoIRQ("###ETX Check Sum Error###", 0, 0);
               break;
        case DownLoad:
               if(bErr)	   TxStrNoIRQ("###DownLoad Check Sum Error###", 0, 0);
               else
               {
               #if(0)
	        	   #define Box0Adrr  ((model_ISP == ISP_EN771) ? 0x0186 : (model_ISP == ISP_EN779) ? 0x02D9 : 0x0283)
				   #define Box1Adrr  ((model_ISP == ISP_EN771) ? 0x0188 : (model_ISP == ISP_EN779) ? 0x02DB : 0x0285)
			   #endif


				   #define DispStep  (((GetIsp(Box1Adrr)&0xffff)-((GetIsp(Box1Adrr)>>16)&0xffff))*0x100/(gbSectSize*FLASH_SECT_SIZE/DATA_LEN))
				   #define BarLengTh (((GetIsp(Box1Adrr)>>16)&0xffff)+DispStep*(gnaddr_fsize+5)/0x100)
				   SetIsp(Box0Adrr, (GetIsp(Box0Adrr)&0xffff0000)|(BarLengTh>(GetIsp(Box1Adrr)&0xffff)?(GetIsp(Box1Adrr)&0xffff):BarLengTh));
				   DispStr("UCC downloading.. Please Wait",4,4,29);
				}
               break;
        default :
               if(bErr)    TxStrNoIRQ("###Instruction Error###",0,0);
               break;
    }
}

void ExUccDownload(void)
{
    UINT i=0, nStartSect=0;
	BYTE databuf[DATA_LEN];
    BYTE bTestCnt=0, bErrCnt=0; // stability test variable
    BYTE DSTG=0, bFlag=0, j=0;
	BYTE insbuf[9];

	FlgChng.Err=0;
	FlgChng.Ok=0;
  //---------------------------------------
	WDT_CNT_LMT = 8*MCLK;
    WDT_CNT_EN = 1;
    WDT_CNT_RST = 1;
  //Send ancillary data 'READY' Flag
    _READY_;
	AncDataSend(bFlag);
  //---------------------------------------
    while(1)
    {   // flush trash data
        i_uart_rx1(databuf+j);

        if(databuf[j]==CMD_CHECK){
            if(databuf[(BYTE)(j-1)]==CHECK){
                for(j=0; j<6; j++) {
                    i_uart_rx1(databuf+j);
                }
                DSTG = CHECK;
                AncDataSend(CKS_Ok0);
                TxStrNoIRQ("###EX-SDI UCC Download Stability Testing###", 0, 0);
                break;
            }
        }
        j++;
    }
   //---------------------------------------
    while(1)
    {
 		BYTE bCheckSum=0;
        switch(DSTG){
            case CHECK :  // Read UCC Data from DVR
                    for(i=0; i<DATA_LEN; i++){
                        i_uart_rx1(databuf+i);
                        bCheckSum+=(databuf[i]);
                    }
                    break;
            case DownLoad: // Read Ucc Data from DVR
                    for(i=0; i<DATA_LEN; i++){
                        i_uart_rx1(databuf+i);
                        bCheckSum+=(databuf[i]);
                    }
                    break;
            case _EXIT_:
                    sfls_erase_sect(_flag_addr);
        			WDT_CNT_LMT = 500 * (MCLK/1000);
        			WDT_CNT_RST= 1;
        			while(1);
        			break;
        	default:
        	        break;
        }

		// Read UCC last BYTE from DVR
        for(i=0; i<8; i++)  *(insbuf+i)=0;
        for(i=0; i<8; i++)  i_uart_rx1(insbuf+i);
        WDT_CNT_RST = 1;

        switch(insbuf[0]){ // Stage Check and Send Feedback flag to DVR
            case CHECK:
                    if((insbuf[7]&0xFF) == (bCheckSum&0xFF))    { CKS_Ok; }
                    else { bErrCnt++; CKS_Err; }
                    DSTG=CHECK; bTestCnt++;

                    if(bErrCnt == DownloadEXT) {
                        TxStrNoIRQ("!!!EX-SDI UCC Connection is unstable!!!", 0, 0);
                        TxStrNoIRQ("------ Return To Main Sector ------", 0, 0);
                        // jump to 'main sector'
                        sfls_erase_sect(_flag_addr);
            			WDT_CNT_LMT = 500 * (MCLK/1000);
            			WDT_CNT_RST = 1;
            			while(1);
            	    }
                	else if(bTestCnt>=TestEnd) {
                		DSTG=START;
                		TxStrNoIRQ("###EX-SDI UCC Connection is stable###", 0, 0);
                	  #if DownLoadMsgOn

					  #if(0)
						#if(model_ISP==ISP_EN779)
		                  SetIsp(0x0078,0); //
                		#endif
                		SetIsp((model_ISP==ISP_EN771) ? 0x0181 : (model_ISP==ISP_EN779) ? 0x02D2 : 0x271, 7); //

					  #endif

                	  #endif
                	}
                    break;

            case START:
                    for(i=0;i<7;i++) bCheckSum+=insbuf[i];
                    if((insbuf[7]&0xFF)==(bCheckSum&0xFF)){
                        nStartSect=(insbuf[1]==0xA) ? (_main_s&FLASH_ADDR_MASK) : PAR_START;
                        gbSectSize = insbuf[3];
                        UccD_erase_sector((nStartSect>>12),gbSectSize);

                        DSTG=DownLoad; CKS_Ok;
                        TxStrNoIRQ("###UCCD Download START###", 0, 0);
                    }
                    else  { CKS_Err; }
                    break;

            case DownLoad:
                    if((insbuf[7]&0xFF) == (bCheckSum&0xFF)) {
                    	write_data(FLS_BASE + nStartSect + (gnaddr_fsize*DATA_LEN), &databuf[0], DATA_LEN);
                    	gnaddr_fsize++;
                    	CKS_Ok;
                    }
                    else { CKS_Err; }
                    DSTG = (gbSectSize==((gnaddr_fsize)>>4)) ? 0 : DownLoad;
                    break;

            case _EXIT_:
                    for(i=0;i<7;i++) bCheckSum+=insbuf[i];
                    if((insbuf[7]&0xFF)==(bCheckSum&0xFF)){
                        TxStrNoIRQ("###UccD Download Finish###",0,0);
						SetIsp(0x271, 0x0);  // // PCHAN 21.02.23
                        DSTG=_EXIT_;
                        EXT_DownMode;
                    }
                    else	{ CKS_Err; }
                    break;
            default:
                    CKS_Err;
                    break;
        }

        AncDataSend(bFlag); // Send Ancillary data to DVR for response

   #if DownLoadMsgOn
        DownLoadStateMsg(DSTG,Error);
   #endif
    }
}

int ExUccDownloadOn(void){ // 180129 PCB : EX-SDI UCC Download
	const BYTE WriteFlg = _rd8(_flag_addr);

	if(WriteFlg == 0x40){
        //----------------------------------------------------------------------------------------
		// BOX
		SetIsp(0x271, 0x7);  // // PCHAN 21.02.23

		// Flash Initilize
		#if model_FlashQuad == 1
			sfls_init();
		#else
			SFLS_CLKDIV = 1;		// Quad Read Mode에 비해 2배 정도 느림. SFLS_CLKDIV = 2로 하면 3배 정도 느림.
			SFLS_REG_WB_REQ = 1;
		#endif
		SFLS_WB_WAIT_EN = 1;
		SFLS_WB_WR_EN = 1;

		//----------------------------------------------------------------------------------------
		// Flash Block Protection
		//SFLS_BP_SET(1,0,1,1);
		SFLS_BP_SET(0,0,0,0);
		const BYTE bSF_Status = sfls_read_reg();

        TxStrNoIRQ("Please Run the UCCD Download.", bSF_Status, 2);
        return 1;
	}

	return 0;
}