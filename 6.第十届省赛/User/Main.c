/* 头文件声明区 */
#include <STC15F2K60S2.H>
#include "Init.h"
#include "Seg.h"
#include "Key.h"
#include "Led.h"
#include "iic.h"

#define uchar unsigned char
#define uint unsigned int

/* 变量声明区 */
uchar Key_Val,Key_Old,Key_Down,Key_Up;
uchar Key_Slow_Down;
uchar Seg_Pos;
uint Seg_Slow_Down;
uchar Seg_Buf[8] = {10,10,10,10,10,10,10,10};
uchar Seg_Point[8] = {0,0,0,0,0,0,0,0};
uchar ucLed[8] = {0,0,0,0,0,0,0,0};
uint Freq;//测频率
uint Timer1000Ms;//1s标志位
bit Seg_Disp_Mode;//0-频率显示界面 1-电压显示界面
bit Da_Mode;//0-Voltage_Output = 2, 1-Voltage_Output = Voltage
bit Seg_Control_Mode;//0-开启 1-关闭
bit Led_Control_Mode;//0-开启 1-关闭
float Voltage;//Ad输出电压
float Voltage_Output;//Da输入电压

/* 键盘处理函数 */
void Key_Proc(){
	if(Key_Slow_Down)return;
	Key_Slow_Down = 1;
	
	Key_Val = Key_Read();
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;

	switch(Key_Down){
		case 4:
			Seg_Disp_Mode ^= 1;
			break;
		case 5:
			Da_Mode ^= 1;
			break;
		case 6:
			Seg_Control_Mode ^= 1;
			break;
		case 7:
			Led_Control_Mode ^= 1;
			break;
	}
	
}
/* 数码管处理函数 */
void Seg_Proc(){
	uchar Seg_Black = 2;//高位熄灭专用变量
	if(Seg_Slow_Down)return;
	Seg_Slow_Down = 1;
	
	Voltage = Ad_Read(0x43) / 51.0;
	if(Da_Mode == 0)
		Voltage_Output = 2;
	else
		Voltage_Output = Voltage;
	
	if(Seg_Disp_Mode == 0){
		Seg_Buf[0] = 11;//11F
		Seg_Buf[1] = 10;
		Seg_Buf[2] = Freq / 100000 % 10;
		Seg_Buf[3] = Freq / 10000 % 10;
		Seg_Buf[4] = Freq / 1000 % 10;
		Seg_Buf[5] = Freq / 100 % 10;
		Seg_Buf[6] = Freq / 10 % 10;
		Seg_Buf[7] = Freq % 10;
		Seg_Point[5] = 0;
		while(Seg_Buf[Seg_Black] == 0){
			Seg_Buf[Seg_Black] = 10;
			if(++Seg_Black == 7)break;
		}
	}
	
	if(Seg_Disp_Mode == 1){
		Seg_Buf[0] = 12;//12u
		Seg_Buf[1] = Seg_Buf[2] = Seg_Buf[3] = Seg_Buf[4] = 10;
		Seg_Buf[5] = (uchar)Voltage % 10;
		Seg_Buf[6] = (uint)(Voltage * 100)/ 10 % 10;
		Seg_Buf[7] = (uint)(Voltage * 100)  % 10;
		Seg_Point[5] = 1;
	}
	
	
}

/* 其他处理函数 */
void Oth_Proc(){
	Da_Write(Voltage_Output * 51);
	
	ucLed[0] = Seg_Disp_Mode;
	ucLed[1] = !Seg_Disp_Mode;
	ucLed[2] = (Voltage >= 1.5 && Voltage < 2.5) || (Voltage >=3.5);
	ucLed[3] = (Freq >= 1000 && Freq < 5000) || (Freq >= 100000);
	ucLed[4] = Da_Mode;
	
}
/* 计时器0初始化函数 */
void Timer0Init(void)		//0毫秒@12.000MHz
{
	AUXR &= 0x7F;		//定时器时钟12T模式
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x05;
	TL0 = 0x00;		//设置定时初始值
	TH0 = 0x00;		//设置定时初始值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
}

/* 计时器1初始化函数 */
void Timer1Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;		//定时器时钟12T模式
	TMOD &= 0x0F;		//设置定时器模式
	TL1 = 0x18;		//设置定时初始值
	TH1 = 0xFC;		//设置定时初始值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时
	ET1 = 1;
	EA = 1;
}

/* 计时器1服务函数 */
void Timer1Server() interrupt 3{
	if(++Key_Slow_Down == 10)Key_Slow_Down = 0;
	if(++Seg_Slow_Down == 500)Seg_Slow_Down = 0;
	if(++Seg_Pos == 8)Seg_Pos = 0;
	if(Seg_Control_Mode == 0)
		Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos],Seg_Point[Seg_Pos]);
	else
		Seg_Disp(Seg_Pos,10,0);
	if(Led_Control_Mode == 0)
		Led_Disp(Seg_Pos,ucLed[Seg_Pos]);
	else
		Led_Disp(Seg_Pos,0);
	if(++Timer1000Ms == 1000){
		Timer1000Ms = 0;
		Freq = (TH0<<8) | TL0;
		TH0 = TL0 = 0;
	}
	
}
/* Main */
void main(){
	System_Init();
	Timer0Init();
	Timer1Init();
	while(1){
		Key_Proc();
		Seg_Proc();
		Oth_Proc();
	}
}