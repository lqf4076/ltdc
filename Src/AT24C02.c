//

//
#include "AT24C02.h"
#include "iic.h"
#include "delay.h"

// // num: 1~8
// void AT24C02_Write(uint8_t num, uint8_t addr, uint8_t *data){
//   if(num > 0 && num < 9){
//     INIT_INTERVAL(1);
//     ENTER_INTERVAL(6,0);
//       HAL_I2C_Mem_Write(&hi2c2, 0xA0, addr, I2C_MEMADD_SIZE_8BIT, data, num, 1000);
//     EXIT_INTERVAL(6,0);
//   }
// }
//
// // num: 1~256
// void AT24C02_Read(uint8_t num, uint8_t addr, uint8_t *data) {
//   if(num > 0 && num < 257) {
//     HAL_I2C_Mem_Read(&hi2c2, 0xA0, addr, I2C_MEMADD_SIZE_8BIT, data, num, 1000);
//   }
// }

// 256K 的 EEPROM，页大小是 8 Byte，共 256 Byte，每次最多只能写一个页，多写会产生回环，读可以一次全部读出来
void AT24C02_Write_Byte(uint8_t addr, uint8_t dat) {
    IIC_Select(2);
    IIC_Start();
    if(IIC_Write_Byte(0xA0) < 0) {
        IIC_Stop();
        return;
    }
    if(IIC_Write_Byte(addr) < 0) {
        IIC_Stop();
        return;
    }
    if(IIC_Write_Byte(dat) < 0) {
        IIC_Stop();
        return;
    }
    IIC_Stop();
    delay_ms(6);
}

uint8_t AT24C02_Read_Byte(uint8_t addr) {
    uint8_t dat;

    IIC_Select(2);
    IIC_Start();
    if(IIC_Write_Byte(0xA0) < 0) {
      IIC_Stop();
      return 0;
    }
    if(IIC_Write_Byte(addr) < 0) {
        IIC_Stop();
        return 0;
    }
    IIC_Start();
    if(IIC_Write_Byte(0xA1) < 0){
        IIC_Stop();
        return 0;
    }

    dat = IIC_Read_Byte(0);

    IIC_Stop();
        return dat;
}