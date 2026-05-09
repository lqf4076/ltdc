//

//
#include "wav_decode.h"

// #include "avi_decode.h"
#include "ES8388.h"

#include <stdio.h>

uint8_t TX_MulBuff[SOUND_BUFF_NUM][SOUND_PERBUFF_SIZE] __attribute__((section(".SDRAM")));
uint8_t RX_MulBuff[SOUND_BUFF_NUM][SOUND_PERBUFF_SIZE] __attribute__((section(".SDRAM")));
uint8_t TX_BuffRest;
uint8_t RX_BuffRest;
uint8_t Tx_Done;
uint8_t Rx_Done;
// uint8_t DMA_TxBuff_Is_DataEnd[2];
uint8_t DMA_Tx_AllDone;
uint32_t SaveData_Len;
static uint32_t TxData_Len;
static uint32_t RxData_Len;

ChunkLIST LIST;

// mode = 0: Clear; mode = 1: Get; mode = 2: Save;
uint8_t * GetSave_NextTxBuff(uint8_t mode) {
    uint8_t * ptr = NULL;
    static uint8_t start_index = 0;
    static uint8_t end_index = 0;

    if(mode == 1) {
        if(!TX_BuffRest)
            return NULL;

        ptr = TX_MulBuff[start_index];
        start_index = (start_index + 1) % SOUND_BUFF_NUM;
        TX_BuffRest--;
    }
    else if(mode == 2){
        if(TX_BuffRest >= SOUND_BUFF_NUM) {
            return NULL;
        }
        ptr = TX_MulBuff[end_index];
        end_index = (end_index + 1) % SOUND_BUFF_NUM;
        TX_BuffRest++;
    }
    else if(!mode) {
        TX_BuffRest = 0;
        start_index = 0;
        end_index = 0;
    }
    else
        return NULL;

    return ptr;
}

// mode = 0: Clear; mode = 1: Get; mode = 2: Save;
uint8_t * GetSave_NextRxBuff(uint8_t mode) {
    uint8_t * ptr = NULL;
    static uint8_t start_index = 0;
    static uint8_t end_index = 0;

    if(mode == 1) {
        if(!RX_BuffRest)
            return NULL;

        ptr = RX_MulBuff[start_index];
        start_index = (start_index + 1) % SOUND_BUFF_NUM;
        RX_BuffRest--;
    }
    else if(mode == 2){
        if(RX_BuffRest >= SOUND_BUFF_NUM) {
            return NULL;
        }
        ptr = RX_MulBuff[end_index];
        end_index = (end_index + 1) % SOUND_BUFF_NUM;
        RX_BuffRest++;
    }
    else if(!mode) {
        RX_BuffRest = 0;
        start_index = 0;
        end_index = 0;
    }
    else
        return NULL;

    return ptr;
}

void Wav_Get_DisplayTotalTime(WaveHeader *wav_header, FIL* fp, FSIZE_t data_offset, uint32_t *total_time, uint32_t *current_time) {
    *total_time = wav_header->data.ChunkSize / wav_header->fmt.ByteRate;
    *current_time = (f_tell(fp) - data_offset) / Wav_Header.fmt.ByteRate;
}

void SAITx_DMA_XferCpltCallback(struct __DMA_HandleTypeDef * hdma){
    if(hdma->Instance == DMA1_Stream0) {
        __HAL_DMA_CLEAR_FLAG(hdma, DMA_FLAG_TCIF0_4);
        __HAL_DMA_DISABLE(hdma);
        __HAL_DMA_ENABLE_IT(hdma, DMA_IT_TC);

        if(TX_BuffRest) {
            ((DMA_Stream_TypeDef *)hdma->Instance)->M0AR = (uint32_t)GetSave_NextTxBuff(1);
            __HAL_DMA_SET_COUNTER(hdma, TxData_Len / 2);
            __HAL_DMA_ENABLE(hdma);
        }
    }
}

// void SAITx_DMA_XferM1CpltCallback(struct __DMA_HandleTypeDef * hdma){
//     if(hdma->Instance == DMA1_Stream0) {
//         if(Tx_MulBuff_Index != -1)
//             printf("DMA_TX_BUFF_ERR\r\n");
//
//         Tx_MulBuff_Index = 1;
//
//         if(DMA_TxBuff_Is_DataEnd[1]) {
//             Tx_MulBuff_Index = -1;
//             // __HAL_SAI_DISABLE((SAI_HandleTypeDef *)hdma->Parent);
//             DMA_Tx_AllDone = 1;
//             __HAL_DMA_DISABLE(hdma);
//         }
//     }
// }

void SAIRx_DMA_XferCpltCallback(struct __DMA_HandleTypeDef * hdma){
    if(hdma->Instance == DMA1_Stream1) {
        __HAL_DMA_CLEAR_FLAG(hdma, DMA_FLAG_FEIF1_5);
        __HAL_DMA_DISABLE(hdma);
        __HAL_DMA_ENABLE_IT(hdma, DMA_IT_TC);

        if(RX_BuffRest < SOUND_BUFF_NUM) {
            ((DMA_Stream_TypeDef *)hdma->Instance)->M0AR = (uint32_t)GetSave_NextRxBuff(2);
            __HAL_DMA_SET_COUNTER(hdma, RxData_Len / 2);
            __HAL_DMA_ENABLE(hdma);
        }
        else
            printf("RX Buffer Overflow\n");
    }
}

// void SAIRx_DMA_XferM1CpltCallback(struct __DMA_HandleTypeDef * hdma){
//     if(hdma->Instance == DMA1_Stream1) {
//         // printf("SAIRx_DMA_XferM1CpltCallback\r\n");
//         if(Rx_MulBuff_Index != -1)
//             printf("DMA_RX_BUFF_ERR\r\n");
//
//         Rx_MulBuff_Index = 1;
//     }
// }

// 目前暂只支持 16bit
void SAI_TxRxInit(SAI_HandleTypeDef *hsaiTx, SAI_HandleTypeDef *hsaiRx) {
    hsaiTx->Instance->CR1 |= SAI_xCR1_DMAEN;      // 使能SAI的DMA功能
    hsaiTx->hdmatx->XferCpltCallback = SAITx_DMA_XferCpltCallback;

    GetSave_NextTxBuff(0);
    GetSave_NextRxBuff(0);

    HAL_DMA_Start(hsaiTx->hdmatx, (uint32_t)TX_MulBuff[0], (uint32_t)&hsaiTx->Instance->DR, SOUND_PERBUFF_SIZE / 2);
    __HAL_DMA_DISABLE(hsaiTx->hdmatx);
    __HAL_DMA_CLEAR_FLAG(hsaiTx->hdmatx, DMA_FLAG_TCIF0_4);
    __HAL_DMA_ENABLE_IT(hsaiTx->hdmatx, DMA_IT_TC);

    hsaiRx->Instance->CR1 |= SAI_xCR1_DMAEN;      // 使能SAI的DMA功能
    hsaiRx->hdmarx->XferCpltCallback = SAIRx_DMA_XferCpltCallback;

    HAL_DMA_Start(hsaiRx->hdmarx, (uint32_t)&hsaiRx->Instance->DR, (uint32_t)RX_MulBuff[0], SOUND_PERBUFF_SIZE / 2);
    __HAL_DMA_DISABLE(hsaiRx->hdmarx);
    __HAL_DMA_CLEAR_FLAG(hsaiRx->hdmarx, DMA_FLAG_TCIF1_5);
    __HAL_DMA_ENABLE_IT(hsaiRx->hdmarx, DMA_IT_TC);

    hsaiRx->Instance->CR2 |= SAI_xCR2_FFLUSH;
    hsaiTx->Instance->CR2 |= SAI_xCR2_FFLUSH;

    __HAL_SAI_ENABLE(hsaiRx);
    __HAL_SAI_ENABLE(hsaiTx);
}

// 目前暂只支持 16bit
FSIZE_t Wav_DecodeHeader(FIL* fp) {
    int ret;
    UINT br;
    FSIZE_t data_offset;

    ret = f_lseek(fp, 0);
    if(ret != FR_OK)
        return 0xFFFFFFFF;
    ret = f_read(fp, &Wav_Header, sizeof(Wav_Header), &br);
    if(ret != FR_OK)
        return 0xFFFFFFFF;

    if(Wav_Header.data.ChunkID == 0X5453494C) {
        // printf("Have LIST\r\n");
        LIST.ChunkID = Wav_Header.data.ChunkID;
        LIST.ChunkSize = Wav_Header.data.ChunkSize;
        ret = f_lseek(fp, f_tell(fp) + LIST.ChunkSize);
        if(ret != FR_OK)
            return 0xFFFFFFFF;

        ret = f_read(fp, &Wav_Header.data, sizeof(Wav_Header.data), &br);
        if(ret != FR_OK)
            return 0xFFFFFFFF;
    }

    // printf("0x%X 0x%X 0x%X 0x%X\r\n", Wav_Header.riff.ChunkID, Wav_Header.fmt.ChunkID, Wav_Header.data.ChunkID, LIST.ChunkID);
    data_offset = f_tell(fp);

    return data_offset;
}

int8_t Wav_SAIDataPrepare(FIL* fp, FSIZE_t data_offset, UINT read_size) {
    int ret;
    UINT br;
    uint8_t *ptr;

    GetSave_NextTxBuff(0);

    ret = f_lseek(fp, data_offset);
    if(ret != FR_OK)
        return -1;

    while(TX_BuffRest < SOUND_BUFF_NUM && !f_eof(fp)) {
        ptr = GetSave_NextTxBuff(2);
        ret = f_read(fp, ptr, read_size, &br);
        if(ret != FR_OK)
            return -1;

        for(UINT i = br; i < read_size; i++)
            ptr[i] = 0;
    }

    return 0;
}

// 目前暂只支持 16bit
void SAI_SendStart(SAI_HandleTypeDef *hsai, WaveHeader *wav_header, UINT read_size) {
    __HAL_DMA_DISABLE(hsai->hdmatx);
    // // DMA_Buff_Is_DataEnd 标志位必须清零，因为每次结束后这两个位都为1
    // DMA_TxBuff_Is_DataEnd[0] = 0;
    // DMA_TxBuff_Is_DataEnd[1] = 0;
    // ((DMA_Stream_TypeDef *)hsai->hdmatx->Instance)->CR &= ~DMA_SxCR_CT;

    if(read_size > SOUND_PERBUFF_SIZE)
        return;

    TxData_Len = read_size;
    if(wav_header->fmt.BitsPerSample == 16) {
        // ((DMA_Stream_TypeDef *)hsai->hdmatx->Instance)->CR &= ~(DMA_SxCR_MSIZE | DMA_SxCR_PSIZE);
        // ((DMA_Stream_TypeDef *)hsai->hdmatx->Instance)->CR |= (DMA_SxCR_MSIZE_0 | DMA_SxCR_PSIZE_0);
        __HAL_DMA_SET_COUNTER(hsai->hdmatx, TxData_Len / 2);
    }
    // else if(wav_header->fmt.BitsPerSample == 24) {
    //     ((DMA_Stream_TypeDef *)hsai->hdmatx->Instance)->CR &= ~(DMA_SxCR_MSIZE | DMA_SxCR_PSIZE);
    //     ((DMA_Stream_TypeDef *)hsai->hdmatx->Instance)->CR |= (DMA_SxCR_MSIZE_1 | DMA_SxCR_PSIZE_1);
    //     __HAL_DMA_SET_COUNTER(hsai->hdmatx, DMA_PERBUFF_SIZE / 4);
    // }

    ((DMA_Stream_TypeDef *)hsai->hdmatx->Instance)->M0AR = (uint32_t)GetSave_NextTxBuff(1);
    __HAL_DMA_ENABLE(hsai->hdmatx);
    // __HAL_SAI_ENABLE(hsai);                     // 使能SAI
}

// 目前暂只支持 16bit
void Wav_MulBuff_Reload(FIL* fp) {
    // TX_BuffRest < SOUND_BUFF_NUM 是不可以的，因为此时 dma 还没有传输完成，读取数据会造成 dma 的传输源地址数据被覆盖掉
    if(TX_BuffRest < SOUND_BUFF_NUM-1 && !f_eof(fp)) {
        UINT br;
        uint8_t *ptr = GetSave_NextTxBuff(2);
        f_read(fp, ptr, TxData_Len, &br);

        for(UINT i = br; i < TxData_Len; i++)
            ptr[i] = 0;
    }
}

void SAI_DisplayMute(SAI_HandleTypeDef *hsai, uint8_t mute_enable) {
    switch(mute_enable) {
        case 0:
            hsai->Instance->CR2 &= ~SAI_xCR2_MUTE;
            break;
        default:
            hsai->Instance->CR2 |= SAI_xCR2_MUTE;
            break;
    }
}

// 目前暂只支持 16bit
int8_t SAI_RecordStart(SAI_HandleTypeDef *hsai, FIL* fp, WaveHeader *wav_header, uint32_t SampleRate,
                        uint16_t BitsPerSample, uint16_t NumOfChannels, UINT read_size) {
    int ret;
    UINT bw;

    if(read_size > SOUND_PERBUFF_SIZE)
        return -1;

    RxData_Len = read_size;

    wav_header->riff.ChunkID        = 0X46464952;
    wav_header->riff.ChunkSize      = 0;             // 先占位
    wav_header->riff.Format         = 0X45564157;

    wav_header->fmt.ChunkID         = 0X20746D66;
    wav_header->fmt.ChunkSize       = 16;
    wav_header->fmt.AudioFormat     = 0X01;
    wav_header->fmt.NumOfChannels   = NumOfChannels;
    wav_header->fmt.SampleRate      = SampleRate;
    wav_header->fmt.ByteRate        = SampleRate * NumOfChannels * BitsPerSample / 8;
    wav_header->fmt.BlockAlign      = NumOfChannels * BitsPerSample / 8;
    wav_header->fmt.BitsPerSample   = BitsPerSample;

    wav_header->data.ChunkID        = 0X61746164;
    wav_header->data.ChunkSize      = 0;            // 先占位

    ret = f_write(fp, wav_header, sizeof(WaveHeader), &bw);
    if(ret != FR_OK)
        return -1;

    // ((DMA_Stream_TypeDef *)hsai->hdmarx->Instance)->CR &= ~DMA_SxCR_CT;

    GetSave_NextRxBuff(0);
    ((DMA_Stream_TypeDef *)hsai->hdmarx->Instance)->M0AR = (uint32_t)GetSave_NextRxBuff(2);

    if(wav_header->fmt.BitsPerSample == 16)
        __HAL_DMA_SET_COUNTER(hsai->hdmarx, RxData_Len / 2);

    __HAL_DMA_ENABLE(hsai->hdmarx);
    // __HAL_SAI_ENABLE(hsai);                     // 使能SAI

    return 0;
}

// 目前暂只支持 16bit
void Wav_MulBuff_Save(WaveHeader *wav_header, FIL* fp) {
    if(RX_BuffRest) {
        UINT bw;
        uint8_t *ptr = GetSave_NextRxBuff(1);

        f_write(fp, ptr, RxData_Len, &bw);
        if(wav_header->fmt.BitsPerSample == 16)
            SaveData_Len += RxData_Len;
    }
}

// 目前暂只支持 16bit
int8_t SAI_RecordStop(SAI_HandleTypeDef *hsai, WaveHeader *wav_header, FIL* fp) {
    int ret;
    UINT bw;
    UINT rest_len = 0;
    uint8_t index;
    uint8_t *ptr;

    // __HAL_SAI_DISABLE(hsai);
    __HAL_DMA_DISABLE(hsai->hdmarx);

    while(RX_BuffRest > 1) {
        ptr = GetSave_NextRxBuff(1);

        f_write(fp, ptr, RxData_Len, &bw);
        if(wav_header->fmt.BitsPerSample == 16)
            SaveData_Len += RxData_Len;
    }

    // if(Rx_MulBuff_Index != -1) {
    //     ret = f_write(fp, RX_MulBuff[Rx_MulBuff_Index], DMA_PERBUFF_SIZE, &bw);
    //     if(ret != FR_OK)
    //         return -1;
    //
    //     if(wav_header->fmt.BitsPerSample == 16)
    //         SaveData_Len += DMA_PERBUFF_SIZE;
    //
    //     Rx_MulBuff_Index = -1;
    // }

    // index = (((DMA_Stream_TypeDef *)hsai->hdmarx->Instance)->CR & DMA_SxCR_CT) >> DMA_SxCR_CT_Pos;

    if(wav_header->fmt.BitsPerSample == 16) {
        rest_len = RxData_Len - 2 * __HAL_DMA_GET_COUNTER(hsai->hdmarx);
        SaveData_Len += rest_len;
    }
    if(rest_len) {
        ptr = GetSave_NextRxBuff(1);
        ret = f_write(fp, ptr, rest_len, &bw);
        if(ret != FR_OK)
            return -1;
    }
    GetSave_NextRxBuff(0);

    ret = f_lseek(fp, 4);
    if(ret != FR_OK)
        return -1;

    uint32_t file_size = SaveData_Len + sizeof(WaveHeader) - 8;
    ret = f_write(fp, &file_size, sizeof(file_size), &bw);
    if(ret != FR_OK)
        return -1;

    ret = f_lseek(fp, sizeof(WaveHeader) - 4);
    if(ret != FR_OK)
        return -1;

    ret = f_write(fp, &SaveData_Len, sizeof(SaveData_Len), &bw);
    if(ret != FR_OK)
        return -1;

    ret = f_close(fp);
    if(ret != FR_OK)
        return -1;

    SaveData_Len = 0;

    return 0;
}

// void SAI_RecordInit(SAI_HandleTypeDef *hsai) {
//     hsai->Instance->CR1 |= SAI_xCR1_DMAEN;      // 使能SAI的DMA功能
//     hsai->hdmarx->XferCpltCallback = SAIB_DMA_XferCpltCallback;
//     hsai->hdmarx->XferM1CpltCallback = SAIB_DMA_XferM1CpltCallback;
//
//     HAL_DMAEx_MultiBufferStart_IT(hsai->hdmarx, (uint32_t)&hsai->Instance->DR, (uint32_t)SAIB_MulBuff[0], (uint32_t)SAIB_MulBuff[1], DMA_PERBUFF_SIZE / 2);
//
//     __HAL_DMA_DISABLE(hsai->hdmarx);
//     __HAL_SAI_ENABLE(hsai);
// }

// 经测试是硬件iic导致的问题
// // 如果想要调节寄存器配置，需要将SAI断掉配置完再重新开启
// void ES8388_RunningSetVolume(SAI_HandleTypeDef *AsynMaster_hsai, uint8_t volume) {
//     __HAL_SAI_DISABLE(AsynMaster_hsai);
//     es8388_hpvol_set(volume);
//     __HAL_SAI_ENABLE(AsynMaster_hsai);
// }