//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*USFULL LIBRARIES*//////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <xc.h>
#include "CONFIGURATION PIC18F45K50.h"
//#include "INTERNAL EEPROM PIC18F45K50.h"
//#include "INTERRUPTS PIC18F45K50.h"
//#include "LCD 1602.h"
//#include "PWM PIC18F45K50.h"
#include "SPI COMMUNICATION PIC18F45K50.h"
//#include "ADC MCP3202.h"
#include "DAC MCP4922.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*MAIN PROGRAM*//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void main()
{
    unsigned int   a=0,
                                    b=500,
                                    c=1000,
                                    d=1500,
                                    e=2000,
                                    f=2500,
                                    g=3000,
                                    h=3500,
                                    i=4000,

    PIC18F45K50_INITIAL();
    
    SPI_MASTER_INITIAL(SPI_SPEED_MEDIUM);

    P_RA0=1;

    while(1)
    {
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,a);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,i);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,b);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,h);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,c);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,g);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,d);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,f);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,e);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,e);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,f);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,d);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,g);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,c);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,h);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,b);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_A,i);
            __delay_ms(10);
            MCP4922_WRITE_VALUE(MCP4922_DEVICE_1,MCP4922_DAC_B,a);
            __delay_ms(10);
    }
}
