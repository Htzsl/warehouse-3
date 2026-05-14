

# Warehouse-3

这是一个包含51单片机（8051微控制器）学习项目的代码仓库，包含多个基础外设驱动和应用程序。

## 项目列表

### 1. DS18B20 温度传感器项目
位置：`2.DS18B20/`

使用DS18B20数字温度传感器进行温度测量，包含以下驱动：
- **onewire.c/h** - 单总线通信驱动，用于与DS18B20通信
- **Key.c/h** - 按键驱动
- **Led.c/h** - LED显示驱动
- **Seg.c/h** - 数码管显示驱动
- **Init.c/h** - 系统初始化驱动

主要功能：
- 读取DS18B20温度传感器数据
- 数码管显示温度值
- 按键控制与设置

### 2. PCF8591 ADC/DAC 项目
位置：`3.PCF8591/`

使用PCF8591芯片进行模数/数模转换，包含以下驱动：
- **iic.c/h** - I2C通信驱动
- **Key.c/h** - 按键驱动
- **Led.c/h** - LED、蜂鸣器、继电器驱动
- **Seg.c/h** - 数码管显示驱动
- **Init.c/h** - 系统初始化驱动

主要功能：
- ADC模拟信号采集
- DAC模拟信号输出
- 电压显示与控制

### 3. LED 控制项目
位置：`LED/`

最简单的LED控制示例，用于入门学习。

## 硬件环境

- **晶振频率**：12.000MHz
- **单片机**：51系列（8051/52）
- **开发环境**：Keil C51

## 驱动说明

### 通用驱动接口

```c
// 按键驱动
unsigned char Key_Read();           // 读取按键值

// LED驱动  
void Led_Disp(unsigned char addr, enable);  // LED显示控制

// 数码管驱动
void Seg_Disp(unsigned char wela, unsigned char dula, unsigned char point);  // 数码管显示

// I2C驱动
void I2CStart(void);               // I2C起始信号
void I2CStop(void);                // I2C停止信号
void I2CSendByte(unsigned char byt);  // 发送字节
unsigned char I2CReceiveByte(void);   // 接收字节
unsigned char Ad_Read(unsigned char addr);  // ADC读取
void Da_Write(unsigned char dat);     // DAC输出
```

### DS18B20 单总线驱动

```c
void Write_DS18B20(unsigned char dat);    // 写数据
unsigned char Read_DS18B20(void);        // 读数据
float Read_Temperature();                 // 读取温度
```

## 使用说明

1. 使用Keil C51打开对应的项目文件（.uvproj）
2. 编译项目生成hex文件
3. 通过编程器将hex文件烧录到51单片机
4. 连接对应外设硬件电路

## 目录结构

```
warehouse-3/
├── 2.DS18B20/          # 温度传感器项目
│   ├── Driver/         # 驱动代码
│   └── User/           # 用户程序
├── 3.PCF8591/          # AD/DA转换项目
│   ├── Driver/         # 驱动代码
│   └── User/           # 用户程序
├── LED/                # LED控制项目
└── LICENSE             # 许可证文件
```

## 注意事项

- 所有项目时钟频率为12MHz
- 按键采用软件消抖处理
- 数码管采用动态扫描显示
- I2C通信采用软件模拟方式

## 许可证

本项目基于MIT许可证开源。