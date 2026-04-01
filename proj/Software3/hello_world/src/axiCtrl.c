#include "axiCtrl.h"		

int init_axi(axiCtrl *custom_reg, u32 base_addr){		//pointer to struct

	custom_reg ->baseAddress = base_addr; 				//Access object
	return 0;

}

void write_axi(axiCtrl *custom_reg, u32 write_data){

	Xil_Out32(custom_reg->baseAddress, write_data);     //function from xil_io library to write to memory address

}

u32 read_axi(axiCtrl *custom_reg){

	return Xil_In32(custom_reg->baseAddress + 4); 		//adding offset

}
