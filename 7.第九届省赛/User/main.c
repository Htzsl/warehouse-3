/* 头文件声明区 */
#include <STC15F2K60S2.H>
#include <Init.h>
#include <Key.h>
#include <Seg.h>
#include <Led.h>
#include <iic.h>

#define uchar unsigned char
#define uint unsigned int

/* 变量声明区 */
uchar Key_Val,Key_Down,Key_Up,Key_Old;
uchar Key_Slow_Down;
uint Seg_Slow_Down;
uchar Seg_Buf[8] = {10,10,10,10,10,10,10,10};
uchar Seg_Point[8] = {0,0,0,0,0,0,0,0};
uchar Seg_Pos;
uchar ucLed[8] = {0,0,0,0,0,0,0,0};
uchar Seg_Disp_Mode;//0-设置 1-亮度
uchar Seg_Index;//0-熄灭数码管 1-运行模式 2-流转间隔
uint Led_Time_Disp[4] = {400,400,400,400};
uint Led_Time_Control[4] = {400,400,400,400};
uchar EEPROM_String[4];
uchar Led_Disp_Mode;//0-模式1 1-模式2 2-模式3 3-模式4
uint Timer800MS;//800ms标志位
bit Seg_Star;//闪烁标志位
bit Led_Start;//0-停止 1-启动
uchar Led_Level;//0 1 2 3四个等级
uchar Led_Pwm;
uchar Led_Mode;//0-模式1 1-模式2 2-模式3 3-模式4
uint Tick_Tick;//检测时间
uchar Led_Pos;

/* 键盘处理函数 */
void Key_Proc(){
	uchar i;//用于for循环
	if(Key_Slow_Down)return;
	Key_Slow_Down = 1;

	Key_Val =  Key_Read();
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);
	Key_Old = Key_Val;
	
	if(Seg_Index == 0){
		if(Key_Old == 4)
			Seg_Disp_Mode = 1;
		else
			Seg_Disp_Mode = 0;
	}
	
	switch(Key_Down){
		case 7:
			Led_Start ^= 1;
			break;
		case 6:
			if(++Seg_Index == 3)Seg_Index = 0;
			if(Seg_Index == 0){
				Led_Disp_Mode = 0;
				for(i=0;i<4;i++){
					Led_Time_Control[i] = Led_Time_Disp[i];
					EEPROM_String[i] = Led_Time_Control[i] / 100;
				}
				Eeprom_Write(EEPROM_String,0,4);	
			}
			break;
		case 5:
			if(Seg_Disp_Mode == 0){
				if(Seg_Index == 1){
					if(++Led_Disp_Mode == 4)Led_Disp_Mode = 0;
				}
				else if(Seg_Index == 2){
					Led_Time_Disp[Led_Disp_Mode] += 100;
					if(Led_Time_Disp[Led_Disp_Mode] > 1200)Led_Time_Disp[Led_Disp_Mode] = 1200;
				}
			}
			break;
		case 4:
			if(Seg_Disp_Mode == 0){
				if(Seg_Index == 1){
					if(--Led_Disp_Mode == 255)Led_Disp_Mode = 3;
				}
				else if(Seg_Index == 2){
					Led_Time_Disp[Led_Disp_Mode] -= 100;
					if(Led_Time_Disp[Led_Disp_Mode] < 400)Led_Time_Disp[Led_Disp_Mode] = 400;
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
	
	Led_Level = Ad_Read(0x43) / 64;

	if(Seg_Disp_Mode == 0){
			Seg_Buf[0] = 11;
			Seg_Buf[2] = 11;
			Seg_Buf[1] = Led_Disp_Mode + 1;
			Seg_Buf[3] = 10;
			Seg_Buf[4] = Led_Time_Disp[Led_Disp_Mode] /1000 %10;
			Seg_Buf[5] = Led_Time_Disp[Led_Disp_Mode] /100 %10;
			Seg_Buf[6] = Led_Time_Disp[Led_Disp_Mode] /10 %10;
			Seg_Buf[7] = Led_Time_Disp[Led_Disp_Mode] %10;
			if(Seg_Index == 0){
				for(i=0;i<8;i++){
					Seg_Buf[i] = 10;
				}
				for(i=0;i<4;i++){
					Led_Time_Disp[i] = (EEPROM_String[i]*100);
				}
			}	
			else if(Seg_Index == 1){
				Seg_Buf[0] = Seg_Star ? 10 : 11;
				Seg_Buf[2] = Seg_Star ? 10 : 11;
				Seg_Buf[1] = Seg_Star ? 10 : (Led_Disp_Mode + 1);
			}
			else{
				Seg_Buf[4] = Seg_Star ? 10 : Led_Time_Disp[Led_Disp_Mode] /1000 %10;
				Seg_Buf[5] = Seg_Star ? 10 : Led_Time_Disp[Led_Disp_Mode] /100 %10;
				Seg_Buf[6] = Seg_Star ? 10 : Led_Time_Disp[Led_Disp_Mode] /10 %10;
				Seg_Buf[7] = Seg_Star ? 10 : Led_Time_Disp[Led_Disp_Mode] %10;			
			}
			
			if(Seg_Buf[4] == 0)
				Seg_Buf[4] = 10;
	}
	
	if(Seg_Disp_Mode == 1){
			Seg_Buf[0] = Seg_Buf[1] = Seg_Buf[2] = Seg_Buf[3] = Seg_Buf[4] = Seg_Buf[5] = 10;
			Seg_Buf[6] = 11;
			Seg_Buf[7] = Led_Level;		
	}
}

/* 其他处理函数 */
void Led_Proc(){
	uchar i;//用于for循环
	if(Led_Start == 1){
		if(Tick_Tick == Led_Time_Control[Led_Mode]){
			Tick_Tick = 0;
			switch(Led_Mode){
				case 0:
					if(++Led_Pos == 8){
						Led_Pos = 7;
						Led_Mode++;
					}
					break;
				case 1:
					if(--Led_Pos == 255){
						Led_Pos = 7;
						Led_Mode++;
					}
					break;
				case 2:
					if((Led_Pos += 9) > 34){
						Led_Pos = 34; 
						Led_Mode++;
					}
					break;
				case 3:
					if((Led_Pos -= 9) > 200){
						Led_Pos = 0; 
						Led_Mode = 0;									
					}
					break;
			}	
			
		}
		if(Led_Mode < 2){
			for(i=0;i<8;i++)
				ucLed[i] = (i == Led_Pos);
		}
		if(Led_Mode > 1){
			for(i=0;i<8;i++)
				ucLed[i] = ((i == (Led_Pos %10)) || (i == (Led_Pos /10 %10)));

		}
		
		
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
	if(++Seg_Slow_Down == 50)Seg_Slow_Down = 0;
	if(++Seg_Pos == 8)Seg_Pos = 0;
	Seg_Disp(Seg_Pos,Seg_Buf[Seg_Pos],Seg_Point[Seg_Pos]);
	if(Led_Pwm < (Led_Level+1)*3)
		Led_Disp(Seg_Pos,ucLed[Seg_Pos]);
	else
		Led_Disp(Seg_Pos,0);
	if(++Led_Pwm == 12)Led_Pwm = 0;
	if(Seg_Disp_Mode == 0){
		if(++Timer800MS == 800){
			Timer800MS = 0;
			Seg_Star ^= 1;
		}
	}
	if(Led_Start == 1){
		Tick_Tick++;
	}
}

/* 主函数 */
void main(){
	Eeprom_Read(EEPROM_String,0,4);
	Init();
	Timer0Init();
	while(1){
		Key_Proc();
		Seg_Proc();
		Led_Proc();
	}
}