//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * INDEX:   bits per line * numbers of lines
 */
#include "GLCD 12864 - GRAPHICS - SPECIAL - 8_4.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 8_8.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 8_16.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 8_32.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 8_64.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 16_4.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 16_8.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 16_16.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 16_32.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 16_64.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 32_4.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 32_8.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 32_16.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 32_32.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 32_64.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 64_4.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 64_8.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 64_16.h"
#include "GLCD 12864 - GRAPHICS - SPECIAL - 64_32.h"
/////////////////////////////////MODES:
#define GLCD_12864_8x4 1
#define GLCD_12864_8x8 2
#define GLCD_12864_8x16 3
#define GLCD_12864_8x32 4
#define GLCD_12864_8x64 5
///////////////////
#define GLCD_12864_16x4 1
#define GLCD_12864_16x8 2
#define GLCD_12864_16x16 3
#define GLCD_12864_16x32 4
#define GLCD_12864_16x64 5
///////////////////
#define GLCD_12864_32x4 1
#define GLCD_12864_32x8 2
#define GLCD_12864_32x16 3
#define GLCD_12864_32x32 4
#define GLCD_12864_32x64 5
///////////////////
#define GLCD_12864_64x4 1
#define GLCD_12864_64x8 2
#define GLCD_12864_64x16 3
#define GLCD_12864_64x32 4
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GLCD128_GRAPHIC_CHARACTERS_2ARR(unsigned char *data_1,unsigned char *data_2,unsigned char v_start,unsigned char h_start,unsigned char v_stop,unsigned char h_stop);
void GLCD128_GRAPHIC_CHARACTERS_1ARR(unsigned char *data,unsigned char v_start,unsigned char h_start,unsigned char v_stop,unsigned char h_stop);
////////////////USE THIS 4 FUNCTIONS ONLY:
void GLCD128_GRAPHIC_SPECIAL_8_HORIZONTAL_SIZE(unsigned char mode,unsigned char *data_1,unsigned char *data_2,unsigned char v_start,unsigned char h_start);
void GLCD128_GRAPHIC_SPECIAL_16_HORIZONTAL_SIZE(unsigned char mode,unsigned char *data,unsigned char v_start,unsigned char h_start);
void GLCD128_GRAPHIC_SPECIAL_32_HORIZONTAL_SIZE(unsigned char mode,unsigned char *data,unsigned char v_start,unsigned char h_start);
void GLCD128_GRAPHIC_SPECIAL_64_HORIZONTAL_SIZE(unsigned char mode,unsigned char *data,unsigned char v_start,unsigned char h_start);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL LCD 1602 FOR 4 BITS*///////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GLCD128_GRAPHIC_CHARACTERS_2ARR(unsigned char *data_1,unsigned char *data_2,unsigned char v_start,unsigned char h_start,unsigned char v_stop,unsigned char h_stop)
{
    /*
     * VERTICAL - 64 lines
     * HORIZONTAL - 16 bytes every line
     * every write to the GLCD, we send 2 bytes!
     */
    unsigned char v,h,c;

    c=0;

    for(v=v_start;v<v_stop;v++)
    {
        if(v<32)
        {
            for(h=h_start;h<h_stop;h++)
            {
                GLCD12864_WriteCommand(0x80+v);
                GLCD12864_WriteCommand(0x80+h);

                GLCD12864_WriteData(data_1[c]);
                GLCD12864_WriteData(data_2[c]);

                c=c++;
            }
        }
        else
        {
            for(h=h_start;h<h_stop;h++)
            {
                GLCD12864_WriteCommand(0x80 | (v-32));
                GLCD12864_WriteCommand(0x88 | h);

                GLCD12864_WriteData(data_1[c]);
                GLCD12864_WriteData(data_2[c]);

                c=c++;
            }
        }
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GLCD128_GRAPHIC_CHARACTERS_1ARR(unsigned char *data,unsigned char v_start,unsigned char h_start,unsigned char v_stop,unsigned char h_stop)
{
    /*
     * VERTICAL - 64 lines
     * HORIZONTAL - 16 bytes every line
     * every write to the GLCD, we send 2 bytes!
     */
    unsigned char v,h,c;

    c=0;

    for(v=v_start;v<v_stop;v++)
    {
        if(v<32)
        {
            for(h=h_start;h<h_stop;h++)
            {
                GLCD12864_WriteCommand(0x80+v);
                GLCD12864_WriteCommand(0x80+h);

                GLCD12864_WriteData(data[c]);
                GLCD12864_WriteData(data[c+1]);

                c=c+2;
            }
        }
        else
        {
            for(h=h_start;h<h_stop;h++)
            {
                GLCD12864_WriteCommand(0x80 | (v-32));
                GLCD12864_WriteCommand(0x88 | h);

                GLCD12864_WriteData(data[c]);
                GLCD12864_WriteData(data[c+1]);

                c=c+2;
            }
        }
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//*******************************************************************************************************//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GLCD128_GRAPHIC_SPECIAL_8_HORIZONTAL_SIZE(unsigned char mode,unsigned char *data_1,unsigned char *data_2,unsigned char v_start,unsigned char h_start)
{
    unsigned char v_stop,h_stop;
    
    switch(mode)
    {
        case 1:         //8_4
            v_stop=v_start+4;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_2ARR(data_1,data_2,v_start,h_start,v_stop,h_stop);
            break;
        case 2:         //8_8
            v_stop=v_start+8;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_2ARR(data_1,data_2,v_start,h_start,v_stop,h_stop);
            break;
        case 3:         //8_16
            v_stop=v_start+16;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_2ARR(data_1,data_2,v_start,h_start,v_stop,h_stop);
            break;
        case 4:         //8_32
            v_stop=v_start+32;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_2ARR(data_1,data_2,v_start,h_start,v_stop,h_stop);
            break;
        case 5:         //8_64
            v_stop=v_start+64;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_2ARR(data_1,data_2,v_start,h_start,v_stop,h_stop);
            break;
    }
}
void GLCD128_GRAPHIC_SPECIAL_16_HORIZONTAL_SIZE(unsigned char mode,unsigned char *data,unsigned char v_start,unsigned char h_start)
{
    unsigned char v_stop,h_stop;

    switch(mode)
    {
        case 1:         //16_4
            v_stop=v_start+4;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 2:         //16_8
            v_stop=v_start+8;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 3:         //16_16
            v_stop=v_start+16;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 4:         //16_32
            v_stop=v_start+32;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 5:         //16_64
            v_stop=v_start+64;       h_stop=h_start+1;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
    }
}
void GLCD128_GRAPHIC_SPECIAL_32_HORIZONTAL_SIZE(unsigned char mode,unsigned char *data,unsigned char v_start,unsigned char h_start)
{
    unsigned char v_stop,h_stop;

    switch(mode)
    {
        case 1:         //32_4
            v_stop=v_start+4;       h_stop=h_start+2;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 2:         //32_8
            v_stop=v_start+8;       h_stop=h_start+2;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 3:         //32_16
            v_stop=v_start+16;       h_stop=h_start+2;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 4:         //32_32
            v_stop=v_start+32;       h_stop=h_start+2;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 5:         //32_64
            v_stop=v_start+64;       h_stop=h_start+2;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
    }
}
void GLCD128_GRAPHIC_SPECIAL_64_HORIZONTAL_SIZE(unsigned char mode,unsigned char *data,unsigned char v_start,unsigned char h_start)
{
    unsigned char v_stop,h_stop;

    switch(mode)
    {
        case 1:         //64_4
            v_stop=v_start+4;       h_stop=h_start+4;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 2:         //64_8
            v_stop=v_start+8;       h_stop=h_start+4;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 3:         //64_16
            v_stop=v_start+16;       h_stop=h_start+4;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
        case 4:         //64_32
            v_stop=v_start+32;       h_stop=h_start+4;    GLCD128_GRAPHIC_CHARACTERS_1ARR(data,v_start,h_start,v_stop,h_stop);
            break;
    }
}