//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "GLCD 12864 - GRAPHICS - 8_LINES.h"
///////////////////////////
#include "GLCD 12864 - GRAPHICS - PICTURE_1.h"
#include "GLCD 12864 - GRAPHICS - PICTURE_2.h"
#include "GLCD 12864 - GRAPHICS - PICTURE_3.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GLCD12864_EnableGraphics();                                                                                           //=>USE FOR ENABLE GRAPHIC [graphic]
void GLCD12864_DisableGraphics();                                                                                         //=>USE FOR DISABLE GRAPHIC [graphic]
void GLCD12864_ClearGraphics();                                                                                              //=>USE FOR CLEAR [graphic]
void GLCD12864_WriteByte(unsigned char command);
void GLCD12864_WriteData(unsigned char data);
void GLCD12864_WriteCommand(unsigned char command);
void GLCD12864_FillScreenGraphics(const unsigned char* graphic);                 //=>USE FOR PICTURE [graphic]
void GLCD12864_GraphicsDisplayString(unsigned char line, char* str);          //=>USE FOR TEXT - 8 LINES OPTIONS [graphic]
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*DEFINED THE PINS OF LCD 1602*/////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GLCD12864_EnableGraphics()
{
	GLCD12864_WriteCommand(0x20);
	__delay_ms(1);
	GLCD12864_WriteCommand(0x24);			// Switch to extended instruction mode.
	__delay_ms(1);
	GLCD12864_WriteCommand(0x26);			// Enable graphics mode.
	__delay_ms(1);
}

void GLCD12864_DisableGraphics()
{
	GLCD12864_WriteCommand(0x20);			// Graphics and extended instruction mode turned off.
	__delay_ms(1);
}

void GLCD12864_ClearGraphics()
{
	// This function performs similar to the LCD_FillScreenGraphics but
	// only zeros are sent into the screen instead of data from an array.
	unsigned char x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			GLCD12864_WriteCommand(0x80 | y);
                        GLCD12864_WriteCommand(0x80);
		}
		else
		{
			GLCD12864_WriteCommand(0x80 | (y-32));
                        GLCD12864_WriteCommand(0x88);
		}
		for(x = 0; x < 8; x++)
		{
			GLCD12864_WriteData(0x00);
			GLCD12864_WriteData(0x00);
		}
	}
}
void GLCD12864_WriteByte(unsigned char command)
{
    GLCD12864_EN = 1;
	__delay_us(20);
	// Move higher nibble first
	GLCD12864_D4 = (command & (1 << 4)) >> 4;
    GLCD12864_D5 = (command & (1 << 5)) >> 5;
    GLCD12864_D6 = (command & (1 << 6)) >> 6;
    GLCD12864_D7 = (command & (1 << 7)) >> 7;
	__delay_us(20);
	GLCD12864_EN = 0;

	GLCD12864_EN = 1;
	__delay_us(20);
	// Then move the lower nibble
    GLCD12864_D4 = (command & (1 << 0)) >> 0;
    GLCD12864_D5 = (command & (1 << 1)) >> 1;
    GLCD12864_D6 = (command & (1 << 2)) >> 2;
    GLCD12864_D7 = (command & (1 << 3)) >> 3;
	__delay_us(20);
    GLCD12864_EN = 0;
//10-30-50-100-500-1000 => FOR 4MHZ!!!
//	__delay_us(10);					// Please increase this delay if the screen is not showing things correctly.
}

void GLCD12864_WriteData(unsigned char data) //write data
{
	GLCD12864_RS=1;
	GLCD12864_WriteByte(data);
}

void GLCD12864_WriteCommand(unsigned char command) //write command
{
	GLCD12864_RS=0;
	GLCD12864_WriteByte(command);
}
void GLCD12864_FillScreenGraphics(const unsigned char* graphic)
{
	unsigned char x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			for(x = 0; x < 8; x++)							// Draws top half of the screen.
			{												// In extended instruction mode, vertical and horizontal coordinates must be specified before sending data in.
				GLCD12864_WriteCommand(0x80 | y);					// Vertical coordinate of the screen is specified first. (0-31)
    			GLCD12864_WriteCommand(0x80 | x);					// Then horizontal coordinate of the screen is specified. (0-8)
				GLCD12864_WriteData(graphic[2*x + 16*y]);			// Data to the upper byte is sent to the coordinate.
				GLCD12864_WriteData(graphic[2*x+1 + 16*y]);		// Data to the lower byte is sent to the coordinate.
			}
		}
		else
		{
			for(x = 0; x < 8; x++)							// Draws bottom half of the screen.
			{												// Actions performed as same as the upper half screen.
				GLCD12864_WriteCommand(0x80 | (y-32));			// Vertical coordinate must be scaled back to 0-31 as it is dealing with another half of the screen.
    			GLCD12864_WriteCommand(0x88 | x);
				GLCD12864_WriteData(graphic[2*x + 16*y]);
				GLCD12864_WriteData(graphic[2*x+1 + 16*y]);
			}
		}

	}
}
///////////////////*****************************
void GLCD12864_GraphicsDisplayString(unsigned char line, char* str)
{
	// Output text to the LCD in graphics mode using a 5x7 font
	// Each char occupies 6 cols, 8 lines, including of space to next char
	unsigned char row;
	unsigned char colInd;
	unsigned char shouldContinue = 1;
	unsigned char count = 0;

	while(*str && shouldContinue)
	{
		unsigned char letterA = *str++;
		if (letterA == 0)
		{
			letterA = 32;
			shouldContinue = 0;
		}

		// if string length is odd, last letter does not come in pair, append space
		unsigned char letterB = *str++;
		if (letterB == 0)
		{
			letterB = 32; // odd number of characters in a string, replace NULL with space
			shouldContinue = 0;
		}

		unsigned char indA = letterA < 0x52 ? letterA - 0x20 : letterA - 0x52;
		unsigned char indB = letterB < 0x52 ? letterB - 0x20 : letterB - 0x52;
		unsigned char colListA[5];
		unsigned char colListB[5];

	    if(letterA < 0x52){
			colListA[4] = Alpha1[(indA*5)];
			colListA[3] = Alpha1[(indA*5)+1];
			colListA[2] = Alpha1[(indA*5)+2];
			colListA[1] = Alpha1[(indA*5)+3];
			colListA[0] = Alpha1[(indA*5)+4];
		}
		else
		{
			colListA[4] = Alpha2[(indA*5)];
			colListA[3] = Alpha2[(indA*5)+1];
			colListA[2] = Alpha2[(indA*5)+2];
			colListA[1] = Alpha2[(indA*5)+3];
			colListA[0] = Alpha2[(indA*5)+4];
		}

	    if(letterB < 0x52){
			colListB[4] = Alpha1[(indB*5)];
			colListB[3] = Alpha1[(indB*5)+1];
			colListB[2] = Alpha1[(indB*5)+2];
			colListB[1] = Alpha1[(indB*5)+3];
			colListB[0] = Alpha1[(indB*5)+4];
		}
		else
		{
			colListB[4] = Alpha2[(indB*5)];
			colListB[3] = Alpha2[(indB*5)+1];
			colListB[2] = Alpha2[(indB*5)+2];
			colListB[1] = Alpha2[(indB*5)+3];
			colListB[0] = Alpha2[(indB*5)+4];
		}

		for (row=0;row<8;row++)
		{
			if (line < 4)	// first half
			{
				GLCD12864_WriteCommand(0x80 | (line * 8 + row));
				GLCD12864_WriteCommand(0x80 | count);
			}
			else
			{
				GLCD12864_WriteCommand(0x80 | ( (line-4) * 8 + row));
				GLCD12864_WriteCommand(0x88 | count);
			}

			unsigned char dataA = 0x00;
			for (colInd=0;colInd<5;colInd++)
			{
				if (colListA[colInd] & (1 << row))
				{
					dataA = dataA | (1 << (colInd+3));
				}
			}

			unsigned char dataB = 0x00;
			for (colInd=0;colInd<5;colInd++)
			{
				if (colListB[colInd] & (1 << row))
				{
					dataB = dataB | (1 << (colInd+3));
				}
			}

			GLCD12864_WriteData(dataA);
			GLCD12864_WriteData(dataB);
		}

		count++;
	}
}