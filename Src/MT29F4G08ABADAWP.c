//

//
#include "MT29F4G08ABADAWP.h"
#include "delay.h"
#include "stdio.h"
#include "gpio.h"
/*********** NANDFLASH开启NWAIT会导致跑飞，使用HAL库nand函数读写数据时ERROR_HANDLER，未知原因 ***********/
uint8_t MT29F4_Ready = 0;

uint8_t MT29F4_GetStatusReg(void) {
    MT29F4_CMD = MT29F4_GETSTATUS_CMD;
    delay_2_0833ns(TWHR_DELAY_CYCLES);
    return MT29F4_DATA;
}

uint8_t MT29F4_IsReady(void) {
    uint8_t status = MT29F4_GetStatusReg();

    if(status & 0x40)
        return 1;

    return 0;
}

void MT29F4_WaitReady(void) {
    while(!MT29F4_Ready)     // 检测NWAIT上升沿是否到来，不检测电平，防止从机拉低NWAIT过快导致卡死，NWAIT必须要有上拉
        ;
    MT29F4_Ready = 0;
}

void MT29F4_Init(void) {
    uint8_t data[5] = {0};
    uint32_t id;

    MT29F4_CMD = MT29F4_RESET_CMD;
    MT29F4_WaitReady();
    uint8_t status = MT29F4_GetStatusReg();

    // MT29F4_CMD = MT29F4_SET_MODE_CMD;
    // MT29F4_ADDR = MT29F4_SET_MODE_ADDR;
    // delay_2_0833ns(TADL_DELAY_CYCLES);
    // MT29F4_DATA = 4;                    // mode 4 不设置也能跑
    // MT29F4_DATA = 0;
    // MT29F4_DATA = 0;
    // MT29F4_DATA = 0;
    // MT29F4_WaitReady();

    MT29F4_CMD = MT29F4_GETID_CMD;
    MT29F4_ADDR = MT29F4_GETID_ADDR;
    delay_2_0833ns(TWHR_DELAY_CYCLES);

    data[0] = MT29F4_DATA;
    data[1] = MT29F4_DATA;
    data[2] = MT29F4_DATA;
    data[3] = MT29F4_DATA;
    data[4] = MT29F4_DATA;

    id = (data[1] << 24) | (data[2] << 16) | (data[3] << 8) | data[4];
    printf("ID: 0x%08X Status:0x%02X\r\n", id, status);
    delay_ms(100);
}

uint8_t MT29F4_ReadPage(WR_Addr wr_addr, uint8_t *data, uint16_t num) {
    if(wr_addr.block_n >= MT29F4_BLOCK_NUM || wr_addr.page_n >= MT29F4_PAGE_PER_BLOCK || wr_addr.column_n >= MT29F4_PAGE_SIZE) {
        return 0;
    }

    MT29F4_CMD = MT29F4_READ_CMD1;

    MT29F4_ADDR = (uint8_t)(wr_addr.column_n);
    MT29F4_ADDR = (uint8_t)(wr_addr.column_n >> 8);
    MT29F4_ADDR = (uint8_t)(wr_addr.page_n | (wr_addr.block_n << 6));
    MT29F4_ADDR = (uint8_t)(wr_addr.block_n >> 2);
    MT29F4_ADDR = (uint8_t)(wr_addr.block_n >> 10);

    MT29F4_CMD = MT29F4_READ_CMD2;
    MT29F4_WaitReady();
    delay_2_0833ns(TRR_DELAY_CYCLES);
    for(uint16_t i = 0; i < num; i++) {
        data[i] = MT29F4_DATA;
    }

    return 1;
}

uint8_t MT29F4_WritePage(WR_Addr wr_addr, uint8_t *data, uint16_t num) {
    if(wr_addr.block_n >= MT29F4_BLOCK_NUM || wr_addr.page_n >= MT29F4_PAGE_PER_BLOCK || wr_addr.column_n >= (MT29F4_PAGE_SIZE + MT29F4_PAGE_SPARE)) {
        return 0;
    }

    MT29F4_CMD = MT29F4_WRITE_CMD1;

    MT29F4_ADDR = (uint8_t)(wr_addr.column_n);
    MT29F4_ADDR = (uint8_t)(wr_addr.column_n >> 8);
    MT29F4_ADDR = (uint8_t)(wr_addr.page_n | (wr_addr.block_n << 6));
    MT29F4_ADDR = (uint8_t)(wr_addr.block_n >> 2);
    MT29F4_ADDR = (uint8_t)(wr_addr.block_n >> 10);


    delay_2_0833ns(TADL_DELAY_CYCLES);
    for(uint16_t i = 0; i < num; i++) {
        MT29F4_DATA = data[i];
    }
    MT29F4_CMD = MT29F4_WRITE_CMD2;
    MT29F4_WaitReady();
    return 1;
}

// 需要在同一个 plane，移动的是整块数据，位置一一对应，不会改变，另外可覆盖写入(即从addr_des位置开始覆盖写入)num个data
uint8_t MT29F4_MoveData(WR_Addr addr_ori, WR_Addr addr_des, uint8_t *data, uint16_t num) {
    if(addr_ori.block_n >= MT29F4_BLOCK_NUM || addr_ori.page_n >= MT29F4_PAGE_PER_BLOCK || addr_ori.column_n >= (MT29F4_PAGE_SIZE + MT29F4_PAGE_SPARE)) {
        return 0;
    }
    if(addr_des.block_n >= MT29F4_BLOCK_NUM || addr_des.page_n >= MT29F4_PAGE_PER_BLOCK || addr_des.column_n >= (MT29F4_PAGE_SIZE + MT29F4_PAGE_SPARE)) {
        return 0;
    }
    if((addr_ori.block_n % 2) != (addr_des.block_n % 2)) {  // 保证是同一个plane
        return 0;
    }

    MT29F4_CMD = MT29F4_MOVE_READ_CMD1;

    MT29F4_ADDR = (uint8_t)(addr_ori.column_n);
    MT29F4_ADDR = (uint8_t)(addr_ori.column_n >> 8);
    MT29F4_ADDR = (uint8_t)(addr_ori.page_n | (addr_ori.block_n << 6));
    MT29F4_ADDR = (uint8_t)(addr_ori.block_n >> 2);
    MT29F4_ADDR = (uint8_t)(addr_ori.block_n >> 10);

    MT29F4_CMD = MT29F4_MOVE_READ_CMD2;
    MT29F4_WaitReady();

    MT29F4_CMD = MT29F4_MOVE_WRITE_CMD1;

    MT29F4_ADDR = (uint8_t)(addr_des.column_n);
    MT29F4_ADDR = (uint8_t)(addr_des.column_n >> 8);
    MT29F4_ADDR = (uint8_t)(addr_des.page_n | (addr_ori.block_n << 6));
    MT29F4_ADDR = (uint8_t)(addr_des.block_n >> 2);
    MT29F4_ADDR = (uint8_t)(addr_des.block_n >> 10);

    if(num > 0) {
        delay_2_0833ns(TADL_DELAY_CYCLES);
        for(uint16_t i = 0; i < num; i++) {
            MT29F4_DATA = data[i];
        }
    }
    MT29F4_CMD = MT29F4_MOVE_WRITE_CMD2;
    MT29F4_WaitReady();

    return 1;
}

uint8_t MT29F4_EraseBlock(uint16_t block_n) {
    if(block_n >= MT29F4_BLOCK_NUM) {
        return 0;
    }

    MT29F4_CMD = MT29F4_ERASE_CMD1;

    MT29F4_ADDR = (uint8_t)(block_n << 6);
    MT29F4_ADDR = (uint8_t)(block_n >> 2);
    MT29F4_ADDR = (uint8_t)(block_n >> 10);

    MT29F4_CMD = MT29F4_ERASE_CMD2;

    MT29F4_WaitReady();
    return 1;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if(GPIO_Pin == NANDFLASH_NWAIT_Pin) {
        MT29F4_Ready = 1;       // 利用上升沿检测NWAIT线
    }
}