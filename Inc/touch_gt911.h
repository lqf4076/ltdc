//

//

#ifndef TOUCH_GT911_H
#define TOUCH_GT911_H

#include "main.h"

/* IIC读写命令 */
#define GT9XXX_CMD_WR       0X28        /* 写命令 */
#define GT9XXX_CMD_RD       0X29        /* 读命令 */

/* GT9XXX 部分寄存器定义  */
#define GT9XXX_CTRL_REG     0X8040      /* GT9XXX控制寄存器 */
#define GT9XXX_CFGS_REG     0X8047      /* GT9XXX配置起始地址寄存器 */
#define GT9XXX_CHECK_REG    0X80FF      /* GT9XXX校验和寄存器 */
#define GT9XXX_PID_REG      0X8140      /* GT9XXX产品ID寄存器 */

#define GT9XXX_GSTID_REG    0X814E      /* GT9XXX当前检测到的触摸情况 */
#define GT9XXX_TP1_REG      0X8150      /* 第一个触摸点数据地址 */
#define GT9XXX_TP2_REG      0X8158      /* 第二个触摸点数据地址 */
#define GT9XXX_TP3_REG      0X8160      /* 第三个触摸点数据地址 */
#define GT9XXX_TP4_REG      0X8168      /* 第四个触摸点数据地址 */
#define GT9XXX_TP5_REG      0X8170      /* 第五个触摸点数据地址 */

extern uint8_t GT911_Is_Init;
extern uint8_t GT911_Is_Touch;

void GT911_Write_Byte(uint16_t reg, uint8_t dat);
int8_t GT911_Read_NBytes(uint16_t reg, uint8_t *buf, uint8_t len);
int8_t GT911_TouchInit(void);
void GT911_Touch_Get_Id(uint8_t *id);
uint8_t GT911_Get_TouchNum(void);
void GT911_ClearTouch(void);
int8_t GT911_Get_Touch(uint16_t *x, uint16_t *y, uint8_t num);

#endif //TOUCH_GT911_H
