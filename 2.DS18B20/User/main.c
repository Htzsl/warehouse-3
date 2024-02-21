/* 头文件引用区 */
#include <STC15F2K60S2.H>
#include <Init.h>
#include <Key.h>
#include <Led.h>
#include <Seg.h>
#include "onewire.h"

/* 变量声明区 */
uchar Key_Val,Key_Down,Key_Up,Key_Old;
uchar Key_Slow_Down;
uchar Seg_Buf[8] = {10,10,10,10,10,10,10,10};
uchar Seg_Point[8] = {0,0,0,0,0,0,0,0};
uchar Seg_Pos;
uint Seg_Slow_Down;
uchar ucLed[8] = {0,0,0,0,0,0,0,0};
float Temperature;
uchar Seg_Mode;//0为温度显示界面，1为温度设置界面
uchar Data_Set_Fake[2] = {30,20};//参数设置界面的显示数组
uchar Data_Set_Real[2] = {30,20};//参数设置界面的控制数组
uchar Data_Set_Index;//闪烁索引 0为tmax 1为tmin
uint Timer500Ms;//闪烁500毫秒
bit Seg_Star;//闪烁标志位
uint Key500Ms;//键盘500毫秒
uchar Q_Key_Flag;//快速按键标志位
uchar Led_Pwm;
uchar level;

/* 键盘处理函数 */
void Key_Proc(){
	if(Key_Slow_Down)return;
	Key_Slow_Down = 1;
	
	Key_Val = Key_Read();
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
	
	if(Seg_Mode == 1){
		if(Key_Down == 14 || Key_Down == 15){
			Q_Key_Flag = 1;
		}	
	}

	if(Key500Ms < 500){
		if(Key_Up == 14){
			Q_Key_Flag = 0;
			Key500Ms = 0;
			if(++Data_Set_Fake[Data_Set_Index] == 71)
				Data_Set_Fake[Data_Set_Index] = 10;
		}
		if(Key_Up == 15){
			Q_Key_Flag = 0;
			Key500Ms = 0;
			if(--Data_Set_Fake[Data_Set_Index] == 9)
				Data_Set_Fake[Data_Set_Index] = 70;		
		}
	}
	else{
		if(Key_Old == 14){
			if(++Data_Set_Fake[Data_Set_Index] == 71)
				Data_Set_Fake[Data_Set_Index] = 10;			
		}
		if(Key_Old == 15){
			if(--Data_Set_Fake[Data_Set_Index] == 9)
				Data_Set_Fake[Data_Set_Index] = 70;				
		}
		if(Key_Up == 14 || Key_Up == 15){
			Q_Key_Flag = 0;
			Key500Ms = 0;		
		}
	}
	
	switch(Key_Down){
		case 12:
			Data_Set_Index = 0;
			if(++Seg_Mode == 2)Seg_Mode = 0;
			if(Seg_Mode == 0)//从设置界面返回
			{
				if(Data_Set_Fake[0] > Data_Set_Fake[1]){
					Data_Set_Real[0] = Data_Set_Fake[0];
					Data_Set_Real[1] = Data_Set_Fake[1];				
				}
				else{
					Data_Set_Fake[0] = 30;
					Data_Set_Fake[1] = 20;
				}
			}
			if(Seg_Mode == 1)//进入设置界面
			{
				Data_Set_Fake[0] = Data_Set_Real[0];
				Data_Set_Fake[1] = Data_Set_Real[1];
			}
			break;
		case 13:
			if(++Data_Set_Index == 2)Data_Set_Index = 0;
			break;
		case 16:
			Seg_Mode = 0;
			Data_Set_Fake[0] = Data_Set_Real[0] = 30;
			Data_Set_Fake[1] = Data_Set_Real[1] = 20;
			Data_Set_Index = 0;
			break;
	}
	
}

/* 信息处理函数 */
void Seg_Proc(){
	if(Seg_Slow_Down)return;
	Seg_Slow_Down = 1;
	
	Temperature = Read_Temperature();

	switch(Seg_Mode){
		case 0:
			Seg_Buf[0] = 11;//c
			Seg_Buf[1] = 10;
			Seg_Buf[2] = 10;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = (uchar)Temperature / 10 % 10;
			Seg_Buf[5] = (uchar)Temperature % 10;
			Seg_Buf[6] = (uint)(Temperature*10) % 10;		
			Seg_Buf[7] = 11;//c
			Seg_Point[5] = 1;
			break;
		case 1:
			Seg_Point[5] = 0;
			Seg_Buf[0] = 12;//p
			Seg_Buf[3] = Data_Set_Fake[0] / 10 % 10;
			Seg_Buf[4] = Data_Set_Fake[0] % 10;
			Seg_Buf[5] = 13;//-
			Seg_Buf[6] = Data_Set_Fake[1] / 10 % 10;
			Seg_Buf[7] = Data_Set_Fake[1] % 10;
		
			Seg_Buf[3*(Data_Set_Index+1)] = Seg_Star ? Data_Set_Fake[Data_Set_Index] / 10 % 10 : 10;
			Seg_Buf[3*(Data_Set_Index+1)+1] = Seg_Star ? Data_Set_Fake[Data_Set_Index] % 10 : 10;	
		
			break;
	}
}

/* 其他处理函数 */
void Led_Proc(){
	if(Temperature > Data_Set_Real[0]){
		level = 4;
		ucLed[0] = 1;
	}
	else{
		ucLed[0] = 0;
	}
	if(Temperature <= Data_Set_Real[0] && Temperature >= Data_Set_Real[1]){
		level = 8;
		ucLed[1] = 1;
	}
	else{
		ucLed[1] = 0;
	}
	if(Temperature < Data_Set_Real[1]){
		level = 12;
		ucLed[2] = 1;	
	}
	else{
		ucLed[2] = 0;	
	}
		
		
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
	ET0 = 1;
	EA = 1;
}

/* 定时器0服务函数 */
void Timer0Server () interrupt 1{
	if(++Key_Slow_Down == 10)Key_Slow_Down = 0;
	if(++Seg_Slow_Down == 500)Seg_Slow_Down = 0;
	if(++Seg_Pos == 8)Seg_Pos = 0;
	Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos],Seg_Point[Seg_Pos]);
	Led_Disp(Seg_Pos,ucLed[Seg_Pos]);
	if(++Timer500Ms == 500){
		Timer500Ms = 0;
		Seg_Star ^= 1;
	}
	if(Q_Key_Flag == 1){
		if(++Key500Ms == 600)
			Key500Ms = 600;
	}
	if(++Led_Pwm == 12)Led_Pwm = 12;
	if(Led_Pwm < level)
		Led_Disp(Seg_Pos,ucLed[Seg_Pos]);
	else
		Led_Disp(Seg_Pos,0);
}

/* 延时函数 */
void Delay750ms()		//@12.000MHz
{
	unsigned char i, j, k;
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


void main(){
	Read_Temperature();
	Delay750ms();
	System_Init();
	Timer0Init();
	while(1){
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}

}
