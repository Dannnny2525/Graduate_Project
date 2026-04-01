#ifndef _SRC_AXIHANDLER_H_		//need header guard to avoid multiple calls/instantiations
#define _SRC_AXIHANDLER_H_

//Creating Driver
#include <xil_types.h>
#include <xil_io.h>

typedef struct axiCtrl {
	u32 baseAddress;
} axiCtrl;

int init_axi(axiCtrl *custom_reg, u32 base_addr);	//Instance created and address

void write_axi(axiCtrl *custom_reg, u32 write_data);

u32 read_axi(axiCtrl *custom_reg);

#endif /*_SRC_AXIHANDLER_H_*/
