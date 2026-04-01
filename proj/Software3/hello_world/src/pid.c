#include "pid.h"	
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>


volatile float oldError;
volatile float KPVal;
volatile float KDVal;
volatile float KIVal;


u32 pidControl(u32 duty, u32 error, u32 operation){
    
    static float KP;
    static float KD;
    static float KI;

    u32 result;

    KP = 0.05;
    KD = 0.1;
    KI = 0.1;

    KPVal = (float)error * KP;
    printf("KPVal: %.3f\n", KPVal);
    KDVal = ((float)error - oldError)*KD;
    printf("KDVal: %.3f\n", KDVal);
    KIVal = ((float)error + oldError)*KI;
    printf("KIVal: %.3f\n", KIVal);

    if(operation){
        result = (u32)((float)duty + KPVal + KDVal + KIVal);
        xil_printf("New Duty Value Operation: %d\n", result);
    }
    else{
        result = (u32)((float)duty - KPVal - KDVal - KIVal);
        xil_printf("New Duty Value !Operation: %d\n", result);
        
    }

    oldError = (float)error;
    printf("oldError: %.4f\n", oldError);
    
    return result;
     
}


u32 freqToRPM(u32 freq){

    u32 RPMVal;
    
    RPMVal = (freq * 60)/700;       //700 CPR (gearbox shaft)

    return RPMVal;
    
}

u32 dutyToRPM(u32 duty){

    u32 result;

    //3rd Order polynomial coefficients
    static double a = -0.00002;
    static double b = 0.00478;
    static double c = 2.25171;
    static double d = 0.43696;

    result = a*duty*duty*duty + b*duty*duty + c*duty - d;

    return result;
    
}



u32 dutyConv(u32 duty){
    
    u32 result;
    u32 multVal;

    // Add min and max conditions
    if(duty > 70) {
        result = 179;
    }
    else if (duty < 5){
        result = 5;
    }    
    else{
        multVal = duty*256;
        result = multVal/100; 
    }
    
    return result;
    
}