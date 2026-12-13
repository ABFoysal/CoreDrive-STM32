#include "reg.h"
#include <assert.h>
#include <stdio.h>
static uint32_t map[65536];
volatile uint32_t *mock(unsigned a){return &map[(a>>2)&65535];}
int main(void){
    io_init();assert(REG(U+8)==69);
    assert(!mode(A,16,1));assert(mode(B,15,15)&&REG(B+4)==0xf0000000);
    output(C,13,false);assert(REG(C+16)==(1u<<29));
    assert(!uart_tx("a"));REG(U)=128;assert(uart_tx("ab")&&REG(U+4)=='b');
    pwm_init();assert(pwm(1000)&&!pwm(1001)&&REG(T+52)==1000);
    spi_init();assert(spi_byte(4)<0);REG(S+8)=3;assert(spi_byte(42)==42);
    i2c_init();uint8_t x=5;assert(!i2c_write(42,&x,1));
    REG(I+20)=135;assert(i2c_write(42,&x,1)&&REG(I+16)==5);
    for(unsigned bit=8;bit<=11;bit++){
        REG(I)=1;REG(I+20)=135|(1u<<bit);
        assert(!i2c_write(42,&x,1));
        assert(!(REG(I)&512) && REG(I+20)==0);
    }
    REG(I+24)=1;REG(I+20)=1u<<10;
    assert(!i2c_write(42,&x,1) && (REG(I)&512));
    assert(!i2c_write(128,&x,1) && !i2c_write(12,0,1));
    assert(adc_sample()<0);REG(D)=2;REG(D+76)=123;assert(adc_sample()==123);
    tick_init();assert(REG(0xe000e014)==7999);
    puts("PASS register mock tests");
}
