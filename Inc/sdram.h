//

//

#ifndef SDRAM_H
#define SDRAM_H

#include "main.h"

/* SDRAM配置参数 */
#define SDRAM_MODEREG_BURST_LENGTH_1            ((uint16_t)0x0000)
#define SDRAM_MODEREG_BURST_LENGTH_2            ((uint16_t)0x0001)
#define SDRAM_MODEREG_BURST_LENGTH_4            ((uint16_t)0x0002)
#define SDRAM_MODEREG_BURST_LENGTH_8            ((uint16_t)0x0003)
#define SDRAM_MODEREG_BURST_PAGE                ((uint16_t)0x0007)

#define SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL     ((uint16_t)0x0000)
#define SDRAM_MODEREG_BURST_TYPE_INTERLEAVED    ((uint16_t)0x0008)

#define SDRAM_MODEREG_CAS_LATENCY_2             ((uint16_t)0x0020)
#define SDRAM_MODEREG_CAS_LATENCY_3             ((uint16_t)0x0030)

#define SDRAM_MODEREG_BURSTREAD_BURSTWRITE      ((uint16_t)0x0000)
#define SDRAM_MODEREG_BURSTREAD_SINGLEWRITE     ((uint16_t)0x0200)

uint8_t sdram_init(void);

#endif //SDRAM_H
