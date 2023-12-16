#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int

uchar Seg_wela[6] = { 0xfe,0xfd,0xfb,0xf7,0xef,0xdf };
uchar Seg_dula[11] = { 0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x00 };//1~9 加全部熄灭
uchar Seg_Pos=0;
uchar Seg_Buf[6]={2,0,0,4,10,10};

void Seg_Display(uchar wela, uchar dula) {
	P0 = 0x00;//消影
	P2_6 = 1;
	P2_6 = 0;

	P0 = Seg_wela[wela];
	P2_7 = 1;//位选
	P2_7 = 0;

	P0 = Seg_dula[dula];
	P2_6 = 1;//段选
	P2_6 = 0;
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
	ET0 = 1;
	EA = 1;
}

//中断服务函数
void Timer0Server() interrupt 1{
	TL0 = 0x18;		//设置定时初始值
	TH0 = 0xFC;		//设置定时初始值
	Seg_Pos++;
	if(Seg_Pos==6)Seg_Pos=0;
	Seg_Display(Seg_Pos, Seg_Buf[Seg_Pos]);
}

void main() {
	Timer0Init();
	while (1) {
	}
}