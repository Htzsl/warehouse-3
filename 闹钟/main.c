//定义区
#include <REGX52.H>
#include "keg.h"
#include "seg.h"
#define uchar unsigned char
#define uint unsigned int
	
uchar Key_Val,Key_Down,Key_Up,Key_Old;
uchar Key_Slow_Down=0;
uchar	Seg_Pos=0;
uint Seg_Slow_Down=0;
uchar Seg_Buf[6]={10,10,10,10,10,10};
uchar Clock_Flag=0;//0为时钟显示，1为时钟设置，2为闹钟设置
uchar Clock_Dis[3]={23,59,55};//时钟显示数组
uchar Clock_Set[3]={0};//时钟设置数组
uint Timer1000Ms=0;//1000ms标志位
uchar Seg_Point[6]={0,1,0,1,0,1};//小数点标志位
uint Timer500Ms=0;//500ms标志位
uchar Clock_Index;//指针，0为小时，1为分钟，2为秒
bit Seg_Flag=1;//闪烁标志位
uchar Alarm_Set[3]={0};//闹钟设置数组
bit Alarm_Flag=1;//闹钟标志位，1开0关
uchar Alarm_Arr_Flag=0;//闹钟到达标志位，1到达时间，0未到
uchar Led;


void Key_Proc(){
	uchar i=0;
	if(Key_Slow_Down)return;
	Key_Slow_Down=1;
	
	Key_Val=Key_Read();
	Key_Down=Key_Val & (Key_Old^Key_Val);
	Key_Up=~Key_Val & (Key_Old^Key_Val);
	Key_Old=Key_Val;
	
	if(Key_Down){
		Alarm_Arr_Flag=0;
	}
	switch(Key_Down){
		case 1:
			Clock_Index=0;
			for(i=0;i<3;i++){
				Clock_Set[i]=Clock_Dis[i];
			}
			Clock_Flag=1;
			break;
		case 2:
			Clock_Index=0;
			Clock_Flag=2;
			break;
		case 3:
			Clock_Index++;
			if(Clock_Index==3){
				Clock_Index=0;
			}
			break;
		case 4:
			Alarm_Flag^=1;
			break;
		case 5:
			if(Clock_Flag==1){
				Clock_Set[Clock_Index]++;
				if(Clock_Set[Clock_Index]==(Clock_Index==0?24:60)){
					Clock_Set[Clock_Index]=0;
				}
			}
			if(Clock_Flag==2){
				Alarm_Set[Clock_Index]++;
				if(Alarm_Set[Clock_Index]==(Clock_Index==0?24:60)){
					Alarm_Set[Clock_Index]=0;
				}
			}			
			
			break;
		case 6:
			if(Clock_Flag==1){
				Clock_Set[Clock_Index]--;
				if(Clock_Set[Clock_Index]==255){
					Clock_Set[Clock_Index]=Clock_Index==0?23:59;
				}
			}
			if(Clock_Flag==2){
				Alarm_Set[Clock_Index]--;
				if(Alarm_Set[Clock_Index]==255){
					Alarm_Set[Clock_Index]=Clock_Index==0?23:59;
				}
			}
			
			break;
		case 7:
			if(Clock_Flag==1){
				for(i=0;i<3;i++){
					Clock_Dis[i]=Clock_Set[i];
				}			
			}
			
			Clock_Flag=0;
			break;
		case 8:
			for(i=0;i<3;i++){
				Alarm_Set[i]=0;
			}
			Clock_Flag=0;
			break;
	}
}

void Seg_Proc(){
	uchar i=0;
	if(Seg_Slow_Down)return;
	Seg_Slow_Down=1;
	
	switch(Clock_Flag){
		case 0:
			for(i=0;i<3;i++){
				Seg_Buf[2*i+0]=Clock_Dis[i]/10%10;
				Seg_Buf[2*i+1]=Clock_Dis[i]%10;
			}
			break;
		case 1:
			for(i=0;i<3;i++){
				Seg_Buf[2*i+0]=Clock_Set[i]/10%10;
				Seg_Buf[2*i+1]=Clock_Set[i]%10;
			}		
			Seg_Buf[2*Clock_Index+0]=Seg_Flag?Clock_Set[Clock_Index]/10%10:10;
			Seg_Buf[2*Clock_Index+1]=Seg_Flag?Clock_Set[Clock_Index]%10:10;
			break;
		case 2:
			for(i=0;i<3;i++){
				Seg_Buf[2*i+0]=Alarm_Set[i]/10%10;
				Seg_Buf[2*i+1]=Alarm_Set[i]%10;
			}		
			Seg_Buf[2*Clock_Index+0]=Seg_Flag?Alarm_Set[Clock_Index]/10%10:10;
			Seg_Buf[2*Clock_Index+1]=Seg_Flag?Alarm_Set[Clock_Index]%10:10;
			break;			
	}
}

void Led_Proc(){
	if(Alarm_Flag==1){
		if(Clock_Dis[0]==Alarm_Set[0] && Clock_Dis[1]==Alarm_Set[1] && Clock_Dis[2]==Alarm_Set[2]){
			Alarm_Arr_Flag=1;
		}
		if(Alarm_Arr_Flag==1){
			P2_3=0;
			P1=Led;
		}
		else{
		P2_3=1;
		P1=0xff;		
		}
	}
	else{
		P2_3=1;
		P1=0xff;
	}
	
}

void Timer0Init(void)		//1毫秒@12.000MHz
{
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x01;		//设置定时器模式
	TL0 = 0x18;		//设置定时初始值
	TH0 = 0xFC;		//设置定时初始值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
	ET0=1;
	EA=1;
}

void Timer0Sever() interrupt 1{
	TL0 = 0x18;		//设置定时初始值
	TH0 = 0xFC;		//设置定时初始值
	if(++Key_Slow_Down==10)Key_Slow_Down=0;
	if(++Seg_Slow_Down==500)Seg_Slow_Down=0;
	if(++Seg_Pos==6)Seg_Pos=0;
	Seg_Display(Seg_Pos,Seg_Buf[Seg_Pos],Seg_Point[Seg_Pos]);
	
	Timer1000Ms++;
	if(Timer1000Ms==1000){
		Timer1000Ms=0;
		Clock_Dis[2]++;
		if(Clock_Dis[2]==60){
			Clock_Dis[2]=0;
			Clock_Dis[1]++;
			if(Clock_Dis[1]==60){
				Clock_Dis[1]=0;
				Clock_Dis[0]++;
				if(Clock_Dis[0]==24){
					Clock_Dis[0]=0;
				}
			}
		}
	}
	
	Timer500Ms++;
	if(Timer500Ms==500){
		Timer500Ms=0;
		Seg_Flag^=1;
		if(Clock_Dis[0]>=12)
			Led^=0xf0;
		else{
			Led^=0x0f;
		}
	}
}

void main(){
	Timer0Init();
	while(1){
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}
}