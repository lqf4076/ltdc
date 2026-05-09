//

//
#include "ST480MC.h"
#include "delay.h"
#include "iic.h"
#include "math.h"

ST480MC ST480MC_data;

// 磁力计

// 使用硬件IIC：所有函数第一次大概率读不出数据，未知问题，采用死等

int8_t ST480MC_Read_NByte(uint8_t cmd, uint8_t *buf, uint8_t num) {
    uint8_t dat;

    IIC_Select(2);
    IIC_Start();
    if(IIC_Write_Byte(ST480MC_ADDRESS) < 0) {
        IIC_Stop();
        return -1;
    }
    if(IIC_Write_Byte(cmd) < 0) {
        IIC_Stop();
        return -1;
    }

    IIC_Start();
    if(IIC_Write_Byte(ST480MC_ADDRESS | 0x01) < 0) {
        IIC_Stop();
        return -1;
    }

    for(uint8_t i = 0; i < num; i++) {
        if(i != num - 1)
            buf[i] = IIC_Read_Byte(1);
        else
            buf[i] = IIC_Read_Byte(0);
    }

    IIC_Stop();
    return 0;
}

int8_t ST480MC_Init(void) {
    uint8_t cmd = RST_CMD;
    uint8_t status;
    uint8_t k = 0;

    while(k++ < 20) {
        if(ST480MC_Read_NByte(RST_CMD, &status, 1) == 0)
            break;
    }

    if(k >= 20)
        return -1;

    delay_ms(20);
    return 0;

    // uint8_t cmd = RST_CMD;
    // uint8_t k = 0;
    //
    // while(k++ < 20) {
    //     if(HAL_I2C_Master_Transmit(&hi2c2, ST480MC_ADDRESS, &cmd, 1, 100) != HAL_OK) {
    //         continue;
    //     }
    //     break;
    // }
    //
    // if(k >= 20)
    //     return 0;
    //
    // delay_ms(20);
    // return 1;
}

int8_t ST480MC_MeasureStart(void) {
    uint8_t cmd = START_SINGLE_MEASURE_CMD;
    uint8_t status;
    uint8_t k = 0;

    while(k++ < 10) {
        if(ST480MC_Read_NByte(START_SINGLE_MEASURE_CMD, &status, 1) == 0)
            break;
    }

    if(k >= 10)
        return -1;

    if(status & 0x10)
        return -1;

    return 0;

    // uint8_t cmd = START_SINGLE_MEASURE_CMD;
    // uint8_t k = 0;
    //
    // while(k++ < 10) {
    //     if(HAL_I2C_Master_Transmit(&hi2c2, ST480MC_ADDRESS, &cmd, 1, 100) != HAL_OK) {
    //         continue;
    //     }
    //     break;
    // }
    //
    // if(k >= 10)
    //     return 0;
    //
    // return 1;
}

// 15ms Interval After Start
int8_t ST480MC_Read(void) {
    uint8_t data[7];
    uint8_t k = 0;

    while(k++ < 10) {
        if(ST480MC_Read_NByte(READ_ZYX_MEASURE_CMD, data, 7) == 0)
            break;
    }

    if(k >= 10)
        return -1;

    if(!(data[0] & 0x10)) {
        ST480MC_data.x_rate = (int16_t)((data[1] << 8) | data[2]);
        ST480MC_data.y_rate = (int16_t)((data[3] << 8) | data[4]);
        ST480MC_data.z_rate = (int16_t)((data[5] << 8) | data[6]);
    }
    if(ST480MC_data.Calibration_Flag) {
        ST480MC_data.x_rate -= ST480MC_data.x_offset;
        ST480MC_data.y_rate -= ST480MC_data.y_offset;
        ST480MC_data.z_rate -= ST480MC_data.z_offset;
    }
    return 0;

    // uint8_t data[7];
    // uint8_t k = 0;
    //
    // while(k++ < 10) {
    //     if(HAL_I2C_Mem_Read(&hi2c2, ST480MC_ADDRESS, READ_ZYX_MEASURE_CMD, I2C_MEMADD_SIZE_8BIT, data, 7, 700)) {
    //         continue;
    //     }
    //     break;
    // }
    //
    // if(k >= 10)
    //     return 0;
    //
    // if(!(data[0] & 0x10)) {
    //     ST480MC_data.x_rate = (int16_t)((data[1] << 8) | data[2]);
    //     ST480MC_data.y_rate = (int16_t)((data[3] << 8) | data[4]);
    //     ST480MC_data.z_rate = (int16_t)((data[5] << 8) | data[6]);
    // }
    // if(ST480MC_data.Calibration_Flag) {
    //     ST480MC_data.x_rate -= ST480MC_data.x_offset;
    //     ST480MC_data.y_rate -= ST480MC_data.y_offset;
    //     ST480MC_data.z_rate -= ST480MC_data.z_offset;
    // }
    // return 1;
}

// 8s 内匀速旋转至少一周
void ST480MC_Calibration(void) {
    ST480MC_data.Calibration_Flag = 0;
    ST480MC_MeasureStart();
    delay_ms(20);

    int16_t x_max = ST480MC_data.x_rate;
    int16_t x_min = ST480MC_data.x_rate;
    int16_t y_max = ST480MC_data.y_rate;
    int16_t y_min = ST480MC_data.y_rate;
    int16_t z_max = ST480MC_data.z_rate;
    int16_t z_min = ST480MC_data.z_rate;

    for(uint16_t i = 0; i < 400; i++) {
        ST480MC_Read();
        if(ST480MC_data.x_rate > x_max) {
            x_max = ST480MC_data.x_rate;
        }
        else if(ST480MC_data.x_rate < x_min) {
            x_min = ST480MC_data.x_rate;
        }

        if(ST480MC_data.y_rate > y_max) {
            y_max = ST480MC_data.y_rate;
        }
        else if(ST480MC_data.y_rate < y_min) {
            y_min = ST480MC_data.y_rate;
        }

        if(ST480MC_data.z_rate > z_max) {
            z_max = ST480MC_data.z_rate;
        }
        else if(ST480MC_data.z_rate < z_min) {
            z_min = ST480MC_data.z_rate;
        }
        ST480MC_MeasureStart();
        delay_ms(20);
    }

    ST480MC_data.x_offset = (int16_t)((x_max + x_min) / 2);
    ST480MC_data.y_offset = (int16_t)((y_max + y_min) / 2);
    ST480MC_data.z_offset = (int16_t)((z_max + z_min) / 2);
    ST480MC_data.Calibration_Flag = 1;
}

// NorthAngle: 0~360
void ST480MC_GetNorthAngle(void) {
    if(ST480MC_data.y_rate < 0)
        ST480MC_data.NorthAngle = (uint16_t)(-atan2(ST480MC_data.y_rate, ST480MC_data.x_rate) / M_PI * 180.0f);
    else
        ST480MC_data.NorthAngle = (uint16_t)(360 - atan2(ST480MC_data.y_rate, ST480MC_data.x_rate) / M_PI * 180.0f);
}