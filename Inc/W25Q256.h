//

//

#ifndef W25Q256_H
#define W25Q256_H

#include "main.h"

#define EXIT_QPI_MODE_CMD       0xFF
#define RESET_ENABLE_CMD        0x66
#define RESET_DEVICE_CMD        0x99
#define EX_ADDR_ENABLE_CMD      0xB7
#define EX_ADDR_DISABLE_CMD     0xE9
#define WRITE_ENABLE_CMD        0x06
#define READ_ID_CMD             0x9F
#define READ_REG1_CMD           0x05
#define READ_REG2_CMD           0x35
#define READ_REG3_CMD           0x15

#define ERASE_SECTOR_CMD        0x21
#define ERASE_BLOCK_CMD         0xDC
#define ERASE_CHIP_CMD          0xC7

#define READ_DATA_CMD           0xEC
#define WRITE_DATA_CMD          0x34

#define END_ADDR                0x01FFFFFF
#define FREE_ADDR               0xFFFFFFFF

uint8_t W25Q256_SendCmd(uint32_t cmd, uint32_t addr, uint8_t dummy_cycles, uint32_t addr_mode, uint32_t data_mode, uint32_t data_num);
uint8_t W25Q256_Reset(void);
uint8_t W25Q256_WriteEnable(void);
uint8_t W25Q256_ReadID(uint8_t *id);
uint8_t W25Q256_ReadReg(uint8_t cmd);
uint8_t W25Q256_WaitFree(void);

uint8_t W25Q256_EraseSector(uint32_t addr);
uint8_t W25Q256_EraseBlock(uint32_t addr);
uint8_t W25Q256_EraseChip(void);

uint8_t W25Q256_WritePage(uint32_t addr, uint8_t *data, uint32_t num);
uint8_t W25Q256_Init(void);

uint8_t W25Q256_Read(uint32_t addr, uint8_t *data, uint32_t num);
uint8_t W25Q256_Write(uint32_t addr, uint8_t *pData, uint32_t num);
uint32_t W25Q256_GetFreeAddr(uint32_t addr);

uint32_t W25Q256_Chain_FindFree(void);
uint32_t W25Q256_Chain_Length(void);
uint32_t W25Q256_Chain_Get_DataLength(uint32_t data_code);
uint32_t NM25Q128_Chain_Get_DataAddr(uint32_t data_code);
uint8_t W25Q256_Chain_Write(uint8_t *pData, uint32_t num);
uint8_t W25Q256_Chain_Read(uint8_t *pData, uint32_t num, uint32_t data_code);

#endif //W25Q256_H
