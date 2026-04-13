/* **************************************************************************
 File Name	: 	Boot_twi.c
 Description:	EN772/801 - I2C device driver
 Designer	:	Lee, Gyu Hong
 Date		:	20. 12. 01
 Copyright ⓒ Eyenix Co., Ltd. All Rights Reserved.
*************************************************************************** */

#include "boot_main.h"

void InitI2c(void)
{
	TxStrNoIRQ("I2C Init.", 0, 0);

	// I2C CH0 : Sensor control only
	I2C0_SYNC = 0;
	I2C0_CLK_DIV = I2C_CLKDIV_MASTER;

	I2C0_MODE = 0;						//I2C Master Mode
	I2C0_IRQ_EN = 0;					// I2C Irq disable

	// I2C CH1
#if (model_I2C_CH1_Mode)
	// Slave Mode
	I2C1_CLK_DIV = I2C_CLKDIV_SLAVE;

	I2C1_MODE = 1;						// I2C Slave Mode
	I2C1_IRQ_EN = 1;					// I2C Irq enable

	I2C1_SLV_ADR = (SLAVE_DEVICE>>1);	// I2C Slave device address

#else
	// Master Mode
	I2C1_SYNC = 0;
	I2C1_CLK_DIV = I2C_CLKDIV_MASTER;

	I2C1_MODE = 0;
	I2C1_IRQ_EN = 0;

	if(I2C1_ACT) {												// master check
		TxStrNoIRQ("  >>Another master is working...", 0, 0);
		while(I2C1_ACT);
	}

#endif

}


// I2C CH0 Write & Read Function
BYTE ISPM0 I2c_CH0_write(BYTE dat, BYTE last, BYTE repeat)
{
	I2C0_TX_DAT = dat;
	I2C0_CONT_MST = (I2C0_CONT_MST&0xFFFF0000) | (repeat<<3) | ((repeat | last)<<2) | 3;
	while(I2C0_MST_GO);
	return I2C0_MST_ACK /*|| I2C0_MST_COL*/;
}

BYTE ISPM0 I2c_CH0_read(BYTE last, BYTE repeat)
{
	I2C0_CONT_MST = (I2C0_CONT_MST&0xFFFF0000) | (repeat<<3) | ((repeat | last)<<2) | 1;
	while(I2C0_MST_GO);
	return I2C0_RX_DAT;
}

// Example Code (I2C Single Mode)
void I2c_CH0_Single_write(BYTE abAddr, BYTE abData)
{
	while(I2c_CH0_write(TEST_DEVICE,0,0));		// STA + Device Address
	I2c_CH0_write(abAddr, 0,0);					// Address 1byte
	I2c_CH0_write(abData, 1,0);					// Data 1byte
}

BYTE I2c_CH0_Single_read(BYTE abAddr)
{
	BYTE bData = 0;

	while(I2c_CH0_write(TEST_DEVICE,0,0));		// STA + Device Address
	I2c_CH0_write(abAddr, 0,1);					// Address 1byte (Repeat)

	I2c_CH0_write((TEST_DEVICE | 0x1), 0,0);	// (Device Address |0x1)

	bData = I2c_CH0_read(1,0);					// Read 1byte

	return bData;
}

// Example Code (I2C Burst Mode)
void I2c_CH0_Burst_write(BYTE abAddr, BYTE* abData, UINT anNum)
{
	UINT i = 0;

	while(I2c_CH0_write(TEST_DEVICE,0,0));		// STA + Device Address
	I2c_CH0_write(abAddr, 0,0);					// Address 1byte

	for(i = 0; i < (anNum-1); i++){
	I2c_CH0_write(*(abData+i), 0,0);			// Data 1byte
	}
	I2c_CH0_write(*(abData+i), 1,0);			// Data 1byte
}

BYTE* I2c_CH0_Burst_read(BYTE abAddr, UINT anNum)
{
	BYTE* bData = {0,};
	UINT i = 0;

	while(I2c_CH0_write(TEST_DEVICE,0,0));		// STA + Device Address
	I2c_CH0_write(abAddr, 0,1);					// Address 1byte (Repeat)

	I2c_CH0_write((TEST_DEVICE | 0x1), 0,0);	// (Device Address |0x1)

	for(i = 0; i < (anNum-1); i++){
	*(bData+i) = I2c_CH0_read(0,0);				// Read 1byte
	}
	*(bData+i) = I2c_CH0_read(1,0);				// Read 1byte

	return bData;
}

#if(model_I2C_CH1_Mode==0)

// I2C CH1 Write & Read Function
BYTE ISPM0 I2c_CH1_write(BYTE dat, BYTE last, BYTE repeat)
{
	I2C1_TX_DAT = dat;
	I2C1_CONT_MST = (I2C1_CONT_MST&0xFFFF0000) | (repeat<<3) | ((repeat | last)<<2) | 3;
	while(I2C1_MST_GO);
	return I2C1_MST_ACK /*|| I2C1_MST_COL*/;
}

BYTE ISPM0 I2c_CH1_read(BYTE last, BYTE repeat)
{
	I2C1_CONT_MST = (I2C1_CONT_MST&0xFFFF0000) | (repeat<<3) | ((repeat | last)<<2) | 1;
	while(I2C1_MST_GO);
	return I2C1_RX_DAT;
}

// Example Code (I2C Single Mode)
void I2c_CH1_Single_write(BYTE abAddr, BYTE abData)
{
	while(I2c_CH1_write(TEST_DEVICE,0,0));		// STA + Device Address
	I2c_CH1_write(abAddr, 0,0);					// Address 1byte
	I2c_CH1_write(abData, 1,0);					// Data 1byte
}

BYTE I2c_CH1_Single_read(BYTE abAddr)
{
	BYTE bData = 0;

	while(I2c_CH1_write(TEST_DEVICE,0,0));		// STA + Device Address
	I2c_CH1_write(abAddr, 0,1);					// Address 1byte (Repeat)

	I2c_CH1_write((TEST_DEVICE | 0x1), 0,0);	// (Device Address |0x1)

	bData = I2c_CH1_read(1,0);					// Read 1byte

	return bData;
}

void I2c_CH1_Burst_write(BYTE abAddr, BYTE* abData, UINT anNum)
{
	UINT i = 0;

	while(I2c_CH1_write(TEST_DEVICE,0,0));		// STA + Device Address
	I2c_CH1_write(abAddr, 0,0);					// Address 1byte

	for(i = 0; i < (anNum-1); i++){
	I2c_CH1_write(*(abData+i), 0,0);			// Data 1byte
	}
	I2c_CH1_write(*(abData+i), 1,0);			// Data 1byte
}

BYTE* I2c_CH1_Burst_read(BYTE abAddr, UINT anNum)
{
	BYTE* bData = {0,};
	UINT i = 0;

	while(I2c_CH1_write(TEST_DEVICE,0,0));		// STA + Device Address
	I2c_CH1_write(abAddr, 0,1);					// Address 1byte (Repeat)

	I2c_CH1_write((TEST_DEVICE | 0x1), 0,0);	// (Device Address |0x1)

	for(i = 0; i < (anNum-1); i++){
	*(bData+i) = I2c_CH1_read(0,0);				// Read 1byte
	}
	*(bData+i) = I2c_CH1_read(1,0);				// Read 1byte

	return bData;
}

#endif

void ISPM0 IsrI2c(void)
{
}
