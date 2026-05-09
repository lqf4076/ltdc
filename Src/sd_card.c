//

//
#include "sd_card.h"
#include "stdio.h"

uint8_t SD_DMA_Read_Done = 1;
uint8_t SD_DMA_Write_Done = 1;

void SD_GetInfo(SD_HandleTypeDef *hsd, HAL_SD_CardInfoTypeDef *sd_info, HAL_SD_CardCIDTypeDef *sd_cid) {
    uint64_t card_capacity;

    HAL_SD_GetCardCID(hsd, sd_cid);
    HAL_SD_GetCardInfo(hsd, sd_info);

    // switch(sd_info->CardType) {
    //     case CARD_SDHC_SDXC:
    //         printf("CARD_SDHC_SDXC\r\n");
    //         break;
    //     case CARD_SDSC:
    //         switch(sd_info->CardVersion) {
    //             case CARD_V2_X:
    //                 printf("CARD_SDSC_V2_X\r\n");
    //             break;
    //             case CARD_V1_X:
    //                 printf("CARD_SDSC_V1_X\r\n");
    //             break;
    //         }
    // }
    // card_capacity = ((uint64_t)(sd_info->LogBlockNbr) * (uint64_t)(sd_info->LogBlockSize)) >> 20;
    // printf("ID: 0x%X\r\n", sd_cid->ManufacturerID);
    // printf("RCA: %d\r\n", sd_info->RelCardAdd);
    // printf("capacity: %lld MB\r\n", card_capacity);
}

int8_t SD_Exist(SD_HandleTypeDef *hsd) {
    HAL_SD_GetCardState(hsd);
    if(hsd->ErrorCode != HAL_SD_ERROR_NONE)
        return -1;

    return 0;
}

int8_t SD_WaitReady(SD_HandleTypeDef *hsd, uint8_t none_block) {
    if(none_block) {
        if(!SD_DMA_Read_Done || !SD_DMA_Write_Done)
            return -1;
        if(HAL_SD_GetCardState(hsd) != HAL_SD_CARD_TRANSFER)
            return -1;
    }
    else {
        while(!SD_DMA_Read_Done || !SD_DMA_Write_Done)
            ;
        while(HAL_SD_GetCardState(hsd) != HAL_SD_CARD_TRANSFER) {
            if(hsd->ErrorCode != HAL_SD_ERROR_NONE)
                return -1;
        }
    }

    return 0;
}

int8_t SD_Read(SD_HandleTypeDef *hsd, uint8_t *buf, uint32_t blk_addr, uint32_t blk_num, uint8_t none_block) {
    int8_t ret;

    ret = SD_WaitReady(hsd, none_block);
    if(ret < 0)
        return ret;

    // HAL_SD_ReadBlocks(hsd, buf, blk_addr, blk_num, 100000000);
    SD_DMA_Read_Done = 0;
    ret = HAL_SD_ReadBlocks_DMA(hsd, buf, blk_addr, blk_num);
    if(ret != HAL_OK)
        return -ret;

    ret = SD_WaitReady(&hsd1, 0);
    if(ret < 0)
        return ret;

    return 0;
}

int8_t SD_Write(SD_HandleTypeDef *hsd, const uint8_t *buf, uint32_t blk_addr, uint32_t blk_num, uint8_t none_block) {
    int8_t ret;

    ret = SD_WaitReady(hsd, none_block);
    if(ret < 0)
        return ret;

    // ret = HAL_SD_WriteBlocks(hsd, buf, blk_addr, blk_num, 100000000);
    SD_DMA_Write_Done = 0;
    ret = HAL_SD_WriteBlocks_DMA(hsd, buf, blk_addr, blk_num);
    if(ret != HAL_OK)
        return -ret;

    ret = SD_WaitReady(hsd, none_block);
    if(ret < 0)
        return ret;

    return 0;
}

void HAL_SD_TxCpltCallback(SD_HandleTypeDef *hsd) {
    if(hsd->Instance == SDMMC1) {
        SD_DMA_Write_Done = 1;
        // printf("SD_TxCpltCallback\r\n");
    }
}

void HAL_SD_RxCpltCallback(SD_HandleTypeDef *hsd) {
    if(hsd->Instance == SDMMC1) {
        SD_DMA_Read_Done = 1;
        // printf("SD_RxCpltCallback\r\n");
    }
}
