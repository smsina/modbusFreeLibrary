#include "mb.h" 
#include "sysVar.h"

#define REG_INPUT_START 0 
#define REG_INPUT_NREGS 1000 
static USHORT   usRegInputStart = REG_INPUT_START; 
//static USHORT   usRegInputBuf[REG_INPUT_NREGS]; 
void writeRegCallBack(uint16_t writeReg ,uint16_t regIndex ); 
uint16_t readRegCallBack(uint16_t regIndex); 

eMBErrorCode 
eMBRegInputCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs ) 
{ 
    eMBErrorCode    eStatus = MB_ENOERR; 
    int             iRegIndex; 
    uint16_t readReg; 
    if( ( usAddress >= REG_INPUT_START ) 
        && ( usAddress + usNRegs <= REG_INPUT_START + REG_INPUT_NREGS ) ) 
    { 
        iRegIndex = ( int )( usAddress - usRegInputStart ); 
        while( usNRegs > 0 ) 
        { 
            readReg = readRegCallBack(iRegIndex-1); 
            readReg = 100; 
            *pucRegBuffer++ = 
                ( unsigned char )( readReg >> 8 ); 
            *pucRegBuffer++ = 
                ( unsigned char )( readReg & 0xFF ); 
            iRegIndex++; 
            usNRegs--; 
        } 
    } 
    else 
    { 
        eStatus = MB_ENOREG; 
    } 
 
    return eStatus; 
} 
 
eMBErrorCode 
eMBRegHoldingCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs, 
                 eMBRegisterMode eMode ) 
{ 
    eMBErrorCode    eStatus = MB_ENOERR; 
    int             iRegIndex; 
    uint16_t readReg; 
    uint16_t writeReg; 
    if( ( usAddress >= REG_INPUT_START ) 
        && ( usAddress + usNRegs <= REG_INPUT_START + REG_INPUT_NREGS ) ) 
    { 
      if(eMode == MB_REG_READ) 
      { 
      iRegIndex = ( int )( usAddress - usRegInputStart ); 
        while( usNRegs > 0 ) 
        { 
            readReg = readRegCallBack(iRegIndex-1); 
            *pucRegBuffer++ = 
                ( unsigned char )( readReg >> 8 ); 
            *pucRegBuffer++ = 
                ( unsigned char )( readReg & 0xFF ); 
            iRegIndex++; 
            usNRegs--; 
        } 
      } 
      else if(eMode == MB_REG_WRITE) 
      { 
      iRegIndex = ( int )( usAddress - usRegInputStart ); 
        while( usNRegs > 0 ) 
        { 
            //*pucRegBuffer++ = 
            //    ( unsigned char )( usRegInputBuf[iRegIndex] >> 8 ); 
            //*pucRegBuffer++ = 
            //    ( unsigned char )( usRegInputBuf[iRegIndex] & 0xFF ); 
          writeReg = *pucRegBuffer++ << 8; 
          writeReg |= *pucRegBuffer++; 
           
          writeRegCallBack(writeReg ,iRegIndex-1 ); 
//          usRegInputBuf[iRegIndex] = *pucRegBuffer++ << 8; 
//          usRegInputBuf[iRegIndex] |= *pucRegBuffer++; 
           
          iRegIndex++; 
          usNRegs--; 
        } 
      } 
    } 
    else 
    { 
        eStatus = MB_ENOREG; 
    } 
 
    return eStatus; 
     
} 
 
 
eMBErrorCode 
eMBRegCoilsCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNCoils, 
               eMBRegisterMode eMode ) 
{ 
    return MB_ENOREG; 
} 
 
eMBErrorCode 
eMBRegDiscreteCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNDiscrete ) 
{ 
    return MB_ENOREG; 
} 
void __aeabi_assert(const char *expr, const char *file, int line) 
{ 
 
} 
//Section for reading Holding registers 
uint16_t readRegCallBack(uint16_t regIndex) 
{
	uint64_t u64 = 0;
	uint32_t u32 = 0;
	uint16_t reg = 0; 
	int16_t  s16 = 0;
	float    f32 = 0.0f;
	switch (regIndex)
	{  
        case 0x00:
            reg = 0x1234;
        break;
        case 0x01:
            reg = 0x5678;
		default:
			reg = 0xFFFF;
		break;
	}
	return reg; 
}
void writeRegCallBack(uint16_t writeReg ,uint16_t regIndex ) 
{
	switch(regIndex) 
	{
		default:
            reg = 0x0000;
		break;
	}
}
