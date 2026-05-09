//

//

#include "iic.h"
#include "delay.h"

static GPIO_TypeDef* SDA_Port = SOFT_IIC2_SDA_GPIO_Port;
static uint16_t SDA_Pin = SOFT_IIC2_SDA_Pin;

static GPIO_TypeDef* SCL_Port = SOFT_IIC2_SCL_GPIO_Port;
static uint16_t SCL_Pin = SOFT_IIC2_SCL_Pin;

void IIC_Select(uint8_t iic_id) {
    switch (iic_id) {
        case 0: {
            SDA_Port = SOFT_IIC0_TOUCH_SDA_GPIO_Port;
            SDA_Pin = SOFT_IIC0_TOUCH_SDA_Pin;
            SCL_Port = SOFT_IIC0_TOUCH_SCL_GPIO_Port;
            SCL_Pin = SOFT_IIC0_TOUCH_SCL_Pin;
            break;
        }
        case 1:
            break;
        case 2: {
            SDA_Port = SOFT_IIC2_SDA_GPIO_Port;
            SDA_Pin = SOFT_IIC2_SDA_Pin;
            SCL_Port = SOFT_IIC2_SCL_GPIO_Port;
            SCL_Pin = SOFT_IIC2_SCL_Pin;
            break;
        }
        default:
            break;
    }
    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_SET);
    delay_us(1);
}

void IIC_Start(void) {
    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_SET);
    delay_us(1);

    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, GPIO_PIN_RESET);
    delay_us(1);
    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_RESET);
    delay_us(2);
}

void IIC_Stop(void) {
    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_RESET);
    delay_us(2);
    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, GPIO_PIN_RESET);
    delay_us(1);
    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_SET);
    delay_us(1);
    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, GPIO_PIN_SET);
    delay_us(1);
}

int8_t IIC_Write_Byte(uint8_t dat) {                 //返回1为有应答，否则为无应答
    uint8_t temp;

    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, GPIO_PIN_RESET);
    delay_us(2);

    for(uint8_t i = 0; i < 8; i++) {
        temp = dat >> 7;
        HAL_GPIO_WritePin(SDA_Port, SDA_Pin, temp);
        delay_us(2);
        HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_SET);
        delay_us(1);
        HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_RESET);
        dat <<= 1;
    }

    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, GPIO_PIN_SET);
    delay_us(2);
    //状态：全高，等待回应
    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_SET);
    delay_us(1);

    if(HAL_GPIO_ReadPin(SDA_Port, SDA_Pin)) {
        IIC_Stop();
        return -1;
    }
    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_RESET);
    delay_us(1);        //必须有，ack一段时间后会消失产生上升沿，使IIC停止，需要在其消失前拉低SCL
    return 0;
}

uint8_t IIC_Read_Byte(uint8_t ack) {                 //1为应答，0为无应答
    uint8_t dat = 0;
    uint8_t temp;

    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, GPIO_PIN_SET);
    delay_us(2);

    for(uint8_t i = 0; i < 8; i++) {
        HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_SET);
        delay_us(1);
        temp = HAL_GPIO_ReadPin(SDA_Port, SDA_Pin);
        dat |= temp << (7-i);
        HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_RESET);
        delay_us(2);
    }

    HAL_GPIO_WritePin(SDA_Port, SDA_Pin, !ack);
    delay_us(1);
    HAL_GPIO_WritePin(SCL_Port, SCL_Pin, GPIO_PIN_SET);
    delay_us(1);

    return dat;
}

