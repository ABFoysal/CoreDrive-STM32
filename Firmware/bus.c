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
// SR1 error flags take precedence over stale event flags.
static bool event_ready(unsigned bit){
    for(unsigned i=0;i<50000;i++){
        unsigned sr=REG(I+20);
        if(sr&0x0f00u)return false; // BERR, ARLO, AF or OVR
        if(sr&(1u<<bit))return true;
    }
    return false;
}
bool i2c_write(uint8_t addr,const uint8_t *p,unsigned n){
    if(addr>127||!p||!n||!wait_bit(I+24,1,false))return false;
    REG(I)|=256;
    if(!event_ready(0))goto fail;
    REG(I+16)=addr<<1;
    if(!event_ready(1))goto fail;
    (void)REG(I+24);
    while(n--){
        if(!event_ready(7))goto fail;
        REG(I+16)=*p++;
    }
    if(!event_ready(2))goto fail;
    REG(I)|=512;
    return true;
fail:
    if(REG(I+24)&1u)REG(I)|=512; // STOP only while master
    REG(I+20)=0;
    return false;
}
