/* 头文件声明区 */
#include "Init.h"
#include "Led.h"

/* Main */
void main(){
	System_Init();
	while(1){
		Led_Disp(0,1);
	}
}