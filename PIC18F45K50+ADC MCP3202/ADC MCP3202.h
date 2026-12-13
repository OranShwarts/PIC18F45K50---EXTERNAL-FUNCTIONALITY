//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*DEFINED THE PINS OF LCD 1602*/////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define MCP3202_DEVICE_1 1
#define MCP3202_DEVICE_2 2
//////////////////
#define MCP3202_CS_1 P_RB2
#define MCP3202_CS_2 P_RB4
/////////////////
#define MCP3202_START 0b00000001
/////////////////     
// MODES:
#define MCP3202_MODE_00 0b00000000  //READING [CH0+]    +   [CH1-]
/*
 * CH0 => IN+
 * CH1 => IN-
 * /////////////////////
 * if ( CH0 =< CH1 )    =>  0000
 * if ( CH0 => [VDD-CH1] ) WHEN CH1='0000' => 4096,  ELSE THE VALUE WILL BE: VDD-CH1
 * CH1 LIMITS THE ACT OF CH0! CH0 IS THE MAIN SIGNAL!
 */
#define MCP3202_MODE_01 0b01000000  //READING [CH0-]    +   [CH1+]
/*
 * CH1 => IN+
 * CH0 => IN-
 * /////////////////////
 * if ( CH1 =< CH0 )    =>  0000
 * if ( CH1 => [VDD-CH0] ) WHEN CH0='0000' => 4096,  ELSE THE VALUE WILL BE: VDD-CH0
 * CH0 LIMITS THE ACT OF CH1! CH1 IS THE MAIN SIGNAL!
 */
#define MCP3202_MODE_10 0b10000000  //READING CH0 ONLY!
//  MODE '10' MEANS WE CAN READ FROM CH0 ONLY, FROM '0000' TO '4096' (2^12)
#define MCP3202_MODE_11 0b11000000  //READING CH1 ONLY!
//  MODE '11' MEANS WE CAN READ FROM CH1 ONLY, FROM '0000' TO '4096' (2^12)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int  MCP3202_READ_VALUE(unsigned char device_choose,unsigned char mode);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*WRITING CONTROL WORD FOR RTC*/////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int MCP3202_READ_VALUE(unsigned char device_choose,unsigned char mode)
{
    unsigned char configuration,mcp3202_high_bits,mcp3202_low_bits,stam;
    unsigned int mcp3202_value;

    switch(device_choose)
    {
        case 1:
            MCP3202_CS_1=0;             //enable SPI-enable external device-start transmiting
            break;
        case 2:
            MCP3202_CS_2=0;             //enable SPI-enable external device-start transmiting
            break;
    }
    ////////////////////////////////////////////////////////////////
    configuration=0b00000000;
    configuration=configuration+mode;
    configuration=configuration + 0b00100000;                    //MSBF= '1' => send MSB first
    ////////////////////////////////////////////////////////////////  
    stam=SPI_MASTER_WRITE_READ(MCP3202_START);                                        //send 'START'
    mcp3202_high_bits=SPI_MASTER_WRITE_READ(configuration);              //Send 'CONFIGURATION": Sgl/Diff   +   Odd/sign    +   MSBF
    mcp3202_low_bits=SPI_MASTER_WRITE_READ(stam);                                    //send using data, and get dummy data
    ////////////////////////////////////////////////////////////////
    mcp3202_high_bits=mcp3202_high_bits & 0b00001111;                                         //delete 'NULL' (bit no. 5)
    /*
     * IMPORTANT:
     * B11 B10 B9 B8 B7 B6 B5 B4 B3 B2 B1 B0
     * <      high   ><                low              >
     */
    switch(device_choose)
    {
        case 1:
            MCP3202_CS_1=1;             //disable SPI-enable external device-start transmiting
            break;
        case 2:
            MCP3202_CS_2=1;             //disable SPI-enable external device-start transmiting
            break;
    }

    mcp3202_value=mcp3202_high_bits;
    mcp3202_value=mcp3202_value<<8;
    mcp3202_value=mcp3202_value+mcp3202_low_bits;

    return mcp3202_value;
    
    // 'mcp3202_value' can be from '0000' to '4096' (2^12)
}

