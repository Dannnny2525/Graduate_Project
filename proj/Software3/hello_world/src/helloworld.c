/******************************************************************************
* Copyright (C) 2023 Advanced Micro Devices, Inc. All Rights Reserved.
* SPDX-License-Identifier: MIT
******************************************************************************/
/*
 * helloworld.c: simple test application
 *
 * This application configures UART 16550 to baud rate 9600.
 * PS7 UART (Zynq) is not initialized by this application, since
 * bootrom/bsp configures it to baud rate 115200
 *
 * ------------------------------------------------
 * | UART TYPE   BAUD RATE                        |
 * ------------------------------------------------
 *   uartns550   9600
 *   uartlite    Configurable only in HW design
 *   ps7_uart    115200 (configured by bootrom/bsp)
 */

#include <stdio.h>
#include <stdlib.h>
#include "platform.h"
#include "xil_printf.h"
#include "axiCtrl.h"
#include "pid.h"
#include <unistd.h>


volatile u32 operation;
volatile u32 error;
volatile u32 dutyValue;
volatile u32 adjustedDuty;

int main()
{
    init_platform();

    axiCtrl axi_regs; 
    init_axi(&axi_regs, XPAR_AXIINT_0_BASEADDR);

    dutyValue = 10;                                                 //Duty for desired RPM
    u32 frequency;

    while(1){

        xil_printf("------------------------New Cycle------------------------\n");
        // Calculate the commanded RPM value based on duty cycle value
        u32 cmdRPM = dutyToRPM(dutyValue);                      
        xil_printf("Commanded RPM: %d\n", cmdRPM);
        xil_printf("Duty Cycle value for commanded RPM: %d\n", dutyValue);
        
        // Read Hall A period value
        u32 periodVal = read_axi(&axi_regs);                        
        
        //Ignore noise from frequencies we will never see like above 3kHz and below 10 Hz
        if (periodVal > 10000 && periodVal <5000000){           

            // Calculate Hall A frequency value
            frequency = 50000000/periodVal;                        
            xil_printf("Hall A signal frequency: %d\n", frequency);
            
        }
        
        // Calculate RPM value based on Hall A frequency
        u32 readRPM = freqToRPM(frequency);                         
        xil_printf("Read RPM, derived from encoder freq: %d\n", readRPM);
        
        // Is the read RPM value high or low ?
        if(cmdRPM > readRPM){                                      
            operation = 1;
        }
        else{
            operation = 0;
        }

        // Calculate Error value
        error = abs((int)cmdRPM - (int)readRPM);                    
        xil_printf("RPM Error Value: %d\n", error);

        adjustedDuty = pidControl(dutyValue, error, operation);     
        xil_printf("PID Adjusted Duty Cycle Value: %d\n", adjustedDuty);
        
        //Corrected duty cycle value with PID logic sent to FPGA fabric for PWM output
        write_axi(&axi_regs, dutyConv(adjustedDuty));
    }
    
    
    cleanup_platform();
    return 0;
}
