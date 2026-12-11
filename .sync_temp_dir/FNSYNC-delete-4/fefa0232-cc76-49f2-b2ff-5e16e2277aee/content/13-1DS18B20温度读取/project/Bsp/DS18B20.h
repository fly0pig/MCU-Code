#ifndef __DS18B20_H__
#define __DS18B20_H__

#include <STC12C5A60S2.H>
#include "OneWire.h"

#define DS18B20_SKIP_ROM 0xCC // 跳过 ROM 命令
#define DS18B20_CONVERT_T 0x44 // 启动温度转换
#define DS18B20_READ_T 0xBE // 读取温度寄存器
#define DS18B20_WRITE_SCRATCHPAD 0x4E // 写入暂存器
#define DS18B20_READ_SCRATCHPAD 0xBE // 读取暂存器
#define DS18B20_COPY_SCRATCHPAD 0x48 // 复制暂存器到 EEPROM
#define DS18B20_RECALL_EEPROM 0xB8 // 从 EEPROM 读取到暂存器
#define DS18B20_READ_POWER_SUPPLY 0xB4 // 读取电源模式


// 初始化 DS18B20
void DS18B20_Init(void);
// 启动 DS18B20 的温度转换
void DS18B20_ConvertTemperature(void);
// 读取 DS18B20 的温度值，返回摄氏度
float DS18B20_ReadTemperature(void);


#endif