//

//

#ifndef ST480MC_H
#define ST480MC_H

#include "main.h"

#define ST480MC_ADDRESS             0x18
#define RST_CMD                     0xF0
#define START_SINGLE_MEASURE_CMD    0x3E
#define READ_ZYX_MEASURE_CMD        0x4E

typedef struct {
    int16_t x_rate;
    int16_t y_rate;
    int16_t z_rate;
    int16_t x_offset;
    int16_t y_offset;
    int16_t z_offset;
    uint8_t Calibration_Flag;
    uint16_t NorthAngle;
} ST480MC;

extern ST480MC ST480MC_data;

int8_t ST480MC_Read_NByte(uint8_t cmd, uint8_t *buf, uint8_t num);
int8_t ST480MC_Init(void);
int8_t ST480MC_MeasureStart(void);
int8_t ST480MC_Read(void);
void ST480MC_Calibration(void);
void ST480MC_GetNorthAngle(void);

#endif //ST480MC_H
