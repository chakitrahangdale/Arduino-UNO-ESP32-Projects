#define F_CPU 16000000UL
#include<avr/io.h>
#include<util/delay.h>
int main()
{
    DDRC =0Xff;

    while(1){
    PORTC  = 0xff;
    _delay_ms(300);
    PORTC = 0x00;
    _delay_ms(300);
    }
}