#include "config.h"




static volatile __inline__ unsigned short _rounder(unsigned long _time, unsigned short _prescaler){
    unsigned long cycles = (F_CPU / 1000000UL) * _time;
    return (cycles + _prescaler/2)/_prescaler - 1;
}

static  __inline__ void _timer_stop(void){
    TCCR1B &= ~((1 << CS10) | (1 << CS11) | (1 << CS12));
}

//set up global interupts
volatile unsigned short SoftwareSerialData;

void __vector_11(void)
    __attribute__((signal, used, externally_visible));

void __vector_11(void){
    timer_stop();
    

}

static volatile __inline__ void _timer_withInt(unsigned long _time){
    unsigned short _prescaler;
    unsigned char _clockSelect;
    
    
    if(_time > 4194304){_time = 4194304;}
    if(_time <= 4096){
        _clockSelect = (1 << CS10);
        _prescaler = 1;
    }else if(_time <= 32768){
        _clockSelect = (1 << CS11);
        _prescaler = 8;
    }else if(_time <= 262144){
        _clockSelect = (1 << CS11) | (1 << CS10);
        _prescaler = 64;
    }else if(_time <= 1048576){
        _clockSelect = (1 << CS12);
        _prescaler = 256;
    }else{
        _clockSelect = (1 << CS12) | (1 << CS10);
        _prescaler = 1024;
    }
    
    _timer_stop();
    TCCR1A &= ~((1 << WGM11) | (1 << WGM10));
    TCCR1B |= (1 << WGM12);
    TCCR1B &= ~(1 << WGM13);

    TCNT1L = 0;
    OCR1AL = _rounder(_time, _prescaler);

    TIFR1 = (1 << OCF1A);
    TCCR1B |= _clockSelect;
}

static volatile __inline__ void _timer(unsigned long _time){
    _timer_withInt(_time);
    while (!(TIFR1 & (1 << OCF1A)));

    _timer_stop();
    TIFR1 = (1 << OCF1A);
}

__inline__ void timer_ms(unsigned long _time, unsigned char _globalInt){
    timer_us(_time * 1000UL, _globalInt);
}


__inline__ void timer_us(unsigned long _time, unsigned char _globalInt){
    if(_time == 0){
        return;
    }
    _timer_stop();
    TIFR1 = (1 << OCF1A);
    if(_globalInt){
        TIMSK1 |= (1 << OCIE1A);
        _timer_withInt(_time);
    }else{
        TIMSK1 &= ~(1 << OCIE1A);
        _timer(_time); 
    }
}
