//

//
#include "W25Q256.h"
#include "delay.h"
#include "quadspi.h"

static QSPI_CommandTypeDef  cmd_config;

/********* 内部容量：512 * 16 * 16 * 256（块 * 扇区 * 页数 * 页容量） **********/
/******************  内部地址：0x000000  ~  0x01FFFFFF  ********************/

uint8_t W25Q256_SendCmd(uint32_t cmd, uint32_t addr, uint8_t dummy_cycles, uint32_t addr_mode, uint32_t data_mode, uint32_t data_num) {
    cmd_config.Instruction          =   cmd;
    cmd_config.Address              =   addr;
    cmd_config.AlternateBytes       =   0;
    cmd_config.AddressSize          =   QSPI_ADDRESS_32_BITS;
    cmd_config.AlternateBytesSize   =   0;
    cmd_config.DummyCycles          =   dummy_cycles;
    cmd_config.InstructionMode      =   QSPI_INSTRUCTION_1_LINE;
    cmd_config.AddressMode          =   addr_mode;
    cmd_config.AlternateByteMode    =   QSPI_ALTERNATE_BYTES_NONE;
    cmd_config.DataMode             =   data_mode;
    cmd_config.NbData               =   data_num;
    cmd_config.DdrMode              =   QSPI_DDR_MODE_DISABLE;
    cmd_config.DdrHoldHalfCycle     =   0;
    cmd_config.SIOOMode             =   QSPI_SIOO_INST_EVERY_CMD;

    if(HAL_QSPI_Command(&hqspi, &cmd_config, 10) != HAL_OK) {
        return 0;
    }
    return 1;
}

uint8_t W25Q256_Reset(void) {
    if(W25Q256_SendCmd(RESET_ENABLE_CMD, 0, 0, QSPI_ADDRESS_NONE, QSPI_DATA_NONE, 0) != 1) {
        return 0;
    }
    if(W25Q256_SendCmd(RESET_DEVICE_CMD, 0, 0, QSPI_ADDRESS_NONE, QSPI_DATA_NONE, 0) != 1) {
        return 0;
    }
    delay_ms(1);
    return 1;
}

uint8_t W25Q256_WriteEnable(void) {
    if(W25Q256_SendCmd(WRITE_ENABLE_CMD, 0, 0, QSPI_ADDRESS_NONE, QSPI_DATA_NONE, 0) != 1) {
        return 0;
    }
    return 1;
}

uint8_t W25Q256_ReadID(uint8_t *id) {
    if(W25Q256_SendCmd(READ_ID_CMD, 0, 0, QSPI_ADDRESS_NONE, QSPI_DATA_1_LINE, 3) != 1) {
        return 0;
    }

    if(HAL_QSPI_Receive(&hqspi, id, 5000) != HAL_OK) {
        return 0;
    }
    return 1;
}

uint8_t W25Q256_ReadReg(uint8_t cmd) {
    uint8_t data;

    if(W25Q256_SendCmd(cmd, 0, 0, QSPI_ADDRESS_NONE, QSPI_DATA_1_LINE, 1) != 1) {
        return 0xFF;
    }

    if(HAL_QSPI_Receive(&hqspi, &data, 10) != HAL_OK) {
        return 0xFF;
    }

    return data;
}

uint8_t W25Q256_WaitFree(void) {
    uint8_t status = W25Q256_ReadReg(READ_REG1_CMD);

    while(status & 0x01) {
        if(status == 0xFF) {
            return 0;
        }
        status = W25Q256_ReadReg(READ_REG1_CMD);
    }
    return 1;
}

uint8_t W25Q256_EraseSector(uint32_t addr) {
    if(W25Q256_WaitFree() != 1) {
        return 0;
    }
    if(W25Q256_WriteEnable() != 1) {
        return 0;
    }
    if(W25Q256_SendCmd(ERASE_SECTOR_CMD, addr, 0, QSPI_ADDRESS_1_LINE, QSPI_DATA_NONE, 0) != 1) {
        return 0;
    }
    return 1;
}

uint8_t W25Q256_EraseBlock(uint32_t addr) {
    if(W25Q256_WaitFree() != 1) {
        return 0;
    }
    if(W25Q256_WriteEnable() != 1) {
        return 0;
    }
    if(W25Q256_SendCmd(ERASE_BLOCK_CMD, addr, 0, QSPI_ADDRESS_1_LINE, QSPI_DATA_NONE, 0) != 1) {
        return 0;
    }
    return 1;
}

uint8_t W25Q256_EraseChip(void) {
    if(W25Q256_WaitFree() != 1) {
        return 0;
    }
    if(W25Q256_WriteEnable() != 1) {
        return 0;
    }
    if(W25Q256_SendCmd(ERASE_CHIP_CMD, 0, 0, QSPI_ADDRESS_NONE, QSPI_DATA_NONE, 0) != 1) {
        return 0;
    }
    return 1;
}

uint8_t W25Q256_Init(void) {
    W25Q256_SendCmd(EXIT_QPI_MODE_CMD, 0, 0, QSPI_ADDRESS_NONE, QSPI_DATA_NONE, 0);

    if(W25Q256_SendCmd(EX_ADDR_DISABLE_CMD, 0, 0, QSPI_ADDRESS_NONE, QSPI_DATA_NONE, 0) != 1) {
        return 0;
    }
    return 1;
}



uint8_t W25Q256_Read(uint32_t addr, uint8_t *data, uint32_t num) {
    if(addr + num > END_ADDR + 1)
        return 0;
    if(W25Q256_WaitFree() != 1) {
        return 0;
    }
    if(W25Q256_SendCmd(READ_DATA_CMD, addr, 6, QSPI_ADDRESS_4_LINES, QSPI_DATA_4_LINES, num) != 1) {
        return 0;
    }
    if(HAL_QSPI_Receive(&hqspi, data, 5000) != HAL_OK) {
        return 0;
    }

    return 1;
}

uint8_t W25Q256_WritePage(uint32_t addr, uint8_t *data, uint32_t num) {
    if(W25Q256_WaitFree() != 1) {
        return 0;
    }
    if(W25Q256_WriteEnable() != 1) {
        return 0;
    }
    if(W25Q256_SendCmd(WRITE_DATA_CMD, addr, 0, QSPI_ADDRESS_1_LINE, QSPI_DATA_4_LINES, num) != 1) {
        return 0;
    }

    if(HAL_QSPI_Transmit(&hqspi, data, 5000) != HAL_OK) {
        return 0;
    }

    return 1;
}



uint8_t W25Q256_Write(uint32_t addr, uint8_t *pData, uint32_t num) {       //不需考虑换页的写函数
    uint32_t offset = 0;         //传输数据偏移量
    uint16_t page_free = 0x000100 - (addr % 0x000100);          //页剩余位置

    if(addr + num > (END_ADDR + 1))
        return 0;           //超出地址范围
    while(num > page_free) {
        W25Q256_WritePage(addr, pData + offset, page_free);
        addr += page_free;
        offset += page_free;
        num -= page_free;
        page_free = 0x000100;
    }
    if(num > 0) {
        W25Q256_WritePage(addr, pData + offset, num);
    }

    return 1;                   //写入正常
}

uint32_t W25Q256_GetFreeAddr(uint32_t addr) {   //从当前页起始地址开始检测空闲地址
    uint8_t read_data[256] = {0};                //要求数据从头到尾写入，中间无大块(16Bytes)空白
    addr = (addr / 0x100) << 8;
    uint8_t free_count = 0;

    while(1) {
        W25Q256_Read(addr, read_data, 256);

        for(uint16_t i = 0; i < 256; i++) {
            if(read_data[i] == 0xFF) {
                free_count++;
                if(free_count == 16)
                    return addr + i - 7;        //中间预留8Bytes空白，防止覆盖数据
            }
            else
                free_count = 0;
        }

        if(addr != (END_ADDR + 1))
            addr += 0x100;
        else
            return 0xFFFFFFFF;
    }
}
/**** 每块存储数据区域首三个字节存储下一数据区域的首字节地址,最后一个数据块指向下一处空闲地址，空闲地址前三位指向0xFFFFFF ****/
/***************** 找到链表下一空闲地址 *****************/
uint32_t W25Q256_Chain_FindFree(void) {

    uint8_t data[4];
    uint32_t addr = 0;
    uint32_t next_addr = 0;
    while(next_addr != FREE_ADDR) {
        addr = next_addr;
        if(addr >= (END_ADDR - 3))              // 小于4，即下一个数据一定放不下时
            return 0xFFFFFFFF;
        W25Q256_Read(addr, data, 4);
        next_addr = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
    }
    return addr;
}

uint32_t W25Q256_Chain_Length(void) {

    uint8_t data[4];
    uint32_t addr = 0;
    uint32_t next_addr = 0;
    uint32_t length = 0;

    while(next_addr != FREE_ADDR) {
        addr = next_addr;
        length++;
        if(addr >= (END_ADDR - 3))
            break;
        W25Q256_Read(addr, data, 4);
        next_addr = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
    }

    return length - 1;
}

/***************** 返回数据块长度(不包含存储下一地址的三个字节) *****************/
/************************** 失败返回0xFFFFFFFF **************************/
uint32_t W25Q256_Chain_Get_DataLength(uint32_t data_code) {
    uint8_t data[4];
    uint32_t addr = 0;
    uint32_t next_addr = 0;

    for(uint32_t i = 0; i < data_code; i++) {
        addr = next_addr;
        if(addr >= (END_ADDR - 3))              // 小于4，即下一个数据一定不存在
            return 0xFFFFFFFF;
        W25Q256_Read(addr, data, 4);
        next_addr = data[0] << 24 | (data[1] << 16) | (data[2] << 8) | data[3];
        if(next_addr > END_ADDR + 1)   //无效地址
            return 0xFFFFFFFF;
    }

    return next_addr - addr - 4;
}

/***************** 返回数据块地址(存储下一地址的首个字节的地址) *****************/
/*************************** 失败返回0xFFFFFF ***************************/
uint32_t NM25Q128_Chain_Get_DataAddr(uint32_t data_code) {
    uint8_t data[4];
    uint32_t addr = 0;
    uint32_t next_addr = 0;

    for(uint32_t i = 0; i < data_code; i++) {
        addr = next_addr;
        if(addr >= (END_ADDR - 3))              // 小于4，即下一个数据一定不存在
            return 0xFFFFFFFF;
        W25Q256_Read(addr, data, 4);
        next_addr = data[0] << 24 | (data[1] << 16) | (data[2] << 8) | data[3];
    }
    if(next_addr > END_ADDR + 1)            //空闲地址  与if(next_addr == FREE_ADDR)相同
        return 0xFFFFFFFF;
    return addr;
}

/***************** 链表方式写入，num不包含存储地址的四个字节 *****************/
uint8_t W25Q256_Chain_Write(uint8_t *pData, uint32_t num) {
    uint8_t OK1 = 0, OK2 = 0;
    uint32_t addr;
    uint8_t data[4] = {0xFF, 0xFF, 0xFF, 0xFF};
    uint32_t next_addr;

    addr = W25Q256_Chain_FindFree();       //找到空闲地址
    if(addr == 0xFFFFFFFF)
        return 0;

    next_addr = addr + num + 4;
    if(next_addr <= (END_ADDR + 1)) {       // 容量足够
        data[0] = next_addr >> 24;
        data[1] = next_addr >> 16;
        data[2] = next_addr >> 8;
        data[3] = next_addr;
        OK1 = W25Q256_Write(addr, data, 4);
        OK2 = W25Q256_Write(addr + 4, pData, num);
    }

    if(OK1 == 1 && OK2 == 1)
        return 1;

    return 0;
}

/***************** 链表方式读取，num不包含存储地址的四字节，data_code为第几个数据块 *****************/
/************************** 只能访问小于数据块长度个数的数据 失败返回 0 **************************/
uint8_t W25Q256_Chain_Read(uint8_t *pData, uint32_t num, uint32_t data_code) {
    uint8_t data[4];
    uint32_t addr = 0;
    uint32_t next_addr = 0;
    uint8_t i;
    for(i = 0; i < data_code; i++) {
        addr = next_addr;
        if(addr >= (END_ADDR - 3))              // 小于4，即下一个数据一定不存在
            return 0;
        W25Q256_Read(addr, data, 4);
        next_addr = data[0] << 24 | (data[1] << 16) | (data[2] << 8) | data[3];
    }
    if(next_addr > END_ADDR + 1)            //空闲地址  与if(next_addr == FREE_ADDR)相同
        return 0;
    if(W25Q256_Chain_Get_DataLength(data_code) >= num) {
        W25Q256_Read(addr + 4, pData, num);
        return 1;
    }
    return 0;
}
