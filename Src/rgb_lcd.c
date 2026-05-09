//

//
#include "rgb_lcd.h"
#include "lcd_font.h"
#include <stdio.h>

static uint8_t LCD_Dir = 1;     // 0:竖屏，非0:横屏
static uint32_t FB_Addr[2];
volatile uint8_t LTDC_FillColor_DMA2D_Done;
volatile uint8_t LTDC_FillPics_DMA2D_Done;

uint16_t SDRAM_RGB_Layer1_FB[LCD_HEIGHT][LCD_WIDTH] __attribute__((section(".SDRAM")));

HAL_StatusTypeDef RGB_LCD_SetFB(LTDC_HandleTypeDef *hltdc, uint32_t layer, uint32_t addr) {
    if(addr) {
        FB_Addr[layer] = addr;
        return HAL_LTDC_SetAddress(hltdc, addr, layer);
    }
    else {
        FB_Addr[layer] = (uint32_t)SDRAM_RGB_Layer1_FB;
        return HAL_LTDC_SetAddress(hltdc, (uint32_t)SDRAM_RGB_Layer1_FB, layer);
    }
}

uint8_t RGB_LCD_GetDir(void) {
    return LCD_Dir;
}

void RGB_LCD_DirConvert(uint8_t dir) {
    LCD_Dir = dir;
}

void LTDC_FillColor_DMA2D_XferCpltCallback(struct __DMA2D_HandleTypeDef *hdma2d) {
    LTDC_FillColor_DMA2D_Done = 1;
    // printf("LTDC_FillColor_DMA2D_XferCpltCallback\r\n");
}

void RGB565_LCD_DMA2D_FillColorModeConvert(DMA2D_HandleTypeDef *hdma2d) {
    hdma2d->Init.Mode = DMA2D_R2M;
    hdma2d->Init.ColorMode = DMA2D_OUTPUT_RGB565;

    MODIFY_REG(hdma2d->Instance->CR, DMA2D_CR_MODE, DMA2D_R2M);
    /* DMA2D OPFCCR register configuration ---------------------------------------*/
    MODIFY_REG(hdma2d->Instance->OPFCCR, DMA2D_OPFCCR_CM, hdma2d->Init.ColorMode);

    hdma2d->XferCpltCallback = LTDC_FillColor_DMA2D_XferCpltCallback;
}

void LTDC_FillPics_DMA2D_XferCpltCallback(struct __DMA2D_HandleTypeDef *hdma2d) {
    LTDC_FillPics_DMA2D_Done = 1;

    // printf("LTDC_FillPics_DMA2D_XferCpltCallback\n");
}

// 如果使用了 LVGL 的 DMA2d 硬件加速，应该需要每次都重新初始化几乎所有寄存器
void RGB565_LCD_DMA2D_FillPicsModeConvert(DMA2D_HandleTypeDef *hdma2d) {
    uint32_t regMask;
    uint32_t regValue;

    hdma2d->Instance->CR &= ~(DMA2D_CR_START);

    hdma2d->Init.Mode = DMA2D_M2M;
    hdma2d->Init.ColorMode = DMA2D_OUTPUT_RGB565;

    hdma2d->LayerCfg[1].InputOffset = 0;
    hdma2d->LayerCfg[1].InputColorMode = DMA2D_INPUT_RGB565;
    hdma2d->LayerCfg[1].AlphaMode = DMA2D_NO_MODIF_ALPHA;
    hdma2d->LayerCfg[1].InputAlpha = 0;
    hdma2d->LayerCfg[1].AlphaInverted = DMA2D_REGULAR_ALPHA;
    hdma2d->LayerCfg[1].RedBlueSwap = DMA2D_RB_REGULAR;

    /* DMA2D CR register configuration -------------------------------------------*/
    MODIFY_REG(hdma2d->Instance->CR, DMA2D_CR_MODE, hdma2d->Init.Mode);

    /* DMA2D OPFCCR register configuration ---------------------------------------*/
    MODIFY_REG(hdma2d->Instance->OPFCCR, DMA2D_OPFCCR_CM, hdma2d->Init.ColorMode);

    regValue = hdma2d->LayerCfg[1].InputColorMode | (hdma2d->LayerCfg[1].AlphaMode << DMA2D_BGPFCCR_AM_Pos) | \
           (hdma2d->LayerCfg[1].AlphaInverted << DMA2D_BGPFCCR_AI_Pos) | (hdma2d->LayerCfg[1].RedBlueSwap << DMA2D_BGPFCCR_RBS_Pos);
    regMask  = (DMA2D_BGPFCCR_CM | DMA2D_BGPFCCR_AM | DMA2D_BGPFCCR_ALPHA | DMA2D_BGPFCCR_AI | DMA2D_BGPFCCR_RBS);

    /* Write DMA2D FGPFCCR register */
    MODIFY_REG(hdma2d->Instance->FGPFCCR, regMask, regValue);

    /* DMA2D FGOR register configuration -------------------------------------*/
    WRITE_REG(hdma2d->Instance->FGOR, hdma2d->LayerCfg[1].InputOffset);

    hdma2d->XferCpltCallback = LTDC_FillPics_DMA2D_XferCpltCallback;
}

int8_t RGB565_LCD_FillColor_DMA2d(DMA2D_HandleTypeDef *hdma2d, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color, uint8_t layer) {
    if(!FB_Addr[layer])
        return -1;

    uint16_t * fb = (uint16_t *)FB_Addr[layer];
    uint16_t x0, y0, w, h;
    uint32_t color_data = ((color & 0xF800) << 8) | ((color & 0x07E0) << 5) | ((color & 0x001F) << 3);

    if(LCD_Dir) {
        if(LCD_WIDTH < x + width)
            return -1;

        hdma2d->Init.OutputOffset = LCD_WIDTH - width;
        x0 = x;
        y0 = y;
        w = width;
        h = height;
    }
    else {
        if(LCD_WIDTH < y + height)
            return -1;

        hdma2d->Init.OutputOffset = LCD_WIDTH - height;
        x0 = y;
        y0 = LCD_HEIGHT - (x + width) + 1;
        w = height;
        h = width;
    }

    MODIFY_REG(hdma2d->Instance->OOR, DMA2D_OOR_LO, hdma2d->Init.OutputOffset);

    __HAL_DMA2D_CLEAR_FLAG(hdma2d, DMA2D_IT_TC);
    HAL_DMA2D_Start(hdma2d, color_data, (uint32_t)(fb + LCD_WIDTH * y0 + x0), w, h);

    __HAL_DMA2D_ENABLE_IT(hdma2d, DMA2D_IT_TC);

    return 0;
}

int8_t RGB565_LCD_FillPics_DMA2d(DMA2D_HandleTypeDef *hdma2d, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t *pic_buf, uint16_t source_pic_line_offset, uint8_t layer) {
    if(!FB_Addr[layer])
        return -1;

    uint16_t * fb = (uint16_t *)FB_Addr[layer];
    uint16_t offset, x0, y0, w, h;

    if(LCD_Dir) {
        if(LCD_WIDTH < x + width)
            return -1;

        offset = LCD_WIDTH - width;
        x0 = x;
        y0 = y;
        w = width;
        h = height;
    }
    else {
        if(LCD_WIDTH < y + height)
            return -1;

        offset = LCD_WIDTH - width;
        // offset = LCD_WIDTH - height;
        x0 = y;
        y0 = LCD_HEIGHT - (x + width) + 1;
        // w = height;
        // h = width;
        w = width;
        h = height;
    }

    MODIFY_REG(hdma2d->Instance->OOR, DMA2D_OOR_LO, offset);
    hdma2d->LayerCfg[1].InputOffset = source_pic_line_offset;
    WRITE_REG(hdma2d->Instance->FGOR, source_pic_line_offset);

    __HAL_DMA2D_CLEAR_FLAG(hdma2d, DMA2D_IT_TC);
    HAL_DMA2D_Start(hdma2d, (uint32_t)pic_buf, (uint32_t)(fb + LCD_WIDTH * y0 + x0), w, h);

    __HAL_DMA2D_ENABLE_IT(hdma2d, DMA2D_IT_TC);

    return 0;
}

int8_t RGB565_LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color, uint8_t layer) {
    if(!FB_Addr[layer] || (LCD_Dir && (x > LCD_WIDTH || y > LCD_HEIGHT)) || (!LCD_Dir && (x > LCD_HEIGHT || y > LCD_WIDTH)))
        return -1;

    uint16_t * fb = (uint16_t *)FB_Addr[layer];

    LCD_Dir ? (*(fb + y*LCD_WIDTH + x) = color) : (*(fb + (LCD_HEIGHT - 1 - x) * LCD_WIDTH + y) = color);

    return 0;
}


int8_t RGB565_LCD_DrawPixel2x2(uint16_t x, uint16_t y, uint16_t color, uint8_t layer) {
    if(!FB_Addr[layer] || (LCD_Dir && (x > LCD_WIDTH || y > LCD_HEIGHT)) || (!LCD_Dir && (x > LCD_HEIGHT || y > LCD_WIDTH)))
        return -1;

    uint16_t * fb = (uint16_t *)FB_Addr[layer];

    if(LCD_Dir) {
        *(fb + y*LCD_WIDTH + x) = color;
        if(x+1 >= LCD_WIDTH || y+1 >= LCD_HEIGHT)
            return -1;

        *(fb + y*LCD_WIDTH + x+1) = color;
        *(fb + (y+1)*LCD_WIDTH + x) = color;
        *(fb + (y+1)*LCD_WIDTH + x+1) = color;
    }
    else {
        *(fb + (LCD_HEIGHT - 1 - x) * LCD_WIDTH + y) = color;
        if(x+1 >= LCD_HEIGHT || y+1 >= LCD_WIDTH)
            return -1;

        *(fb + (LCD_HEIGHT - 1 - x) * LCD_WIDTH + y+1) = color;
        *(fb + (LCD_HEIGHT - 1 - (x+1)) * LCD_WIDTH + y) = color;
        *(fb + (LCD_HEIGHT - 1 - (x+1)) * LCD_WIDTH + y+1) = color;
    }

    return 0;
}

//mode = 1:叠加颜色;mode = 0:不叠加颜色;size为字体大小
void RGB565_LCD_DrawChar(uint16_t x, uint16_t y, unsigned char ch, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer) {
    uint8_t *pfont;
    uint16_t byte_size = (size / 8 + ((size % 8) ? 1 : 0)) * (size / 2);
    uint16_t y0 = y;
    uint8_t temp;

    ch = ch - ' ';
    switch(size) {
        case 12:
            pfont = (uint8_t *)asc2_1206[ch];  /* 调用1206字体 */
            break;

        case 16:
            pfont = (uint8_t *)asc2_1608[ch];  /* 调用1608字体 */
            break;

        case 24:
            pfont = (uint8_t *)asc2_2412[ch];  /* 调用2412字体 */
            break;

        case 32:
            pfont = (uint8_t *)asc2_3216[ch];  /* 调用3216字体 */
            break;

        default:
            return ;
    }

    for(uint16_t i = 0; i < byte_size; i++) {
        temp = pfont[i];
        for(uint8_t j = 0; j < 8; j++) {
            if(temp & 0x80)
                RGB565_LCD_DrawPixel(x, y, color, layer);
            else if(mode == 0)
                RGB565_LCD_DrawPixel(x, y, background, layer);

            temp <<= 1;

            if((LCD_Dir && y == LCD_HEIGHT) || (!LCD_Dir && y == LCD_WIDTH))
                return;

            y++;

            if(y - y0 == size) {
                y = y0;
                if((LCD_Dir && x == LCD_WIDTH) || (!LCD_Dir && x == LCD_HEIGHT))
                    return;

                x++;
                break;
            }

        }
    }

    // for(uint16_t i = 0; i < byte_size; i++) {
    //     temp = pfont[i];
    //     for(uint8_t j = 0; j < 8; j++) {
    //         if(temp & 0x80)         //&比!=优先级低
    //             draw_point(x, y, color);
    //         else if(mode == 0)
    //             draw_point(x, y, WHITE);
    //
    //         temp <<= 1;
    //
    //
    //         if(y == lcd_data.y)
    //             return;
    //         y++;
    //         if(y - y0 == size) {
    //             y = y0;
    //
    //             if(x == lcd_data.x)
    //                 return;
    //
    //             x++;
    //             break;
    //         }
    //     }
    // }
}

void RGB565_LCD_DrawString(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
    unsigned char *ch, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer) {
    uint16_t x0 = x;

    width += x;
    height += y;

    while((*ch <= '~') && (*ch >= ' ')) {
        if(x >= width) {
            x = x0;
            y += size;

            if(y >= height) {
                return;
            }
        }
        RGB565_LCD_DrawChar(x, y, *ch, size, mode, color, background, layer);
        x += size / 2;                          //字符大小被优化为为半个宽度
        ch++;
    }
}       //画字符串

void RGB565_LCD_DrawNumUINT8(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
    uint8_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer) {

    uint8_t temp = 1;
    unsigned char ch[len];

    for(int i = len - 1; i >= 0; i--) {
        for(int j = 0; j < i; j++) {
            temp *= 10;
        }
        ch[len - 1 - i] = num / temp + '0';
        num %= temp;
        temp = 1;
    }

    RGB565_LCD_DrawString(x, y, width, height, ch, size, mode, color, background, layer);
}   //画8位数字

void RGB565_LCD_DrawNumUINT16(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
    uint16_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer) {

    uint16_t temp = 1;
    unsigned char ch[len];

    for(int i = len - 1; i >= 0; i--) {
        for(int j = 0; j < i; j++) {
            temp *= 10;
        }
        ch[len - 1 - i] = num / temp + '0';
        num %= temp;
        temp = 1;
    }

    RGB565_LCD_DrawString(x, y, width, height, ch, size, mode, color, background, layer);
}   //画16位数字

void RGB565_LCD_DrawNumUINT32(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
    uint32_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color, uint16_t background, uint8_t layer) {        //画32位数字

    uint32_t temp = 1;
    unsigned char ch[len];

    for(int i = len - 1; i >= 0; i--) {
        for(int j = 0; j < i; j++) {
            temp *= 10;
        }
        ch[len - 1 - i] = num / temp + '0';
        num %= temp;
        temp = 1;
    }

    RGB565_LCD_DrawString(x, y, width, height, ch, size, mode, color, background, layer);
}

// 2x2 line
void RGB565_LCD_DrawLine(uint16_t x_pre, uint16_t y_pre, uint16_t x, uint16_t y, uint16_t color, uint8_t layer) {
    float x_per_gap;
    float y_per_gap;
    uint16_t x_gap = (x > x_pre) ? (x - x_pre) : (x_pre - x);
    uint16_t y_gap = (y > y_pre) ? (y - y_pre) : (y_pre - y);

    if(x_pre == x && y_pre == y) {
        RGB565_LCD_DrawPixel2x2(x, y, color, layer);
    }
    if(x_gap <= y_gap) {
        x_per_gap = (float)x_gap / y_gap;
        for(uint16_t i = 0; i < y_gap; i++)
            RGB565_LCD_DrawPixel2x2((x >= x_pre) ? (x_pre + 1 * x_per_gap * i) : (x_pre - 1 * x_per_gap * i),
                (y >= y_pre) ? (y_pre + 1 * i) : (y_pre - 1 * i), color, layer);
    }
    else {
        y_per_gap = (float)y_gap / x_gap;
        for(uint16_t i = 0; i < x_gap; i++)
            RGB565_LCD_DrawPixel2x2((x >= x_pre) ? (x_pre + 1 * i) : (x_pre - 1 * i),
                (y >= y_pre) ? (y_pre + 1 * y_per_gap * i) : (y_pre - 1 * y_per_gap *i), color, layer);
    }
}