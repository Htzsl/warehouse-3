/* 头文件声明区 */
#include <STC15F2K60S2.H>
#include <intrins.h>
#include <Init.h>
#include <Seg.h>
#include <Key.h>
#include <Led.h>
#include <onewire.h>
#include <iic.h>

#define uchar unsigned char
#define uint unsigned int

/* 变量定义区 */
uchar Key_Val,Key_Down,Key_Up,Key_Old;//按键扫描专用变量
uchar Key_Slow_Down;//按键减速专用变量
uchar Seg_Pos;//数码管扫描专用变量
uchar Seg_Buf[8] = {10,10,10,10,10,10,10,10};//数码管显示数组
uint Seg_Slow_Down;//数码管减速专用变量
uchar Seg_Point[8] = {0,0,0,0,0,0,0,0};//小数点显示数组
uchar ucLed[8] = {0,0,0,0,0,0,0,0};//Led显示数组
float Temperatur;//温度读取
uchar Seg_Disp_Mode = 0;//0-温度显示界面 1-参数设置界面 2-DAC输出界面
uchar Set_Disp = 25;//参数设置界面展示参数
uchar Set_Control = 25;//参数设置界面实际参数
bit DAC_Mode;//0-模式1 1-模式2
float Voltage_Output;//DAC输出电压

/* 按键处理函数 */
void Key_Proc(){
	if(Key_Slow_Down)return;
	Key_Slow_Down = 1;
	
	Key_Val = Key_Read();
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
	
	switch(Key_Down){
		case 4:
			Seg_Disp_Mode++;
			if(Seg_Disp_Mode == 3){
				Seg_Disp_Mode = 0;
			}
			if(Seg_Disp_Mode == 2){
				Set_Control = Set_Disp;
			}
			if(Seg_Disp_Mode == 1){
				Set_Disp = Set_Control;
			}
			break;
		case 8:
			if(Seg_Disp_Mode == 1){
				Set_Disp--;
				if(Set_Disp == 255)
					Set_Disp = 0;
			}
			break;
		case 9:
			if(Seg_Disp_Mode == 1){
				Set_Disp++;
				if(Set_Disp == 100)
					Set_Disp = 99;
			}
			break;
		case 5:
			DAC_Mode ^= 1;
			break;
	}
}
/* 信息处理函数 */
void Seg_Proc(){
	if(Seg_Slow_Down)return;
	Seg_Slow_Down = 1;
	
	Temperatur = Rd_Temperature();

	switch(Seg_Disp_Mode){
		case 0:
			Seg_Buf[0] = 11;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = (uchar)(Temperatur) /10 %10;
			Seg_Buf[5] = (uchar)(Temperatur) %10;
			Seg_Buf[6] = (uint)(Temperatur *10) %10;
			Seg_Buf[7] = (uint)(Temperatur *100) %10;
		  Seg_Point[5] = 1;
			break;
		case 1:
			Seg_Buf[0] = 12;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = 10;
			Seg_Buf[6] = Set_Disp /10 %10;
			Seg_Buf[7] = Set_Disp %10;
		  Seg_Point[5] = 0;
			break;
		case 2:
			Seg_Buf[0] = 13;
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = 10;
			Seg_Buf[5] = (uchar)Voltage_Output % 10;
			Seg_Buf[6] = (uint)(Voltage_Output *100) /10 %10;
			Seg_Buf[7] = (uint)(Voltage_Output *100) %10;
		  Seg_Point[5] = 1;			
			break;
	}
}
/* 其他处理函数 */
void Led_Proc(){
	if(DAC_Mode == 0){//模式1
		if(Temperatur < Set_Control){
			Voltage_Output = 0;
		}
		else
			Voltage_Output = 5;
	}
	else{
		if(Temperatur <= 20){
			Voltage_Output = 1;
		}
		if(Temperatur >= 40)
			Voltage_Output = 4;
		else{
			Voltage_Output = 0.15*(Temperatur - 20) + 1;
		}
	}
	Da_Write(Voltage_Output * 51);

	ucLed[0] = DAC_Mode ? 0 : 1;
	if(Seg_Disp_Mode == 0)
		ucLed[1] = 1;
	else
		ucLed[1] = 0;		
	if(Seg_Disp_Mode == 1)
		ucLed[2] = 1;
	else
		ucLed[2] = 0;
	if(Seg_Disp_Mode == 2)
		ucLed[3] = 1;
	else
		ucLed[3] = 0;
	
}
/* 定时器0初始化函数 */
void Timer0Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0x7F;		//定时器时钟12T模式
	TMOD &= 0xF0;		//设置定时器模式
	TL0 = 0x18;		//设置定时初始值
	TH0 = 0xFC;		//设置定时初始值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
	EA = 1;
	ET0 = 1;
}

/* 定时器0服务函数 */
void Timer0Server() interrupt 1
{
	if(++Key_Slow_Down == 10)Key_Slow_Down = 0;
	if(++Seg_Slow_Down == 500)Seg_Slow_Down = 0;
	if(++Seg_Pos == 8)Seg_Pos = 0;
	Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos],Seg_Point[Seg_Pos]);
	Led_Disp(Seg_Pos,ucLed[Seg_Pos]);

}

/* 延时函数 */
void Delay750ms()		//@12.000MHz
{
	unsigned char i, j, k;

	_nop_();
	_nop_();
	i = 35;
	j = 51;
	k = 182;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

/* Main */
void main(){
	Rd_Temperature();
	Delay750ms();
	System_Init();
	Timer0Init();
	while(1){
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}
}

