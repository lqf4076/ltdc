//

//

#ifndef AT24C02_H
#define AT24C02_H

#include "main.h"

// void AT24C02_Write(uint8_t num, uint8_t addr, uint8_t *data);
// void AT24C02_Read(uint8_t num, uint8_t addr, uint8_t *data);

void AT24C02_Write_Byte(uint8_t addr, uint8_t dat);
uint8_t AT24C02_Read_Byte(uint8_t addr);

#endif //AT24C02_H
