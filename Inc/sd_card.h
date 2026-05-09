//

//

#ifndef SD_CARD_H
#define SD_CARD_H

#include "main.h"
#include "sdmmc.h"

void SD_GetInfo(SD_HandleTypeDef *hsd, HAL_SD_CardInfoTypeDef *sd_info, HAL_SD_CardCIDTypeDef *sd_cid);
int8_t SD_Exist(SD_HandleTypeDef *hsd);
int8_t SD_WaitReady(SD_HandleTypeDef *hsd, uint8_t none_block);
int8_t SD_Read(SD_HandleTypeDef *hsd, uint8_t *buf, uint32_t blk_addr, uint32_t blk_num, uint8_t none_block);
int8_t SD_Write(SD_HandleTypeDef *hsd, const uint8_t *buf, uint32_t blk_addr, uint32_t blk_num, uint8_t none_block);

#endif //SD_CARD_H
