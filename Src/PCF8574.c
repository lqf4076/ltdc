//

//
#include "PCF8574.h"
#include "delay.h"
#include "iic.h"

static uint8_t data;
uint8_t Bit_ChangeNum = 0;

// 扩展 IO 模块

void PCF8574_Write_Byte(uint8_t dat) {
    IIC_Select(2);
    IIC_Start();
    if(IIC_Write_Byte(0X40) < 0){
        IIC_Stop();
        return;
    }
    if(IIC_Write_Byte(dat) < 0){
        IIC_Stop();
        return;
    }
    IIC_Stop();
    delay_ms(10);
}

uint8_t PCF8574_Read_Byte(void) {
    uint8_t dat;

    IIC_Select(2);
    IIC_Start();
    if(IIC_Write_Byte(0X41) < 0){
        IIC_Stop();
        return 0;
    }

    dat = IIC_Read_Byte(0);

    IIC_Stop();

    return dat;
}

void PCF8574_SetBit(uint8_t bit_num, uint8_t value) {
    data = PCF8574_Read_Byte();

    value ? (data |= 1 << bit_num) : (data &= ~(1 << bit_num));

    PCF8574_Write_Byte(data);

    // uint8_t temp;
    //
    // if(HAL_I2C_Master_Receive(&hi2c2, 0x40, &data, 1, 100) != HAL_OK) {
    //     return 0;
    // }
    // temp = data;
    // value ? (temp |= 1 << bit_num) : (temp &= ~(1 << bit_num));
    // if(HAL_I2C_Master_Transmit(&hi2c2, 0x40, &temp, 1, 100) != HAL_OK) {
    //     return 0;
    // }
    // data = temp;
    // return 1;
}

uint8_t PCF8574_ReadBit(uint8_t bit_num) {
    data = PCF8574_Read_Byte();

    if(data & (1 << bit_num))
        return 1;

    return 0;
}

// 0xXY X -> bit_num; Y -> value
uint8_t PCF8574_ReadChangeBit(void) {
    uint8_t temp;
    uint8_t bit_value = 0;

    temp = PCF8574_Read_Byte();

    for(uint8_t i = 0; i < 8; i++) {
        if((temp & (1 << i)) != (data & (1 << i))) {
            bit_value |= (i << 4);
            if(temp & (1 << i))
                bit_value++;
        }
    }
    data = temp;
    return bit_value;
}
