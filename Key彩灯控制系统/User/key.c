//头文件
#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
	
//变量
uchar led=0xfe;
uchar Key_Val,Key_Down,Key_Up,Key_Old;
uchar flag=1;
char mode=1;//模式1：mode=1；模式2：mode=2；模式3：mode=3；模式4：mode=0；

//延时函数
void delay(uchar x)		//@12.000MHz
{
	unsigned char i, j;
	while(x--){
		i = 2;
		j = 239;
		do
		{
			while (--j);
		} while (--i);
	}
}


//独立按键检测函数
uchar Key_Read(){
	uchar temp=0;
	if(P3_4==0)temp=1;
	if(P3_5==0)temp=2;
	if(P3_6==0)temp=3;
	if(P3_7==0)temp=4;
	return temp;
}
/*矩阵键盘
uchar Key_Read(){
	uchar temp=0;
	P3_0=0;P3_1=1;P3_2=1;P3_3=1;//检测第一排
	if(P3_4==0)temp=1;
	if(P3_5==0)temp=2;
	if(P3_6==0)temp=3;
	if(P3_7==0)temp=4;
	P3_0=1;P3_1=0;P3_2=1;P3_3=1;//检测第二排
	if(P3_4==0)temp=5;
	if(P3_5==0)temp=6;
	if(P3_6==0)temp=7;
	if(P3_7==0)temp=8;
	P3_0=1;P3_1=1;P3_2=0;P3_3=1;//检测第三排
	if(P3_4==0)temp=9;
	if(P3_5==0)temp=10;
	if(P3_6==0)temp=11;
	if(P3_7==0)temp=12;
	P3_0=1;P3_1=1;P3_2=1;P3_3=0;//检测第四排
	if(P3_4==0)temp=13;
	if(P3_5==0)temp=14;
	if(P3_6==0)temp=15;
	if(P3_7==0)temp=16;

}
*/

//主函数
void main(){
	while(1){
		Key_Val=Key_Read();
		Key_Down=Key_Val&(Key_Val^Key_Old);
		Key_Up=~Key_Val&(Key_Val^Key_Old);
		Key_Old=Key_Val;
		
		if(flag==1 && mode==1){
			P1=led;
			led=_crol_(led,1);
			delay(500);
		}
		
		if(flag==1 && mode==2){
			P1=led;
			led=_cror_(led,1);
			delay(500);
		}
		
		if(flag==1 && mode==3){
			P1=0x7e;//01111110
			delay(500);
			P1=0xbd;//10111101
			delay(500);
			P1=0xdb;//11011011
			delay(500);
			P1=0xe7;//11100111
			delay(500);
		}
		
		if(flag==1 && mode==0){
			P1=0xd7;//11010111
			delay(500);
			P1=0xeb;//11101011
			delay(500);
			P1=0xbd;//10111101
			delay(500);
			P1=0x7e;//01111110
			delay(500);
		}
				
		switch(Key_Down){
			case 1:
				flag=1;
				break;
			case 2:
				flag=0;
				break;
			case 3:
				mode++;
				mode=mode%4;
				break;
			case 4:
				mode--;
			  if(mode<0)mode=4+mode;
				break;
		}
	}
}