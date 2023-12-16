//头文件声明
#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
//变量声明区域
uint time=2000;
uchar led=0xfe;
//stc生成的延时函数
void delay(uint x)		//@12.000MHz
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


//主函数
void main(){
	while(1){
		//编写程序	
		P1=led;
		led=_crol_(led,1);
		delay(time);
		time-=100;
		
	}
}