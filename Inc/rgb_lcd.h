//

//

#ifndef RGB_LCD_H
#define RGB_LCD_H

#include "main.h"

#define LCD_BL(x)   LCD_BL_GPIO_Port->BSRR = LCD_BL_Pin << (16 * (!x))

#define LCD_WIDTH   1024
#define LCD_HEIGHT  600

/* 常用画笔颜色 */
#define WHITE           0xFFFF      /* 白色 */
#define BLACK           0x0000      /* 黑色 */
#define RED             0xF800      /* 红色 */
#define GREEN           0x07E0      /* 绿色 */
#define BLUE            0x001F      /* 蓝色 */
#define MAGENTA         0XF81F      /* 品红色/紫红色 = BLUE + RED */
#define YELLOW          0XFFE0      /* 黄色 = GREEN + RED */
#define CYAN            0X07FF      /* 青色 = GREEN + BLUE */

/* 非常用颜色 */
#define BROWN           0XBC40      /* 棕色 */
#define BRRED           0XFC07      /* 棕红色 */
#define GRAY            0X8430      /* 灰色 */
#define DARKBLUE        0X01CF      /* 深蓝色 */
#define LIGHTBLUE       0X7D7C      /* 浅蓝色 */
#define GRAYBLUE        0X5458      /* 灰蓝色 */
#define LIGHTGREEN      0X841F      /* 浅绿色 */
#define LGRAY           0XC618      /* 浅灰色(PANNEL),窗体背景色 */
#define LGRAYBLUE       0XA651      /* 浅灰蓝色(中间层颜色) */
#define LBBLUE          0X2B12      /* 浅棕蓝色(选择条目的反色) */

extern volatile uint8_t LTDC_FillColor_DMA2D_Done;
extern volatile uint8_t LTDC_FillPics_DMA2D_Done;

extern uint16_t SDRAM_RGB_Layer1_FB[LCD_HEIGHT][LCD_WIDTH] __attribute__((section(".SDRAM")));

HAL_StatusTypeDef RGB_LCD_SetFB(LTDC_HandleTypeDef *hltdc, uint32_t layer, uint32_t addr);
uint8_t RGB_LCD_GetDir(void);
void RGB_LCD_DirConvert(uint8_t dir);

void RGB565_LCD_DMA2D_FillColorModeConvert(DMA2D_HandleTypeDef *hdma2d);
void RGB565_LCD_DMA2D_FillPicsModeConvert(DMA2D_HandleTypeDef *hdma2d);

int8_t RGB565_LCD_FillColor_DMA2d(DMA2D_HandleTypeDef *hdma2d, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color, uint8_t layer);
int8_t RGB565_LCD_FillPics_DMA2d(DMA2D_HandleTypeDef *hdma2d, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t *pic_buf, uint16_t source_pic_line_offset, uint8_t layer);

int8_t RGB565_LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color, uint8_t layer);
int8_t RGB565_LCD_DrawPixel2x2(uint16_t x, uint16_t y, uint16_t color, uint8_t layer);
void RGB565_LCD_DrawLine(uint16_t x_pre, uint16_t y_pre, uint16_t x, uint16_t y, uint16_t color, uint8_t layer);

void RGB565_LCD_DrawChar(uint16_t x, uint16_t y, unsigned char ch, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer);
void RGB565_LCD_DrawString(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
    unsigned char *ch, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer);
void RGB565_LCD_DrawNumUINT8(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
    uint8_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer);
void RGB565_LCD_DrawNumUINT16(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
    uint16_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer);
void RGB565_LCD_DrawNumUINT32(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
    uint32_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer);


#endif //RGB_LCD_H
