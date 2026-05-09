//

//

#ifndef AP3216C_H
#define AP3216C_H

#include "main.h"

typedef struct {
    uint16_t ALS;       // 光强度
    uint16_t PS;        // 接近距离
    uint16_t IR;        // 红外线强度
    uint8_t leaving;    // 是否在远离
} AP3216C;

extern AP3216C AP3216C_data;

void AP3216C_Write_Byte(uint8_t addr, uint8_t dat);
uint8_t AP3216C_Read_Byte(uint8_t addr);
uint8_t AP3216C_init(void);
uint8_t AP3216C_Read(void);

#endif //AP3216C_H
