#include "Led.h"

void Led_Disp(uchar addr,enable){
	static uchar temp=0x00;
	static uchar temp_old=0xff;
	if(enable)
		temp|=0x01<<addr;
	else
		temp&=~(0x01<<addr);
	if(temp!=temp_old){
		P0=~temp;
		P2=P2 & 0X1f | 0x80;//先&0001 1111 让前三位关闭，后几位不变。之后|1000 0000 让后7位不变 C变1 调用Y4
		P2&=0x1f;//再次关闭，使得锁存器不影响下一次
		temp_old=temp;
	}
}