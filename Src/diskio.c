/*-----------------------------------------------------------------------*/
/* Low level disk I/O module SKELETON for FatFs     (C)ChaN, 2025        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include "ff.h"			/* Basic definitions of FatFs */
#include "diskio.h"		/* Declarations FatFs MAI */

/* Example: Declarations of the platform and disk functions in the project */
#include "platform.h"
#include "storage.h"
#include "sd_card.h"

/* Example: Mapping of physical drive number for each drive */
// #define DEV_FLASH	0	/* Map FTL to physical drive 0 */
// #define DEV_MMC		1	/* Map MMC/SD card to physical drive 1 */
// #define DEV_USB		2	/* Map USB MSD to physical drive 2 */

#define DEV_SDCARD 0

static HAL_SD_CardInfoTypeDef sd_info;
static HAL_SD_CardCIDTypeDef sd_cid;
/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS stat;
	int result;

	switch (pdrv) {
		case DEV_SDCARD: {
			if(SD_Exist(&hsd1) < 0)
				return STA_NODISK;
			if(!sd_cid.ManufacturerID)
				return STA_NOINIT;

			return RES_OK;
		}
		default: {
			break;
		}
	}

	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS stat;
	int8_t ret;

	switch (pdrv) {
		case DEV_SDCARD: {
			SD_GetInfo(&hsd1, &sd_info, &sd_cid);
			if(sd_cid.ManufacturerID)
				return RES_OK;
			break;
		}
		default: {
			break;
		}
	}
	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
/*-----------------------------------------------------------------------*/

DRESULT disk_read (
	BYTE pdrv,		/* Physical drive nmuber to identify the drive */
	BYTE *buff,		/* Data buffer to store read data */
	LBA_t sector,	/* Start sector in LBA */
	UINT count		/* Number of sectors to read */
)
{
	DRESULT res;
	int8_t ret;

	switch (pdrv) {
		case DEV_SDCARD: {
			ret = SD_Read(&hsd1, buff, sector, count, 0);
			// SCB_InvalidateDCache_by_Addr(buff, count * 512);
			if(!ret)
				return RES_OK;

			break;
		}
		default: {
			break;
		}
	}

	return RES_PARERR;
}



/*-----------------------------------------------------------------------*/
/* Write Sector(s)                                                       */
/*-----------------------------------------------------------------------*/

#if FF_FS_READONLY == 0

DRESULT disk_write (
	BYTE pdrv,			/* Physical drive nmuber to identify the drive */
	const BYTE *buff,	/* Data to be written */
	LBA_t sector,		/* Start sector in LBA */
	UINT count			/* Number of sectors to write */
)
{
	DRESULT res;
	int8_t ret;

	switch (pdrv) {
		case DEV_SDCARD: {
			ret = SD_Write(&hsd1, buff, sector, count, 0);
			if(!ret)
				return RES_OK;
			break;
		}
		default: {
			break;
		}
	}

	return RES_PARERR;
}

#endif


/*-----------------------------------------------------------------------*/
/* Miscellaneous Functions                                               */
/*-----------------------------------------------------------------------*/

DRESULT disk_ioctl (
	BYTE pdrv,		/* Physical drive nmuber (0..) */
	BYTE cmd,		/* Control code */
	void *buff		/* Buffer to send/receive control data */
)
{
	DRESULT res;
	int8_t ret;

	switch (pdrv) {
		case DEV_SDCARD: {
			switch(cmd) {
				case CTRL_SYNC: {
					ret = SD_WaitReady(&hsd1, 0);
					if(!ret)
						return RES_OK;
				}
				case GET_SECTOR_COUNT: {
					if(!sd_info.LogBlockNbr)
						return RES_NOTRDY;

					*(LBA_t *)buff = sd_info.LogBlockNbr;
					return RES_OK;
				}
				case GET_SECTOR_SIZE: {
					if(!sd_info.LogBlockSize)
						return RES_NOTRDY;

					*(WORD *)buff = sd_info.LogBlockSize;
					return RES_OK;
				}
				case GET_BLOCK_SIZE: {
					if(!sd_info.LogBlockSize)
						return RES_NOTRDY;

					*(DWORD *)buff = sd_info.LogBlockSize;
					return RES_OK;
				}
				default: {
					break;
				}
			}
			break;
		}
		default:
			break;
	}

	return RES_PARERR;
}

