//

//

#ifndef PCF8574_H
#define PCF8574_H

#include "main.h"

extern uint8_t Bit_ChangeNum;

void PCF8574_Write_Byte(uint8_t dat);
uint8_t PCF8574_Read_Byte(void);
void PCF8574_SetBit(uint8_t bit_num, uint8_t value);
uint8_t PCF8574_ReadBit(uint8_t bit_num);
uint8_t PCF8574_ReadChangeBit(void);

#endif //PCF8574_H
