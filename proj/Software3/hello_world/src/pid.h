#ifndef _PIDHANDLER_H_		//need header guard to avoid multiple calls/instantiations
#define _PIDHANDLER_H_

//Creating Driver
#include <xil_types.h>
#include <xil_io.h>

//typedef struct axiCtrl {
//	u32 baseAddress;
//} axiCtrl;

//int init_axi(axiCtrl *custom_reg, u32 base_addr);	//Instance created and address

//void write_axi(axiCtrl *custom_reg, u32 write_data);

u32 pidControl(u32 duty, u32 error, u32 operation);

u32 avg_Freq(u32 freq);

u32 freqToRPM(u32 freq);

u32 dutyToRPM(u32 freq);

u32 dutyConv(u32 duty);

//extern u32 dutyValue;

#endif /*_PIDHANDLER_H_*/
