//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////*  PIC18F45K50   - SPI COMMUNICATION*////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////*  MASTER *//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define SPI_MASTER_ENABLE 1
#define SPI_MASTER_DISABLE 0
/////////
#define SPI_SPEED_FAST      1
#define SPI_SPEED_MEDIUM 2
#define SPI_SPEED_SLOW      3
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SPI_MASTER_INITIAL(unsigned char speed);
unsigned char SPI_MASTER_WRITE_READ(unsigned char data);
void SPI_MASTER_WRITE_READ_STRING(unsigned char *data);
void SPI_MASTER_WRITE_ONLY(unsigned char data);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL SPI - MASTER IN PIC16F1827*///////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SPI_MASTER_INITIAL(unsigned char speed)
{
    /*
     * DON'T FORGET TO CHANGE THE DIRECTION + DIGITAL IN 'PIC18F45K50_PORTS()'!!!
     */
    //****************************
    //  SDO - RB3 / RC7
    //  SDI - RB0
    //  SCK - RB1
    //  SS   - RA5 (ONLY FOR PIC AS SLAVE!)
    //****************************
        #pragma config SDOMX    = RB3       // SDO function location (CONFIG3H)
/*
SDOMX = RC7 0xBF SDO function is on RC7.
SDOMX = RB3 0xFF SDO function is on RB3.
 */
    ////////////////////////////DIRECTIONS OF THE PINS
    TRISB3=PIN_OUTPUT;  //SDO
    TRISB0=PIN_INPUT;    //SDI
    TRISB1=PIN_OUTPUT;  //SCK
    TRISB2=PIN_OUTPUT;  //CS_1
    TRISB4=PIN_OUTPUT;  //CS_2

    ////////////////////////////DATAON  THE PINS FOR THE INITIAL
    P_RB3=0;    //SDO - CLEAR PIN
    P_RB0=0;    //SDI - CLEAR PIN
    P_RB1=0;    //SCK - CLEAR PIN
    P_RB2=1;  //CS_1='1' for idle-not choosing the external device
    P_RB4=1;  //CS_2='1' for idle-not choosing the external device

    ////////////////////////////THE INTERRUPT FLAG
    PIE1bits.SSPIE=1;   //SSPIE='1'-enable SSPIF flag

    ////////////////////////////MSSP (SPI) CONFIGURATION
    SSPSTATbits.SMP=0;  //SMP='0'-sampled at the middle(in master mode only!)
    SSPSTATbits.CKE=0;  //CKE='0'-clock edge (on the start)
    //////////
    SSPCON1bits.WCOL=0; //no collision
    SSPCON1bits.SSPOV=0;    //no overflow
    SSPCON1bits.CKP=0;  //CKP='0'-idle state for clock is '0'

    switch(speed)
    {
        case 1:     //FAST
            /*
             * FOSC =  8Mhz  => 8,000,000/4  =  2,000,000 bps
             * FOSC = 16Mhz => 16,000,000/4 =   4,000,000 bps
             * FOSC = 24Mhz => 24,000,000/4 =   6,000,000 bps
             * FOSC = 48Mhz => 48,000,000/4 =   12,000,000 bps
             */
            SSPCON1bits.SSPM3=0;SSPCON1bits.SSPM2=0;SSPCON1bits.SSPM1=0;SSPCON1bits.SSPM0=0;    //SSP1M='0000'-FOSC/4
            break;
        case 2:     //MEDIUM
            /*
             * FOSC =  8Mhz  => 8,000,000/16  =  500,000 bps
             * FOSC = 16Mhz => 16,000,000/16 =  1,000,000 bps
             * FOSC = 24Mhz => 24,000,000/16 =  1,500,000 bps
             * FOSC = 48Mhz => 48,000,000/16 =  3,000,000 bps
             */
            SSPCON1bits.SSPM3=0;SSPCON1bits.SSPM2=0;SSPCON1bits.SSPM1=0;SSPCON1bits.SSPM0=1;    //SSP1M='0001'-FOSC/16
            break;
        case 3:     //SLOW
            /*
             * FOSC =  8Mhz  => 8,000,000/64  =  125,000 bps
             * FOSC = 16Mhz => 16,000,000/64 =  250,000 bps
             * FOSC = 24Mhz => 24,000,000/64 =  375,000 bps
             * FOSC = 48Mhz => 48,000,000/64 =  750,000 bps
             */
            SSPCON1bits.SSPM3=0;SSPCON1bits.SSPM2=0;SSPCON1bits.SSPM1=1;SSPCON1bits.SSPM0=0;    //SSP1M='0010'-FOSC/64
            break;
    }

    SSPCON1bits.SSPEN=SPI_MASTER_ENABLE;


    //SSP1STAT=0b01000000;		 	//SMP='0'-sampled at the middle(in master mode only!), CKE='0'-clock edge (on the start)
    //SSP1CON3=0b00000000;		 	//BOEN='1'-wait to check BF of SSP1STAT for updating SSP1BUF
    //SSP1CON1=0b00100001;		 	//SSP1EN='1'-enable SPI, CKP='0'-idle state for clock is '0'
						//SSP1M='0000'-FOSC/4  (time)=master! -> __delay_ms(10) in 'SPI_MASTER_WRITE_READ' + in 'SPI_SLAVE_SPECIAL_READ_WRITE' + in 'SPI_SLAVE_READ_WRITE'
						//SSP1M='0001'-FOSC/16 (time)=master! -> __delay_ms(10) in 'SPI_MASTER_WRITE_READ' + in 'SPI_SLAVE_SPECIAL_READ_WRITE' + in 'SPI_SLAVE_READ_WRITE'
						//SSP1M='0010'-FOSC/64 (time)=master! -> __delay_ms(15) in 'SPI_MASTER_WRITE_READ' + in 'SPI_SLAVE_SPECIAL_READ_WRITE' + in 'SPI_SLAVE_READ_WRITE'
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL SPI - MASTER IN PIC16F1827*///////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char SPI_MASTER_WRITE_READ(unsigned char data)
{
	__delay_ms(10);					//!!!CHANGE THE TIME LIKE THE SPEED OF DATA!!!

	SSPBUF=data;					//when witing data to 'SSP1BUF'-the data transmits
	while(!PIR1bits.SSPIF);					//(BF) wait here to finish transmits and we get retun data from the external device to 'SSP1BUF'

	__delay_ms(10);					//!!!CHANGE THE TIME LIKE THE SPEED OF DATA!!!

	data=SSPBUF;

	return data;					//return the data from 'SSP1BUF' - read - so BF+SSP1IF return to '0'!
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL SPI - MASTER IN PIC16F1827*///////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SPI_MASTER_WRITE_READ_STRING(unsigned char *data)
{
	unsigned char data_recived,i;

	for(i=0;data[i]!='\0';i++)
	{
		data_recived=SPI_MASTER_WRITE_READ(data[i]);
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL SPI - MASTER IN PIC16F1827*///////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SPI_MASTER_WRITE_ONLY(unsigned char data)
{
	SSPBUF=data;					//when witing data to 'SSP1BUF'-the data transmits
	while(!SSPSTATbits.BF); 					//(BF) wait here to finish transmits and we get retun data from the external device to 'SSP1BUF'
}


 