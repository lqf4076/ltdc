//

//

#ifndef JPEG_DECODE_H
#define JPEG_DECODE_H

#include "main.h"

#define YUVBUF_LEN_DMA (32*512)

extern uint8_t JPEG_Decode_Done;
extern uint32_t JPEG_Decode_Len;
extern uint8_t JPEG_Decode_DMA2D_Done;
extern uint8_t JPEG_Decode_SendDone;
// extern uint8_t YUV_MulBuf[2][MUL_YUVBUF_LEN];
// extern uint8_t *YUV_WaitCope_Ptr;
extern uint16_t CopeData_Len;

typedef enum {
    ARGB8888 = DMA2D_OUTPUT_ARGB8888,
    RGB888 = DMA2D_OUTPUT_RGB888,
    RGB565 = DMA2D_OUTPUT_RGB565,
    ARGB1555 = DMA2D_OUTPUT_ARGB1555,
    ARGB4444 = DMA2D_OUTPUT_ARGB4444
} DMA2D_Output_t;

typedef enum {
    YUV444 = JPEG_444_SUBSAMPLING,
    YUV420 = JPEG_420_SUBSAMPLING,
    YUV422 = JPEG_422_SUBSAMPLING,
} DMA2D_InputYUV_t;

HAL_StatusTypeDef  HAL_JPEG_Decode_DMA_Ex(JPEG_HandleTypeDef *hjpeg, uint8_t *pDataIn, uint32_t InDataLength,
                                            uint8_t *pDataOutMCU, uint32_t OutDataLength, uint32_t PerBuffLen);
int8_t DMA2D_YUV_To_RGB_Mode(DMA2D_HandleTypeDef *hdma2d, DMA2D_Output_t mode, DMA2D_InputYUV_t YUVmode,
                              uint32_t Width, uint32_t output_offset_per_line);
uint32_t DMA2D_YUV_To_RGB_Convert_IT(DMA2D_HandleTypeDef *hdma2d, uint32_t pdata, uint32_t DstAddress,
                                  uint32_t Width, uint32_t Height);

#endif //JPEG_DECODE_H
