//

//

#ifndef ES8388_H
#define ES8388_H

#include "main.h"
#include "ff.h"

#define DEV_ADDR_LEFT_ALIGN 0x20

void ES8388_Write_Byte(uint8_t addr, uint8_t dat);
void ES8388_Init(void);
void es8388_sai_cfg(uint8_t fmt, uint8_t len);
void es8388_hpvol_set(uint8_t volume);
void es8388_spkvol_set(uint8_t volume);
void es8388_3d_set(uint8_t depth);
void es8388_adda_cfg(uint8_t dacen, uint8_t adcen);
void es8388_output_cfg(uint8_t o1en, uint8_t o2en);
void es8388_mic_gain(uint8_t gain);
void es8388_alc_ctrl(uint8_t sel, uint8_t maxgain, uint8_t mingain);
void es8388_input_cfg(uint8_t in);

void ES8388_TxRxInit(void);

void ES8388_DisplayInit(void);

void ES8388_RecordInit(void);

#endif //ES8388_H
