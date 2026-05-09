/**
****************************************************************************************************
 * @file        delay.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2020-04-17
 * @brief       使用SysTick的普通计数模式对延迟进行管理(支持ucosii)
 *              提供delay_init初始化函数， delay_us和delay_ms等延时函数
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 STM32F103开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 * 修改说明
 * V1.0 20211103
 * 第一次发布
 *
 ****************************************************************************************************
 */
 
#ifndef __DELAY_H
#define __DELAY_H

#include "main.h"

#define DELAY_UNTIL     0       // 加上执行时间一共x
#define DELAY_WAIT      1       // 执行后延迟x

#define INTERVAL_MODE   DELAY_UNTIL

#if INTERVAL_MODE       // 裸机简易任务调度器模式，由于是使用systick中断实现，故无法在中断中使用
// 一个模块只能有一个初始化，num为任务个数
#define INIT_INTERVAL(num)  static  uint32_t INTE_cnt[num] = {0};           \
                            static  uint32_t INTE_last_tick[num] = {0};      \
                                    uint32_t INTE_now_tick[num] = {0};       \
                            static  uint8_t  INTE_flag[num] = {0};
// x为延时时间(此处为ms)，n为任务编号(无优先级)，ENTER_INTERVAL与EXIT_INTERVAL之间全部为任务调度的任务
#define ENTER_INTERVAL(x,n) if(INTE_flag[n] == 0) { INTE_last_tick[n] = HAL_GetTick(); INTE_flag[n] = 1; }   \
                            INTE_now_tick[n] = HAL_GetTick();       \
                            INTE_cnt[n] += (INTE_last_tick[n] <= INTE_now_tick[n]) ? (INTE_now_tick[n] - INTE_last_tick[n]) : (0xFFFFFFFF + INTE_now_tick[n] + 1 - INTE_last_tick[n]);   \
                            INTE_last_tick[n] = INTE_now_tick[n];   \
                            if(INTE_cnt[n] >= x){
// x为延时时间(此处为ms)，n为任务编号(无优先级)，ENTER_INTERVAL与EXIT_INTERVAL之间全部为任务调度的任务
#define EXIT_INTERVAL(x,n)  INTE_cnt[n] = 0;                    \
                            INTE_last_tick[n] = HAL_GetTick();  \
                            }

#else
// 一个模块只能有一个初始化，num为任务个数
#define INIT_INTERVAL(num)  static  uint32_t INTE_cnt[num] = {0};            \
                            static  uint32_t INTE_last_tick[num] = {0};      \
                            static  uint32_t INTE_now_tick[num] = {0};
// x为延时时间(此处为ms)，n为任务编号(无优先级)，ENTER_INTERVAL与EXIT_INTERVAL之间全部为任务调度的任务
#define ENTER_INTERVAL(x,n) INTE_last_tick[n] = (INTE_last_tick[n]) ? INTE_now_tick[n] : HAL_GetTick();   \
                            INTE_now_tick[n] = HAL_GetTick();       \
                            INTE_cnt[n] += (INTE_last_tick[n] <= INTE_now_tick[n]) ? (INTE_now_tick[n] - INTE_last_tick[n]) : (0xFFFFFFFF + INTE_now_tick[n] + 1 - INTE_last_tick[n]);   \
                            if(INTE_cnt[n] >= x){
// x为延时时间(此处为ms)，n为任务编号(无优先级)，ENTER_INTERVAL与EXIT_INTERVAL之间全部为任务调度的任务
#define EXIT_INTERVAL(x,n)  INTE_cnt[n] = 0;    \
                            }
#endif

void delay_init(uint16_t sysclk);       /* 初始化延迟函数 */
void delay_ms(uint32_t nms);            /* 延时nms */
void delay_us(uint32_t nus);            /* 延时nus */
void delay_2_0833ns(uint32_t n_2_0833ns);

#endif





























