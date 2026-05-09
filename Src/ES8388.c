//

//
#include "ES8388.h"

#include "iic.h"
#include "delay.h"

void ES8388_Write_Byte(uint8_t addr, uint8_t dat) {
    IIC_Select(2);
    IIC_Start();
    if(IIC_Write_Byte(DEV_ADDR_LEFT_ALIGN) < 0) {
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

/**
 * @brief       ES8388初始化
 * @param       无
 * @retval      0,初始化正常
 *              其他,错误代码
 */
void ES8388_Init(void)
{
    uint8_t reg_data[][2] = {
        {0x00, 0x80},
        {0x00, 0x00},
        {0x01, 0x58},
        {0x01, 0x50},
        {0x02, 0xF3},
        {0x02, 0xF0},
        {0x03, 0x09},   /* 麦克风偏置电源关闭 */
        {0x00, 0x06},   /* 使能参考 500K驱动使能 */
        {0x04, 0x00},   /* DAC电源管理，不打开任何通道 */
        {0x08, 0x00},   /* MCLK不分频 */
        {0x2B, 0x80},   /* DAC控制	DACLRC与ADCLRC相同 */
        {0x09, 0x88},   /* ADC L/R PGA增益配置为+24dB */
        {0x0C, 0x4C},   /* ADC 数据选择为left data = left ADC, right data = left ADC  音频数据为16bit */
        {0x0D, 0x02},   /* ADC配置 MCLK/采样率=256 */
        {0x10, 0x00},   /* ADC数字音量控制将信号衰减 L  设置为最小 */
        {0x11, 0x00},   /* ADC数字音量控制将信号衰减 R  设置为最小 */
        {0x17, 0x18},   /* DAC 音频数据为16bit */
        {0x18, 0x02},   /* DAC 配置 MCLK/采样率=256 */
        {0x1A, 0x00},   /* DAC数字音量控制将信号衰减 L  设置为最小 */
        {0x1B, 0x00},   /* DAC数字音量控制将信号衰减 R  设置为最小 */
        {0x27, 0xB8},   /* L混频器 */
        {0x2A, 0xB8},   /* R混频器 */
    };

    for(uint8_t i = 0; i < 2; i++) {
        // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, reg_data[i][0], 1, &reg_data[i][1], 1, 100);
        ES8388_Write_Byte(reg_data[i][0], reg_data[i][1]);
    }
    delay_ms(100);                  /* 等待复位 */

    for(uint8_t i = 2; i < sizeof(reg_data) / sizeof(reg_data[0]); i++) {
        // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, reg_data[i][0], 1, &reg_data[i][1], 1, 100);
        ES8388_Write_Byte(reg_data[i][0], reg_data[i][1]);
    }
    delay_ms(100);
}

/**
 * @brief       设置ES8388工作模式
 * @param       fmt : 工作模式
 *    @arg      0, 飞利浦标准I2S;
 *    @arg      1, MSB(左对齐);
 *    @arg      2, LSB(右对齐);
 *    @arg      3, PCM/DSP
 * @param       len : 数据长度
 *    @arg      0, 24bit
 *    @arg      1, 20bit
 *    @arg      2, 18bit
 *    @arg      3, 16bit
 *    @arg      4, 32bit
 * @retval      无
 */
void es8388_sai_cfg(uint8_t fmt, uint8_t len)
{
    fmt &= 0x03;
    len &= 0x07;                                    /* 限定范围 */
    uint8_t data = (fmt << 1) | (len << 3);

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x17, 1, &data, 1, 100); /* R23,ES8388工作模式设置 */
    ES8388_Write_Byte(0x17, data);
}

/**
 * @brief       设置耳机音量
 * @param       voluem : 音量大小(0 ~ 33)
 * @retval      无
 */
void es8388_hpvol_set(uint8_t volume)
{
    if (volume > 33)
    {
        volume = 33;
    }

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x2E, 1, &volume, 1, 100);
    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x2F, 1, &volume, 1, 100);
    ES8388_Write_Byte(0x2E, volume);
    ES8388_Write_Byte(0x2F, volume);
}

/**
 * @brief       设置喇叭音量
 * @param       volume : 音量大小(0 ~ 33)
 * @retval      无
 */
void es8388_spkvol_set(uint8_t volume)
{
    if (volume > 33)
    {
        volume = 33;
    }

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x30, 1, &volume, 1, 100);
    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x31, 1, &volume, 1, 100);
    ES8388_Write_Byte(0x30, volume);
    ES8388_Write_Byte(0x31, volume);
}

/**
 * @brief       设置3D环绕声
 * @param       depth : 0 ~ 7(3D强度,0关闭,7最强)
 * @retval      无
 */
void es8388_3d_set(uint8_t depth)
{
    depth = (depth & 0x7) << 2;                           /* 限定范围 */

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x1D, 1, &depth, 1, 100);
    ES8388_Write_Byte(0x1D, depth);
}

/**
 * @brief       ES8388 DAC/ADC配置
 * @param       dacen : dac使能(1)/关闭(0)
 * @param       adcen : adc使能(1)/关闭(0)
 * @retval      无
 */
void es8388_adda_cfg(uint8_t dacen, uint8_t adcen)
{
    uint8_t tempreg = 0;

    tempreg |= ((!dacen) << 0);
    tempreg |= ((!adcen) << 1);
    tempreg |= ((!dacen) << 2);
    tempreg |= ((!adcen) << 3);

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x02, 1, &tempreg, 1, 100);
    ES8388_Write_Byte(0x02, tempreg);
}

/**
 * @brief       ES8388 DAC输出通道配置
 * @param       o1en : 通道1使能(1)/禁止(0)
 * @param       o2en : 通道2使能(1)/禁止(0)
 * @retval      无
 */
void es8388_output_cfg(uint8_t o1en, uint8_t o2en)
{
    uint8_t tempreg = 0;
    tempreg |= o1en * (3 << 4);
    tempreg |= o2en * (3 << 2);

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x04, 1, &tempreg, 1, 100);
    ES8388_Write_Byte(0x04, tempreg);
}

/**
 * @brief       ES8388 MIC增益设置(MIC PGA增益)
 * @param       gain : 0~8, 对应0~24dB  3dB/Step
 * @retval      无
 */
void es8388_mic_gain(uint8_t gain)
{
    gain &= 0x0F;
    gain |= gain << 4;

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x09, 1, &gain, 1, 100);
    ES8388_Write_Byte(0x09, gain);
}

/**
 * @brief       ES8388 ALC设置
 * @param       sel
 *   @arg       0,关闭ALC
 *   @arg       1,右通道ALC
 *   @arg       2,左通道ALC
 *   @arg       3,立体声ALC
 * @param       maxgain : 0~7,对应-6.5~+35.5dB
 * @param       mingain : 0~7,对应-12~+30dB 6dB/STEP
 * @retval      无
 */
void es8388_alc_ctrl(uint8_t sel, uint8_t maxgain, uint8_t mingain)
{
    uint8_t tempreg = 0;

    tempreg = sel << 6;
    tempreg |= (maxgain & 0x07) << 3;
    tempreg |= mingain & 0x07;

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x12, 1, &tempreg, 1, 100);
    ES8388_Write_Byte(0x12, tempreg);
}

/**
 * @brief       ES8388 ADC输出通道配置
 * @param       in : 输入通道
 *    @arg      0, 通道1输入
 *    @arg      1, 通道2输入
 * @retval      无
 */
void es8388_input_cfg(uint8_t in)
{
    uint8_t data = (5 * in) << 4;

    // HAL_I2C_Mem_Write(&hi2c2, DEV_ADDR_LEFT_ALIGN, 0x0A, 1, &data, 1, 100);
    ES8388_Write_Byte(0x0A, data);
}

void ES8388_DisplayInit(void) {
    es8388_adda_cfg(1, 0);                    /* 开启DAC关闭ADC */
    es8388_output_cfg(1, 0);                  /* DAC选择通道输出 */
    es8388_sai_cfg(0, 3);                       /* 飞利浦标准,16位数据长度 */
    es8388_hpvol_set(25);                     /* 设置耳机音量 */
    es8388_spkvol_set(25);                    /* 设置喇叭音量 */
}

void ES8388_RecordInit(void) {
    es8388_adda_cfg(0, 1);          /* 开启ADC */
    es8388_input_cfg(0);            /* 开启输入通道(通道1,MIC所在通道) */
    es8388_mic_gain(8);             /* MIC增益设置为最大 */
    es8388_alc_ctrl(3, 4, 4);       /* 开启立体声ALC控制,以提高录音音量 */
    es8388_output_cfg(0, 0);        /* 关闭通道1和2的输出 */
    es8388_spkvol_set(0);           /* 关闭喇叭. */
    es8388_sai_cfg(0, 3);           /* 飞利浦标准,16位数据长度 */
}

// 如果想要调节寄存器配置，需要将SAI断掉配置完再重新开启
void ES8388_TxRxInit(void) {
    es8388_adda_cfg(1, 1);                    /* 开启DAC、ADC */
    es8388_output_cfg(1, 0);                  /* DAC选择通道输出 */
    es8388_sai_cfg(0, 3);                       /* 飞利浦标准,16位数据长度 */
    es8388_hpvol_set(16);                     /* 设置耳机音量 */
    es8388_spkvol_set(25);                    /* 设置喇叭音量 */
    es8388_input_cfg(0);            /* 开启输入通道(通道1,MIC所在通道) */
    es8388_mic_gain(8);             /* MIC增益设置为最大 */
    es8388_alc_ctrl(3, 4, 4);       /* 开启立体声ALC控制,以提高录音音量 */
}
