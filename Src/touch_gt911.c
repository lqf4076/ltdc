//

//
#include "touch_gt911.h"

#include <stdio.h>

#include "delay.h"
#include "iic.h"
#include "rgb_lcd.h"

void GT911_Write_Byte(uint16_t reg, uint8_t dat) {
    IIC_Select(0);
    IIC_Start();
    if(IIC_Write_Byte(GT9XXX_CMD_WR) < 0) {
        IIC_Stop();
        return;
    }
    if(IIC_Write_Byte(reg >> 8) < 0) {
        IIC_Stop();
        return;
    }
    if(IIC_Write_Byte(reg & 0xFF) < 0) {
        IIC_Stop();
        return;
    }
    if(IIC_Write_Byte(dat) < 0) {
        IIC_Stop();
        return;
    }
    IIC_Stop();
}

int8_t GT911_Read_NBytes(uint16_t reg, uint8_t *buf, uint8_t len) {
    IIC_Select(0);
    IIC_Start();
    if(IIC_Write_Byte(GT9XXX_CMD_WR) < 0) {
        IIC_Stop();
        return -1;
    }
    if(IIC_Write_Byte(reg >> 8) < 0) {
        IIC_Stop();
        return -1;
    }
    if(IIC_Write_Byte(reg & 0xFF) < 0) {
        IIC_Stop();
        return -1;
    }

    IIC_Start();
    if(IIC_Write_Byte(GT9XXX_CMD_RD) < 0){
        IIC_Stop();
        return -1;
    }

    for(uint8_t i = 0; i < len; i++) {
        if(i != len - 1)
            buf[i] = IIC_Read_Byte(1);
        else
            buf[i] = IIC_Read_Byte(0);
    }

    IIC_Stop();

    return 0;
}

int8_t GT911_TouchInit(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    uint8_t id[4] = {0};

    // CubeMX 初始化了，此处不重新初始化
    // // INT 脚需要输出满足时序要求
    // GPIO_InitStruct.Pin = TOUCH_INT_Pin;
    // GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_InitStruct.Pull = GPIO_NOPULL;
    // GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    // HAL_GPIO_Init(TOUCH_INT_GPIO_Port, &GPIO_InitStruct);

    // 复位特定的时序，配置为第一种IIC地址即 0x14
    HAL_GPIO_WritePin(TOUCH_RST_GPIO_Port, TOUCH_RST_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(TOUCH_INT_GPIO_Port, TOUCH_INT_Pin, GPIO_PIN_SET);
    delay_us(200);
    HAL_GPIO_WritePin(TOUCH_RST_GPIO_Port, TOUCH_RST_Pin, GPIO_PIN_SET);
    delay_ms(10);

    // INT 脚必须要转换为悬浮高阻态，但是未使用该引脚的中断
    GPIO_InitStruct.Pin = TOUCH_INT_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(TOUCH_INT_GPIO_Port, &GPIO_InitStruct);

    if(GT911_Read_NBytes(GT9XXX_PID_REG, id, 4) < 0)
        return -1;

    if((id[0] == 0 && id[1] == 0 && id[2] == 0 && id[3] == 0) ||
        (id[0] == 0xFF && id[1] == 0xFF && id[2] == 0xFF && id[3] == 0))
        return -1;

    // 软复位
    GT911_Write_Byte(GT9XXX_CTRL_REG, 0x02);
    delay_ms(5);

    // 结束复位
    GT911_Write_Byte(GT9XXX_CTRL_REG, 0);

    return 0;
}

void GT911_Touch_Get_Id(uint8_t *id) {
    GT911_Read_NBytes(GT9XXX_PID_REG, id, 4);
}

void GT911_ClearTouch(void) {        //较长时间后才能完全清除最高位，主要靠触摸点位数判断是否有触摸
    //清除该寄存器最高位才能读取新的触摸点位信息，否则无法读取
    GT911_Write_Byte(GT9XXX_GSTID_REG, 0x00);
}

uint8_t GT911_Get_TouchNum(void) {
    uint8_t sr;

    //最高位为是否有触摸，后四位为几个触摸点位
    if(GT911_Read_NBytes(GT9XXX_GSTID_REG, &sr, 1) < 0)
        return 0;

    if(sr & 0x80) {
        sr &= 0x0F;     // 获取 touch 数量
        if(!sr)         // 防止检测到有按下但是按下数目为 0 的情况（芯片初始复位后会存在该 bug）
            GT911_Write_Byte(GT9XXX_GSTID_REG, 0x00);       // GT911_ClearTouch

        return sr;
    }

    return 0;
}

int8_t GT911_Get_Touch(uint16_t *x, uint16_t *y, uint8_t num) {      //传入两个uint16_t的num变量数组
    uint8_t data[4];
    uint8_t touch_num = GT911_Get_TouchNum();

    if(touch_num) {
        GT911_Write_Byte(GT9XXX_GSTID_REG, 0x00);     // GT911_ClearTouch

        for(uint8_t i = 0; i < num; i++) {
            if(i < touch_num) {
                if(GT911_Read_NBytes(GT9XXX_TP1_REG + 8 * i, data, 4) < 0)
                    return -1;
                x[i] = data[1] << 8 | data[0];
                y[i] = data[3] << 8 | data[2];
            }
            else {
                x[i] = LCD_WIDTH;       // 没有这个触摸点
                y[i] = LCD_HEIGHT;
            }
        }

        return 0;
    }

    for(uint8_t i = 0; i < num; i++) {
        x[i] = LCD_WIDTH;               // 没有这个触摸点
        y[i] = LCD_HEIGHT;
    }

    return -1;
}

