/* 头文件声明区 */
#include <STC15F2K60S2.H>
#include <Init.h>
#include <Seg.h>
#include <Led.h>
#include <Key.h>
#include <ds1302.h>
#include <onewire.h>

#define uchar unsigned char
#define uint unsigned int

/* 变量声明区 */
uchar Key_Val,Key_Down,Key_Old,Key_Up;
uchar Key_Slow_Down;
uchar Seg_Buf[8] = {10,10,10,10,10,10,10,10};
uchar Seg_Pos;
uchar Seg_Point[8] = {0,0,0,0,0,0,0,0};
uint Seg_Slow_Down;
uchar Led_Buf[8] = {0,0,0,0,0,0,0,0};
uchar ucTime_Set[3] = {23,59,50};//时钟设置数组，初始化为23：59：50
uchar ucTime_Read[3];//时钟读取数组
uchar ucTime_Read_Set[3] = {0,0,0};
uchar temperature;//温度读取
uchar Seg_Disp_Mode;//0-时钟显示 1-闹钟显示 2-温度显示
uchar Alarm_Disp[3] = {0,0,0};//闹钟显示数组
uchar Alarm_Control[3] = {0,0,0};//闹钟控制数组
uchar Seg_Index;//0-正常显示 1-hour 2-min 3-second
uint Timer1000Ms;//1s标志位
bit Star_Flag;//Seg闪烁标志位
uchar Timer200Ms;//0.2s标志位
bit Beep_Flag;//0-没到时间 1-到时间
bit Led_Star_Flag;//Led闪烁标志位


/* 键盘处理函数 */
void Key_Proc(){
	uchar i;
	if(Key_Slow_Down)return;
	Key_Slow_Down = 1;
	
	Key_Val = Key_Read();
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
	
	if(Beep_Flag){
		if(Key_Down >= 4 && Key_Down <= 19){
			Beep_Flag = 0;
			Led_Star_Flag = 0;
			Led_Buf[0] = 0;
		}
	}
	
	
	if(Seg_Index == 0){
		if(Key_Old == 4)
			Seg_Disp_Mode = 2;
		else
			Seg_Disp_Mode = 0;				
	}
	
	switch(Key_Down){
		case 7:
			if(Seg_Disp_Mode == 0)
				if(++Seg_Index == 4)Seg_Index = 0;		
			break;
		case 6:		
			if(Seg_Disp_Mode == 1){
				if(++Seg_Index == 4)Seg_Index = 0;	
				if(Seg_Index == 0){
					Seg_Disp_Mode = 0;
				}
			}
			else if(Seg_Disp_Mode == 0)
				Seg_Disp_Mode = 1;
			break;
		case 5:
			if(Seg_Index != 0){
				if(Seg_Disp_Mode == 0){//修改时钟
					switch(Seg_Index){
						case 1:
							if(++ucTime_Read_Set[0] >= 25)
								ucTime_Read_Set[0] = 23;
							break;
						case 2:
							if(++ucTime_Read_Set[1] >= 61)
								ucTime_Read_Set[1] = 59;							
							break;
						case 3:
							if(++ucTime_Read_Set[2] >= 61)
								ucTime_Read_Set[2] = 59;									
							break;
					}	
				for(i=0;i<3;i++){
					ucTime_Read[i] = ucTime_Read_Set[i];
					ucTime_Set[i] = ucTime_Read_Set[i];
				}
					Set_Rtc(ucTime_Set);
				}
				if(Seg_Disp_Mode == 1){//修改闹钟
					switch(Seg_Index){
						case 1:
							if(++Alarm_Control[0] >= 25)
								Alarm_Control[0] = 24;
							break;
						case 2:
							if(++Alarm_Control[1] >= 61)
								Alarm_Control[1] = 60;							
							break;
						case 3:
							if(++Alarm_Control[2] >= 61)
								Alarm_Control[2] = 60;									
							break;
					}					
				}				
				
			}
			break;
		case 4:
			if(Seg_Index != 0){
				if(Seg_Disp_Mode == 0){//修改时钟
					switch(Seg_Index){
						case 1:
							if(--ucTime_Read_Set[0] >= 200)
								ucTime_Read_Set[0] = 0;
							break;
						case 2:
							if(--ucTime_Read_Set[1] >= 200)
								ucTime_Read_Set[1] = 0;							
							break;
						case 3:
							if(--ucTime_Read_Set[2] >= 200)
								ucTime_Read_Set[2] = 0;									
							break;
					}	
				for(i=0;i<3;i++){
					ucTime_Read[i] = ucTime_Read_Set[i];
					ucTime_Set[i] = ucTime_Read_Set[i];
				}
					Set_Rtc(ucTime_Set);
				}
				if(Seg_Disp_Mode == 1){//修改闹钟
					switch(Seg_Index){
						case 1:
							if(--Alarm_Control[0] >= 200)
								Alarm_Control[0] = 0;
							break;
						case 2:
							if(--Alarm_Control[1] >= 200)
								Alarm_Control[1] = 60;							
							break;
						case 3:
							if(--Alarm_Control[2] >= 200)
								Alarm_Control[2] = 60;									
							break;
					}					
				}				
				
			}
			break;
	}
	
}
/* 数码管处理函数 */
void Seg_Proc(){
	uchar i;//用于for循环
	
	if(Seg_Slow_Down)return;
	Seg_Slow_Down = 1;
	
	Read_Rtc(ucTime_Read);
	temperature = Read_Temperature();
	
	switch(Seg_Disp_Mode){
		case 0:
			if(Seg_Index == 0){
				for(i=0;i<3;i++){
					ucTime_Read_Set[i] = ucTime_Read[i];
					ucTime_Set[i] = ucTime_Read[i];
					Seg_Buf[i*3] = ucTime_Read[i] / 10 % 10;
					Seg_Buf[i*3+1] = ucTime_Read[i] % 10;
				}
				Seg_Buf[2] = 11;//11-
				Seg_Buf[5] = 11;//11-
			}			
			if(Seg_Index == 1){
				for(i=0;i<3;i++){
					Seg_Buf[i*3] = ucTime_Read_Set[i] / 10 % 10;
					Seg_Buf[i*3+1] = ucTime_Read_Set[i] % 10;
				}
				Seg_Buf[2] = 11;//11-
				Seg_Buf[5] = 11;//11-
				
				Seg_Buf[0] = Star_Flag ? 10 : ucTime_Read_Set[0] / 10 % 10;
				Seg_Buf[1] = Star_Flag ? 10 : ucTime_Read_Set[0] % 10;
			}
			if(Seg_Index == 2){
				for(i=0;i<3;i++){
					Seg_Buf[i*3] = ucTime_Read_Set[i] / 10 % 10;
					Seg_Buf[i*3+1] = ucTime_Read_Set[i] % 10;
				}
				Seg_Buf[2] = 11;//11-
				Seg_Buf[5] = 11;//11-				
				
				Seg_Buf[3] = Star_Flag ? 10 : ucTime_Read_Set[1] / 10 % 10;
				Seg_Buf[4] = Star_Flag ? 10 : ucTime_Read_Set[1] % 10;				
			}
			if(Seg_Index == 3){		
				for(i=0;i<3;i++){
					Seg_Buf[i*3] = ucTime_Read_Set[i] / 10 % 10;
					Seg_Buf[i*3+1] = ucTime_Read_Set[i] % 10;
				}
				Seg_Buf[2] = 11;//11-
				Seg_Buf[5] = 11;//11-				
				
				Seg_Buf[6] = Star_Flag ? 10 : ucTime_Read_Set[2] / 10 % 10;
				Seg_Buf[7] = Star_Flag ? 10 : ucTime_Read_Set[2] % 10;				
			}			
			break;
		case 1:
			for(i=0;i<3;i++)
				Alarm_Disp[i] = Alarm_Control[i];
			for(i=0;i<3;i++){
				Seg_Buf[i*3] = Alarm_Disp[i] / 10 % 10;
				Seg_Buf[i*3+1] = Alarm_Disp[i] % 10;
			}			
			Seg_Buf[2] = 11;//11-
			Seg_Buf[5] = 11;//11-	
			
			if(Seg_Index == 1){
				Seg_Buf[0] = Star_Flag ? 10 : Alarm_Disp[0] / 10 % 10;
				Seg_Buf[1] = Star_Flag ? 10 : Alarm_Disp[0] % 10;
			}
			if(Seg_Index == 2){
				Seg_Buf[3] = Star_Flag ? 10 : Alarm_Disp[1] / 10 % 10;
				Seg_Buf[4] = Star_Flag ? 10 : Alarm_Disp[1] % 10;				
			}
			if(Seg_Index == 3){
				Seg_Buf[6] = Star_Flag ? 10 : Alarm_Disp[2] / 10 % 10;
				Seg_Buf[7] = Star_Flag ? 10 : Alarm_Disp[2] % 10;				
			}						
			break;
		case 2:
			for(i=0;i<5;i++)
			Seg_Buf[i] = 10;
			Seg_Buf[5] = temperature / 10 % 10;
			Seg_Buf[6] = temperature % 10;
			Seg_Buf[7] = 12;//12c
			break;
	}

}
/* 其他处理函数 */
void Led_Proc(){
	
	if((Alarm_Control[0] == ucTime_Read[0]) && (Alarm_Control[1] == ucTime_Read[1]) && (Alarm_Control[2] == ucTime_Read[2]))
		Beep_Flag = 1;
	if(((Alarm_Control[2] % 10 + 5) % 10  == (ucTime_Read[2] % 10))){
		Beep_Flag = 0;
		Led_Star_Flag = 0;
		Led_Buf[0] = 0;
	}
	
	if(Beep_Flag){
		Led_Buf[0] = Led_Star_Flag;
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
	EA = 1;
	ET0 = 1;
}

/* 定时器0服务函数 */
void Timer0Server() interrupt 1{
	if(++Key_Slow_Down == 10)Key_Slow_Down = 0;
	if(++Seg_Slow_Down == 500)Seg_Slow_Down = 0;
	if(++Seg_Pos == 8)Seg_Pos = 0;
	Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos],Seg_Point[Seg_Pos]);
	Led_Disp(Seg_Pos,Led_Buf[Seg_Pos]);
	if(Seg_Index != 0){
		if(++Timer1000Ms == 1000){
			Timer1000Ms = 0;
			Star_Flag ^= 1;
		}
	}
	
	if(Beep_Flag == 1){
		if(++Timer200Ms == 200){
			Timer200Ms = 0;
			Led_Star_Flag ^= 1;
		}
	}
	
}

/* 主函数 */
void main(){
	System_Init();
	Timer0Init();
	Set_Rtc(ucTime_Set);
	while(1){
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}
}