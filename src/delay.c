#include "config.h"

static __inline__ void _NOP1(){ // one cpu cycle
    __asm__ volatile("nop"   "\n\t");
}

static __inline__ void _NOP2(){ // two cpu cycle
    __asm__ volatile(
        "rjmp 1f" "\n\t"
        "1:" "\n\t"
    );
}

static __inline__ void _NOP3(){ // three cpu cycle
    __asm__ volatile(
        "lpm" "\n\t"
    );
}

static __inline__ void _NOP4(){
    _NOP3();
    _NOP1();
}

static __inline__ void _NOP5(){
    _NOP3();
    _NOP2();
}

static __inline__ void _NOP6(){
    _NOP3();
    _NOP3();
}

static __inline__ void _NOP7(){
    _NOP3();
    _NOP3();
    _NOP1();
}

static __inline__ void _NOP8(){
    _NOP3();
    _NOP3();
    _NOP2();
}

static __inline__ void _NOP9(){
    _NOP3();
    _NOP3();
    _NOP3();
}

static __inline__ void _NOP10(){
    _NOP3();
    _NOP3();
    _NOP3();
    _NOP1();
}

static __inline__ void _NOP11(){
    _NOP3();
    _NOP3();
    _NOP3();
    _NOP2();
}

static __inline__ void _NOP12(){
    _NOP3();
    _NOP3();
    _NOP3();
    _NOP3();
}

static __inline__ void _delay_loop_char(unsigned char _n){
    __asm__ volatile(
        "1: dec %0 "   "\n\t"
        "   breq 2f"   "\n\t"
        "2: brne 1b"   "\n\t"
        : "=r" (_n)
        : "0"  (_n)
    );

}

static __inline__ void _delay_loop_short(unsigned short _n){
    __asm__ volatile(
        "1: sbwi %0,1" "\n\t"
        "   brne 1b. " "\n\t"
        "   nop.     " "\n\t"
        : "=w" (_n)
        : "0"  (_n)
    );
}

static __inline__ void _delay_loop_long(unsigned long _n){
    __asm__ volatile(
        "1: sbiw %A0,1           "  "\n\t" 
        "   sbc  %C0,__zero_reg__"  "\n\t" 
        "   sbc  %D0,__zero_reg__"  "\n\t" 
        "   nop                  "  "\n\t" 
        "   breq 2f              "  "\n\t" 
        "2: brne 1b              "  "\n\t" 
        : "=w" (_n)                       
        : "0"  (_n)                        
    );
}

// char is 8 bit, short is 16 bit, long is 32 bit
static volatile __inline__ void  _delay_cal(unsigned long _ticks){
    unsigned char _padding;
    unsigned long _loops; 

    if(_ticks <=12){
        _padding = _ticks;

    } else if(_ticks <=1024){
        _ticks --;
        _padding = _ticks % 4;
        _loops = _ticks / 4;
        if(_loops != 0){
            _delay_loop_char((unsigned char) _loops);
        }

    } else if(_ticks <=262145){
        _ticks --;
        _padding = _ticks % 4;
        _loops = _ticks / 4;
        if(_loops != 0){
            _delay_loop_short((unsigned short) _loops);
        }
    } else {
        _ticks -= 4;
        _padding = _ticks % 8;
        _loops = _ticks / 8;
        if(_loops != 0){
            _delay_loop_long((unsigned long) _loops);
        }
    }

    if(_padding == 1){ _NOP1();}
    if(_padding == 2){ _NOP2();}
    if(_padding == 3){ _NOP3();}
    if(_padding == 4){ _NOP4();}
    if(_padding == 5){ _NOP5();}
    if(_padding == 6){ _NOP6();}
    if(_padding == 7){ _NOP7();}
    if(_padding == 8){ _NOP8();}
    if(_padding == 9){ _NOP9();}
    if(_padding == 10){ _NOP10();}
    if(_padding == 11){ _NOP11();}
    if(_padding == 12){ _NOP12();}
}

__inline__ void delay_us(unsigned short _time){
    _delay_cal((unsigned long) ((F_CPU * _time) / 1.0e6) + 0.5);
}

__inline__ void delay_ms(unsigned short _time){
    _delay_cal((unsigned long) ((F_CPU * _time) / 1.0e3) + 0.5);
}

__inline__ void delay_s(unsigned short _time){
    _delay_cal((unsigned long) ((F_CPU * _time)) + 0.5);
}