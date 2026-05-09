//

//

#ifndef MT29F4G08ABADAWP_H
#define MT29F4G08ABADAWP_H

#include "main.h"

#define MT29F4_PAGE_SIZE        2048
#define MT29F4_PAGE_SPARE       64
#define MT29F4_PAGE_PER_BLOCK   64
#define MT29F4_BLOCK_NUM        4096
#define MT29F4_PAGE_NUM         MT29F4_PAGE_PER_BLOCK * MT29F4_BLOCK_NUM
#define MT29F4_BLOCK_SIZE       MT29F4_PAGE_PER_BLOCK * (MT29F4_PAGE_SIZE + MT29F4_PAGE_SPARE)

#define MT29F4_DATA             *(volatile uint8_t *)0x80000000
#define MT29F4_CMD              *(volatile uint8_t *)(0x80000000 | (1 << 16))
#define MT29F4_ADDR             *(volatile uint8_t *)(0x80000000 | (1 << 17))

#define MT29F4_RESET_CMD        0xFF

#define MT29F4_GETSTATUS_CMD    0x70

#define MT29F4_SET_MODE_CMD     0XEF
#define MT29F4_SET_MODE_ADDR    0x01

#define MT29F4_GETID_CMD        0x90
#define MT29F4_GETID_ADDR       0x00

#define MT29F4_READ_CMD1        0x00
#define MT29F4_READ_CMD2        0x30

#define MT29F4_WRITE_CMD1       0x80
#define MT29F4_WRITE_CMD2       0x10

#define MT29F4_ERASE_CMD1       0x60
#define MT29F4_ERASE_CMD2       0xD0

#define MT29F4_MOVE_READ_CMD1   0x00
#define MT29F4_MOVE_READ_CMD2   0x35

#define MT29F4_MOVE_WRITE_CMD1  0x85
#define MT29F4_MOVE_WRITE_CMD2  0x10

#define TADL_DELAY_CYCLES       34
#define TWHR_DELAY_CYCLES       29
#define TRR_DELAY_CYCLES        10

typedef struct {
    uint16_t block_n;
    uint8_t page_n;
    uint16_t column_n;
} WR_Addr;

uint8_t MT29F4_GetStatusReg(void);
uint8_t MT29F4_IsReady(void);
void MT29F4_WaitReady(void);
void MT29F4_Init(void);
uint8_t MT29F4_WritePage(WR_Addr wr_addr, uint8_t *data, uint16_t num);
uint8_t MT29F4_ReadPage(WR_Addr wr_addr, uint8_t *data, uint16_t num);
uint8_t MT29F4_MoveData(WR_Addr addr_ori, WR_Addr addr_des, uint8_t *data, uint16_t num);
uint8_t MT29F4_EraseBlock(uint16_t block_n);

#endif //MT29F4G08ABADAWP_H
