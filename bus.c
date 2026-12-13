#include "reg.h"
void spi_init(void){
    REG(RCC+24)|=1<<12;
    mode(A,5,11);mode(A,6,4);mode(A,7,11);
    REG(S)=0x354; // master, software NSS high, /8
}
int spi_byte(uint8_t v){
    if(!wait_bit(S+8,1,true))return -1;
    REG(S+12)=v;
    if(!wait_bit(S+8,0,true))return -1;
    int rx=REG(S+12)&255;
    return wait_bit(S+8,7,false)?rx:-1;
}
void i2c_init(void){
    REG(RCC+28)|=1<<21;
    mode(B,6,15);mode(B,7,15);
    REG(I)=0x8000; REG(I)=0;
    REG(I+4)=8;REG(I+28)=40;REG(I+32)=9;REG(I)=1;
}
bool i2c_write(uint8_t addr,const uint8_t *p,unsigned n){
    if(addr>127||!p||!n||!wait_bit(I+24,1,false))return false;
    REG(I)|=256;
    if(!wait_bit(I+20,0,true))goto fail;
    REG(I+16)=addr<<1;
    if(!wait_bit(I+20,1,true))goto fail;
    (void)REG(I+24);
    while(n--){
        if(!wait_bit(I+20,7,true))goto fail;
        REG(I+16)=*p++;
    }
    if(!wait_bit(I+20,2,true))goto fail;
    REG(I)|=512;
    return true;
fail:
    REG(I)|=512;
    REG(I+20)=0;
    return false;
}
