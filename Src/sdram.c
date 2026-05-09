//

//
#include "sdram.h"
#include "fmc.h"
#include "delay.h"

uint8_t sdram_init(void) {
    FMC_SDRAM_CommandTypeDef sdram_command = {0};
    sdram_command.CommandTarget             =   FMC_SDCMR_CTB1;
    sdram_command.AutoRefreshNumber         =   8;
    sdram_command.ModeRegisterDefinition    =   SDRAM_MODEREG_BURST_LENGTH_4 |
                                                SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL |
                                                SDRAM_MODEREG_CAS_LATENCY_2 |
                                                SDRAM_MODEREG_BURSTREAD_SINGLEWRITE;    // 是否突发写无区别？？

    // 使能时钟
    sdram_command.CommandMode   =   FMC_SDRAM_CMD_CLK_ENABLE;
    if(HAL_SDRAM_SendCommand(&hsdram1, &sdram_command, 1000) != HAL_OK) {
        return 0;
    }
    // 延时保证时钟稳定
    delay_us(500);
    // PreCharge All Banks
    sdram_command.CommandMode   =   FMC_SDRAM_CMD_PALL;
    if(HAL_SDRAM_SendCommand(&hsdram1, &sdram_command, 1000) != HAL_OK) {
        return 0;
    }
    // 自刷新八次
    sdram_command.CommandMode   =   FMC_SDRAM_CMD_AUTOREFRESH_MODE;
    if(HAL_SDRAM_SendCommand(&hsdram1, &sdram_command, 1000) != HAL_OK) {
        return 0;
    }
    // 配置加载SDRAM寄存器
    sdram_command.CommandMode   =   FMC_SDRAM_CMD_LOAD_MODE;
    if(HAL_SDRAM_SendCommand(&hsdram1, &sdram_command, 1000) != HAL_OK) {
        return 0;
    }

    HAL_SDRAM_ProgramRefreshRate(&hsdram1, 916);                       /* 设置刷新频率 */
    return 1;
}