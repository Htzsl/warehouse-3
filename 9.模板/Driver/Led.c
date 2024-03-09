#include <Led.h>

void Led_Disp(unsigned char addr,enable){
    static unsigned char temp = 0x00;
    static unsigned char temp_old = 0xff;

    if(enable)
        temp |= 0x01<<addr;
    else
        temp &= ~(0x01<<addr);

    if(temp != temp_old){
        P0 = ~temp;
        P2= P2 & 0x1f | 0x80;
        P2 &= 0x1f;
        temp_old = temp;
    }
}

void Beep(unsigned char enable){
    static unsigned char temp1 = 0x00;
    static unsigned char temp_old1 = 0xff;

    if(enable)
        temp1 |= 0x40;
    else
        temp1 &= ~0x40;

    if(temp1 != temp_old1){
        P0 = temp1;
        P2= P2 & 0x1f | 0xa0;
        P2 &= 0x1f;
        temp_old1 = temp1;
    }
}

void Relay(unsigned char enable){
    static unsigned char temp2 = 0x00;
    static unsigned char temp_old2 = 0xff;

    if(enable)
        temp2 |= 0x10;
    else
        temp2 &= ~0x10;

    if(temp2 != temp_old2){
        P0 = temp2;
        P2= P2 & 0x1f | 0xa0;
        P2 &= 0x1f;
        temp_old2 = temp2;
    }
}