/* 头文件声明区 */
#include <REGX52.H>//单片机寄存器专用头文件
#include <Key.h>//按键底层驱动专用头文件
#include <Seg.h>//数码管底层驱动专用头文件
#define uchar unsigned char
#define uint unsigned int

/* 变量声明区 */
unsigned char Key_Val,Key_Down,Key_Old;//按键专用变量
unsigned char Key_Slow_Down;//按键减速专用变量
unsigned char Seg_Buf[6] = {10,10,10,10,10,10};//数码管显示数据存放数组
unsigned char Seg_Pos;//数码管扫描专用变量
unsigned int Seg_Slow_Down;//数码管减速专用变量
uchar mode=0;//模式0显示为1 - - - 30（15/60） 模式1显示为1 - - - 30（15/60）
uchar flag=0;
uchar led_flag=0;
uchar Time=30;
uint Time1000ms=0;
uint Time500ms=0;
uchar Set_Time[3]={15,30,60};
uchar i=1;


/* 键盘处理函数 */
void Key_Proc()
{
	if(Key_Slow_Down) return;
	Key_Slow_Down = 1;//键盘减速程序

	Key_Val = Key_Read();//实时读取键码值
	Key_Down = Key_Val & (Key_Old ^ Key_Val);//捕捉按键下降沿
	Key_Old = Key_Val;//辅助扫描变量
  
	switch(Key_Down){
		case 1:
			if(mode==0){
				flag=1;
			}
			break;
		case 3:
			mode^=1;
			break;
		case 4:
			if(mode==1){
				i+=1;
				if(i==3)i=0;
			}
			break;
		case 2:
			if(mode==0){
				Time=Set_Time[i];	
			}	
			break;
	}
}

/* 信息处理函数 */
void Seg_Proc()
{
	if(Seg_Slow_Down) return;
	Seg_Slow_Down = 1;//数码管减速程序
	
	Seg_Buf[0]=mode+1;
	if(mode==0){
		Seg_Buf[4]=Time/10%10;
		Seg_Buf[5]=Time%10;
	}
}

/* 其他显示函数 */
void Led_Proc()
{
	if(mode==1){
		if(led_flag==0){
			Seg_Buf[4]=Set_Time[i]/10%10;
			Seg_Buf[5]=Set_Time[i]%10;
		}
		else{
			Seg_Buf[4]=10;
			Seg_Buf[5]=10;
		}
	}
	if(Time==0){
		P1=0x00;
		P2_3=0;
	}
	else{
		P1=0xff;
		P2_3=1;
	}
}

/* 定时器0中断初始化函数 */
void Timer0Init(void)		//1毫秒@12.000MHz
{
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x01;		//设置定时器模式
	TL0 = 0x18;		//设置定时初始值
	TH0 = 0xFC;		//设置定时初始值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
	ET0 = 1;        //定时器0中断打开
	EA = 1;         //总中断打开
}

/* 定时器0中断服务函数 */
void Timer0Server() interrupt 1
{
 	TL0 = 0x18;		//设置定时初始值
	TH0 = 0xFC;		//设置定时初始值   
	if(++Key_Slow_Down == 10) Key_Slow_Down = 0;//键盘减速专用
	if(++Seg_Slow_Down == 500) Seg_Slow_Down = 0;//数码管减速专用
	if(++Seg_Pos == 6) Seg_Pos = 0;//数码管显示专用
		Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos]);
	if(flag==1){
		if(++Time1000ms==1000){
			Time1000ms=0;
			Time--;
			if(Time==255)Time=0;
		}
	}
		if(++Time500ms==500){
			Time500ms=0;
			led_flag++;
			if(led_flag==2)led_flag=0;
		}
}

/* Main */
void main()
{
	Timer0Init();
	while (1)
	{
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}
}