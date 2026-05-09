//

//

#ifndef IIC_H
#define IIC_H
#include "main.h"

void IIC_Select(uint8_t iic_id);
void IIC_Start(void);
void IIC_Stop(void);
int8_t IIC_Write_Byte(uint8_t dat);
uint8_t IIC_Read_Byte(uint8_t ack);

#endif //IIC_H
