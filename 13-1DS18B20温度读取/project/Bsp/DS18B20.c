#include "DS18B20.h"

void DS18B20_Init(void)
{
    OneWire_Init();
}

// 启动 DS18B20 的温度转换
void DS18B20_ConvertTemperature(void)
{
    OneWire_Init();
    OneWire_WriteByte(DS18B20_SKIP_ROM); // 跳过 ROM
    OneWire_WriteByte(DS18B20_CONVERT_T); // 启动温度转换
}

// 读取 DS18B20 的温度值，返回摄氏度
float DS18B20_ReadTemperature(void)
{
    unsigned char temp_lsb, temp_msb;
    short temp_raw;
    float temperature;

    OneWire_Init();
    OneWire_WriteByte(DS18B20_SKIP_ROM); // 跳过 ROM
    OneWire_WriteByte(DS18B20_READ_T);   // 读取温度寄存器

    temp_lsb = OneWire_ReadByte(); // 读取温度低字节
    temp_msb = OneWire_ReadByte(); // 读取温度高字节

    temp_raw = (temp_msb << 8) | temp_lsb; // 合并为 16 位原始温度值

    // 将原始温度值转换为摄氏度
    temperature = (float)temp_raw / 16.0;

    return temperature;
}