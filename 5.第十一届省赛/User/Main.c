/* 头文件声明区 */
#include <STC15F2K60S2.H>
#include <intrins.h>
#include <Init.h>
#include <Key.h>
#include <Seg.h>
#include <Led.h>
#include <onewire.h>
#include <iic.h>

#define uchar unsigned char
#define uint unsigned int

/* 变量定义区 */
uchar Key_Val,Key_Down,Key_Up,Key_Old;//键盘处理专用变量
uchar Key_Slow_Down;//键盘减速专用变量
uchar Seg_Pos;//数码管处理专用变量
uchar Seg_Buf[8] = {10,10,10,10,10,10,10,10};//数码管显示数组
uchar Seg_Point[8] = {0,0,0,0,0,0,0,0};//小数点显示数组
uint Seg_Slow_Down;//数码管减速专用变量
uchar ucLed[8] = {0,0,0,0,0,0,0,0};//Led显示数组
uchar Seg_Disp_Mode;//0-数据界面 1-参数界面
float temperature;//温度采集
uchar Temperature_Set_Disp[2] = {30,20};//参数显示数组
uchar Temperature_Set_Control[2] = {30,20};//参数设置数组
uchar Temperature_Set_Index = 1;//默认指向Tmin
float Voltage_Output;//da输出专用变量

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
			Seg_Disp_Mode++;
			if(Seg_Disp_Mode == 1){
				Temperature_Set_Index = 1;
				Temperature_Set_Disp[0] = Temperature_Set_Control[0];
				Temperature_Set_Disp[1] = Temperature_Set_Control[1];
			}
			if(Seg_Disp_Mode == 2){
				if(Temperature_Set_Disp[0] > Temperature_Set_Disp[1]){
					Temperature_Set_Control[0] = Temperature_Set_Disp[0];
					Temperature_Set_Control[1] = Temperature_Set_Disp[1];
					ucLed[3] = 0;
				}
				else{
					Temperature_Set_Disp[0] = 30;
					Temperature_Set_Disp[1] = 20;
					ucLed[3] = 1;
				}
				Seg_Disp_Mode = 0;
			}		
			break;
		case 5:
			if(--Temperature_Set_Index == 255)Temperature_Set_Index = 1;
			break;
		case 6:
			if(Seg_Disp_Mode == 1){
				if(++Temperature_Set_Disp[Temperature_Set_Index] == 100)
					Temperature_Set_Disp[Temperature_Set_Index] = 99;		
			}
			break;
		case 7:
			if(Seg_Disp_Mode == 1){
				if(--Temperature_Set_Disp[Temperature_Set_Index] == 255)
					Temperature_Set_Disp[Temperature_Set_Index] = 0;		
			}			
			break;
	}

}

/* 数码管处理函数 */
void Seg_Proc(){
	uchar i;//用于for循环
	if(Seg_Slow_Down)return;
	Seg_Slow_Down = 1;	
	
	temperature = Read_Temperature();
	
	switch(Seg_Disp_Mode){
		case 0:
			Seg_Buf[0] = 11;//c
			Seg_Buf[1] = Seg_Buf[2] = Seg_Buf[3] = Seg_Buf[4] = Seg_Buf[5] = 10;
			Seg_Buf[6] = (uchar)temperature /10 %10;
			Seg_Buf[7] = (uchar)temperature %10;
			break;
		case 1:
			Seg_Buf[0] = 12;//p
			Seg_Buf[1] = Seg_Buf[2] = 10;
			Seg_Buf[5] = 10;
				for(i=0;i<2;i++){
					Seg_Buf[3*(i+1)] = Temperature_Set_Disp[i] /10 %10;
					Seg_Buf[3*(i+1)+1] = Temperature_Set_Disp[i] %10;
				}	
			break;
	}
	
}

/* 其他处理函数 */
void Led_Proc(){
	if(temperature > Temperature_Set_Control[0]){
		Voltage_Output = 4;
	}	
	if(temperature < Temperature_Set_Control[1]){
		Voltage_Output = 2;
	}
	else{
		Voltage_Output = 3;
	}
	Da_Write(Voltage_Output * 51);
	ucLed[0] = (temperature > Temperature_Set_Control[0]);
	ucLed[1] = ((temperature >= Temperature_Set_Control[1]) && (temperature <= Temperature_Set_Control[0]));
	ucLed[2] = (temperature < Temperature_Set_Control[1]);
	
	
	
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
void Timer0Server() interrupt 1{
	if(++Key_Slow_Down == 10)Key_Slow_Down = 0;
	if(++Seg_Slow_Down == 500)Seg_Slow_Down = 0;	
	if(++Seg_Pos == 8)Seg_Pos = 0;
	Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos],Seg_Point[Seg_Pos]);
	Led_Disp(Seg_Pos,ucLed[Seg_Pos]);

}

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
	System_Init();
	Timer0Init();
	Read_Temperature();
	Delay750ms();
	while(1){
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}
}