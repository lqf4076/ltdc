//

//
#include "AP3216C.h"
#include "delay.h"
#include "iic.h"

AP3216C AP3216C_data;

// 光环境传感器

void AP3216C_Write_Byte(uint8_t addr, uint8_t dat) {
    IIC_Select(2);
    IIC_Start();
    if(IIC_Write_Byte(0X3C) < 0) {
        IIC_Stop();
        return;
    }
    if(IIC_Write_Byte(addr) < 0) {
        IIC_Stop();
        return;
    }
    if(IIC_Write_Byte(dat) < 0) {
        IIC_Stop();
        return;
    }
    IIC_Stop();
}

uint8_t AP3216C_Read_Byte(uint8_t addr) {
    uint8_t dat;

    IIC_Select(2);
    IIC_Start();
    if(IIC_Write_Byte(0X3C) < 0) {
        IIC_Stop();
        return 0;
    }
    if(IIC_Write_Byte(addr) < 0) {
        IIC_Stop();
        return 0;
    }

    IIC_Start();
    if(IIC_Write_Byte(0X3D) < 0) {
        IIC_Stop();
        return 0;
    }

    dat = IIC_Read_Byte(0);

    IIC_Stop();
    return dat;
}

uint8_t AP3216C_init(void) {
    AP3216C_Write_Byte(0x00, 0X04);

    delay_ms(20);

    AP3216C_Write_Byte(0x00, 0X03);

    return 1;

    // uint8_t data = 0x04;
    //
    // if(HAL_I2C_Mem_Write(&hi2c2, 0x3C, 0x00, I2C_MEMADD_SIZE_8BIT, &data, 1, 100) != HAL_OK) {
    //     return 0;
    // }
    // delay_ms(20);
    //
    // data = 0x03;
    // if(HAL_I2C_Mem_Write(&hi2c2, 0x3C, 0x00, I2C_MEMADD_SIZE_8BIT, &data, 1, 100) != HAL_OK) {
    //     return 0;
    // }
    //
    // return 1;

}

uint8_t AP3216C_Read(void) {
    uint8_t data[6];

    for(uint8_t i = 0; i < 6; i++) {
        data[i] = AP3216C_Read_Byte(0X0A + i);
    }

    if(!(data[0] & 0x80)) {
        AP3216C_data.IR = (data[1] << 2) | (data[0] & 0x03);
    }
    AP3216C_data.ALS = (data[3] << 8) | data[2];
    if(!(data[4] & 0x40) && !(data[5] & 0x40)) {
        AP3216C_data.PS = ((data[5] & 0x3F) << 4) | (data[4] & 0x0F);
        AP3216C_data.leaving = data[4] & 0x80 ? 1 : 0;
    }

    return 1;

    // uint8_t data[6];
    //
    // if(HAL_I2C_Mem_Read(&hi2c2, 0x3C, 0x0A, I2C_MEMADD_SIZE_8BIT, &data[0], 1, 100)) {
    //     return 0;
    // }
    // if(HAL_I2C_Mem_Read(&hi2c2, 0x3C, 0x0B, I2C_MEMADD_SIZE_8BIT, &data[1], 1, 100)) {
    //     return 0;
    // }
    // if(HAL_I2C_Mem_Read(&hi2c2, 0x3C, 0x0C, I2C_MEMADD_SIZE_8BIT, &data[2], 1, 100)) {
    //     return 0;
    // }
    // if(HAL_I2C_Mem_Read(&hi2c2, 0x3C, 0x0D, I2C_MEMADD_SIZE_8BIT, &data[3], 1, 100)) {
    //     return 0;
    // }
    // if(HAL_I2C_Mem_Read(&hi2c2, 0x3C, 0x0E, I2C_MEMADD_SIZE_8BIT, &data[4], 1, 100)) {
    //     return 0;
    // }
    // if(HAL_I2C_Mem_Read(&hi2c2, 0x3C, 0x0F, I2C_MEMADD_SIZE_8BIT, &data[5], 1, 100)) {
    //     return 0;
    // }
    //
    // if(!(data[0] & 0x80)) {
    //     AP3216C_data.IR = (data[1] << 2) | (data[0] & 0x03);
    // }
    // AP3216C_data.ALS = (data[3] << 8) | data[2];
    // if(!(data[4] & 0x40) && !(data[5] & 0x40)) {
    //     AP3216C_data.PS = ((data[5] & 0x3F) << 4) | (data[4] & 0x0F);
    //     AP3216C_data.leaving = data[4] & 0x80 ? 1 : 0;
    // }
    //
    // return 1;
}