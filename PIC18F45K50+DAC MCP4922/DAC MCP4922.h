//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*DEFINED THE PINS OF LCD 1602*/////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define MCP4922_DEVICE_1 1
#define MCP4922_DEVICE_2 2
#define MCP4922_DEVICE_3 3
//////////////////
#define MCP4922_CS_1 PORTBbits.RB2
#define MCP4922_CS_2 PORTBbits.RB4
#define MCP4922_CS_3 PORTBbits.RB5
/////////////////     
// MODES:
#define MCP4922_DAC_A   0b00110000      //A/B='0'   BUF='0'     GA='1'      SHDN='1'    //normal oparation
#define MCP4922_DAC_B   0b10110000      //A/B='1'   BUF='0'     GA='1'      SHDN='1'    //normal oparation
//////////
#define MCP4922_DAC_A_BUFFERED   0b01110000      //A/B='0'   BUF='1'     GA='1'      SHDN='1'    //normal oparation with noise filter
#define MCP4922_DAC_B_BUFFERED   0b11110000      //A/B='1'   BUF='1'     GA='1'      SHDN='1'    //normal oparation with noise filter
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MCP4922_WRITE_VALUE(unsigned char device_choose,unsigned char mode,unsigned int value);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*WRITING CONTROL WORD FOR RTC*/////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MCP4922_WRITE_VALUE(unsigned char device_choose,unsigned char mode,unsigned int value)
{
    unsigned char mcp4922_high_bits,mcp4922_low_bits;
    unsigned int keep;

    /*
     * MOST IMPORTANT!!!    'value' of MCP4922 can be from '0000' to '4095' (2^12)!!!
     */
    
    value=value & 0x0fff;   //we delete the high 4 bits (for configuration), 'fff' => we keep the 12 bit data (value)
    ////////////////////////////////////////////////////////////////
    keep=value;
    keep=keep & 0x00ff;         //delete the high byte, keep the low byte
    mcp4922_low_bits=keep;
    /////////////
    keep=value;
    keep=keep & 0xff00;         //delete the low byte, keep the high byte
    keep=keep>>8;                     //move the high byte to the right (the place of low byte!)
    keep=keep & 0x00ff;         //delete the high byte, keep the low byte
    keep=keep+mode;                 //adding the '4 CONFIGURATION BITS' to 'mcp4922_high_bits'!!!
    mcp4922_high_bits=keep;
    ////////////////////////////////////////////////////////////////
    switch(device_choose)
    {
        case 1:
            MCP4922_CS_1=0;             //enable SPI-enable external device-start transmiting
            break;
        case 2:
            MCP4922_CS_2=0;             //enable SPI-enable external device-start transmiting
            break;
        case 3:
            MCP4922_CS_3=0;             //enable SPI-enable external device-start transmiting
            break;
    }

    __delay_ms(10);
    ////////////////////////////////////////////////////////////////
    SPI_MASTER_WRITE_ONLY(mcp4922_high_bits);

    SPI_MASTER_WRITE_ONLY(mcp4922_low_bits);
    ////////////////////////////////////////////////////////////////
    __delay_ms(10);

    switch(device_choose)
    {
        case 1:
            MCP4922_CS_1=1;             //disable SPI-enable external device-start transmiting
            break;
        case 2:
            MCP4922_CS_2=1;             //disable SPI-enable external device-start transmiting
            break;
        case 3:
            MCP4922_CS_3=1;             //disable SPI-enable external device-start transmiting
            break;
    }
}

