/**
 ****************************************************************************************************
 * @file        delay.c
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

#include "delay.h"

static uint16_t  g_fac_us = 0;      /* us延时倍乘数 */

/**
 * @brief       初始化延迟函数
 * @param       sysclk: 系统时钟频率, 即CPU频率(HCLK)
 * @retval      无
 */
void delay_init(uint16_t sysclk)
{
	g_fac_us = sysclk;
}



/**
 * @brief       延时nus
 * @param       nus: 要延时的us数.
 * @note        nus取值范围: 0 ~ 477218588(最大值即2^32 / g_fac_us @g_fac_us = 9)
 * @retval      无
 */
void delay_us(uint32_t nus)
{
	uint32_t ticks;
	uint32_t told, tnow, tcnt = 0;
	uint32_t reload = SysTick->LOAD;
	/* 删除适用于 μC/OS 用于锁定任务调度器的自定义函数 */
	ticks = nus * g_fac_us;
	told = SysTick->VAL;
		while (1)
		{
			tnow = SysTick->VAL;
			if (tnow != told)
			{
				if (tnow < told)
				{
					tcnt += told - tnow;
				}
				else
				{
					tcnt += reload - tnow + told;
				}
					told = tnow;
				if (tcnt >= ticks)
				{
					break;
				}
			}
		}
 /* 删除适用于 μC/OS 用于解锁任务调度器的自定义函数 */
}
/**
 * @brief       延时nms
 * @param       nms: 要延时的ms数 (0< nms <= 65535)
 * @retval      无
 */
void delay_ms(uint32_t nms)
{
	uint32_t i;

	for (i=0; i<nms; i++)
	{
		delay_us(1000);
	}
}

void delay_2_0833ns(uint32_t n_2_0833ns)
{
	while (n_2_0833ns > 0)
	{
		n_2_0833ns--;
	}
}
