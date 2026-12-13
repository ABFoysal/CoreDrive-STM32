#include "drivers.h"
int main(void){
    io_init();tick_init();
#ifdef LOOPBACK
    spi_init();
    for(;;){
        uart_tx(spi_byte(0xa5)==0xa5?"PASS\r\n":"FAIL\r\n");
        uint32_t t=ticks;while(ticks-t<500){}
    }
#else
    pwm_init();
    if(!adc_init()){uart_tx("ADC fault\r\n");return 1;}
    for(;;){
        int x=adc_sample();
        pwm(x<0?0:(unsigned)x*1000/4095);
        uart_tx(x<0?"timeout\r\n":x>2047?"high\r\n":"low\r\n");
        uint32_t t=ticks;while(ticks-t<100){}
    }
#endif
}
