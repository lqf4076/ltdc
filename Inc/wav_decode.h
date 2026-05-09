//

//

#ifndef WAV_DECODE_H
#define WAV_DECODE_H

#include "main.h"
#include "ff.h"

#define SOUND_PERBUFF_SIZE      (1024*8)
#define SOUND_BUFF_NUM          10

typedef __PACKED_STRUCT
{
    uint32_t ChunkID;           /* chunk id;这里固定为"RIFF",即 0X46464952 */
    uint32_t ChunkSize ;        /* 集合大小;文件总大小-8 */
    uint32_t Format;            /* 格式;WAVE,即 0X45564157 */
}ChunkRIFF;     /* RIFF块 */

typedef __PACKED_STRUCT
{
    uint32_t ChunkID;           /* chunk id;这里固定为"fmt ",即 0X20746D66 */
    uint32_t ChunkSize ;        /* 子集合大小(不包括ID和Size);这里为:16. */
    uint16_t AudioFormat;       /* 音频格式;0X01,表示线性PCM;0X11表示IMA ADPCM */
    uint16_t NumOfChannels;     /* 通道数量;1,表示单声道;2,表示双声道; */
    uint32_t SampleRate;        /* 采样率;0X1F40,表示8Khz */
    uint32_t ByteRate;          /* 字节速率=采样率*通道数*(ADC位数/8) */
    uint16_t BlockAlign;        /* 块对齐(字节)=通道数*(ADC位数/8) */
    uint16_t BitsPerSample;     /* 单个采样数据大小;16位PCM,设置为16 */
    //    uint16_t ByteExtraData;   /* 附加的数据字节;2个; 线性PCM,没有这个参数 */
}ChunkFMT;      /* fmt块 */

typedef __PACKED_STRUCT
{
    uint32_t ChunkID;           /* chunk id;这里固定为"fact",即 0X74636166; */
    uint32_t ChunkSize ;        /* 子集合大小(不包括ID和Size);这里为:4. */
    uint32_t NumOfSamples;      /* 采样的数量; */
}ChunkFACT;     /* fact块 */

typedef __PACKED_STRUCT
{
    uint32_t ChunkID;           /* chunk id;这里固定为"LIST",即 0X5453494C; */
    uint32_t ChunkSize ;        /* 子集合大小(不包括ID和Size);这里为:4. */
}ChunkLIST;     /* LIST块 */

typedef __PACKED_STRUCT
{
    uint32_t ChunkID;           /* chunk id;这里固定为"data",即 0X61746164 */
    uint32_t ChunkSize ;        /* 子集合大小(不包括ID和Size) */
}ChunkDATA;     /* data块 */

typedef __PACKED_STRUCT
{
    ChunkRIFF riff;             /* riff块 */
    ChunkFMT fmt;               /* fmt块 */
    // ChunkFACT fact;           /* fact块 线性PCM,没有这个结构体 */
    ChunkDATA data;             /* data块 */
}WaveHeader;  /* wav头 */

extern WaveHeader Wav_Header;
extern uint8_t TX_MulBuff[SOUND_BUFF_NUM][SOUND_PERBUFF_SIZE] __attribute__((section(".SDRAM")));
extern uint8_t RX_MulBuff[SOUND_BUFF_NUM][SOUND_PERBUFF_SIZE] __attribute__((section(".SDRAM")));
extern uint8_t Tx_Done;
extern uint8_t Rx_Done;
extern uint8_t DMA_TxBuff_Is_DataEnd[2];
extern uint8_t DMA_Tx_AllDone;
extern uint32_t SaveData_Len;

extern uint8_t TX_BuffRest;
extern uint8_t RX_BuffRest;

uint8_t * GetSave_NextTxBuff(uint8_t mode);
uint8_t * GetSave_NextRxBuff(uint8_t mode);

void SAI_TxRxInit(SAI_HandleTypeDef *hsaiTx, SAI_HandleTypeDef *hsaiRx);
void SAI_SendStart(SAI_HandleTypeDef *hsai, WaveHeader *wav_header, UINT read_size);
int8_t SAI_RecordStart(SAI_HandleTypeDef *hsai, FIL* fp, WaveHeader *wav_header, uint32_t SampleRate,
                        uint16_t BitsPerSample, uint16_t NumOfChannels, UINT read_size);
int8_t SAI_RecordStop(SAI_HandleTypeDef *hsai, WaveHeader *wav_header, FIL* fp);
void SAI_DisplayMute(SAI_HandleTypeDef *hsai, uint8_t mute_enable);

void ES8388_RunningSetVolume(SAI_HandleTypeDef *AsynMaster_hsai, uint8_t volume);

FSIZE_t Wav_DecodeHeader(FIL* fp);
void Wav_Get_DisplayTotalTime(WaveHeader *wav_header, FIL* fp, FSIZE_t data_offset, uint32_t *total_time, uint32_t *current_time);
int8_t Wav_SAIDataPrepare(FIL* fp, FSIZE_t data_offset, UINT read_size);
void Wav_MulBuff_Reload(FIL* fp);
void Wav_MulBuff_Save(WaveHeader *wav_header, FIL* fp);

#endif //WAV_DECODE_H
