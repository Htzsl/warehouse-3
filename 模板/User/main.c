//头文件声明
#include <REGX52.H>
#include <Key.h>
#include <Seg.h>
#define uchar unsigned char
#define uint unsigned int

//变量声明
uchar Key_Val,Key_Down,Key_Up,Key_Old;//按键专用变量
uchar Key_Slow_Down=0;//按键减速专用变量
uint Seg_Slow_Down=0;//数码管减速专用变量
uchar Seg_Buf[6]={10,10,10,10,10,10};//数码管显示数据存放数组
uchar Seg_Pos=0;//数码管扫描专用变量

//按键处理函数
void Key_Proc(){
	if(Key_Slow_Down)return;
	Key_Slow_Down=1;//键盘减速程序
	
	Key_Val=Key_Read();//实时读取键码值
	Key_Down=Key_Val&(Key_Val^Key_Old);//捕捉按键下降沿
	Key_Up=~Key_Val&(Key_Val^Key_Old);//捕捉按键上升沿
	Key_Old=Key_Val;//辅助扫描变量
	
	switch(Key_Down){
		
	}
}

//数码管处理函数
void Seg_Proc(){
	if(Seg_Slow_Down)return;
	Seg_Slow_Down=0;//数码管减速程序
	
}

//其他处理函数
void Led_Proc(){
	
}

//定时器初始化函数
void Timer0Init(void)		//1毫秒@12.000MHz
{
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x01;		//设置定时器模式
	TL0 = 0x18;		//设置定时初始值
	TH0 = 0xFC;		//设置定时初始值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
	ET0=1;//定时器0中断打开
	EA=1;//总中断打开
}

//定时器服务函数
void Timer0Server() interrupt 1{
	TL0 = 0x18;		//设置定时初始值
	TH0 = 0xFC;		//设置定时初始值
	if(++Key_Slow_Down==10)Key_Slow_Down=0;//键盘减速专用
	if(++Seg_Slow_Down==500)Seg_Slow_Down=0;//数码管减速专用
	if(++Seg_Pos==6)Seg_Pos=0;//数码管显示专用
	Seg_Display(Seg_Pos,Seg_Buf[Seg_Pos]);
}

//主函数
void main(){
	Timer0Init();
	while(1){
		//在此处编写程序
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}
}