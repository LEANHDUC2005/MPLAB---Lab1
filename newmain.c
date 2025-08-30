/*
 * File:   newmain.c
 * Author: ADMIN
 *
 * Created on August 28, 2025, 11:15 PM
 */

// PIC16F887 Configuration Bit Settings

// 'C' source line config statements
#define _XTAL_FREQ 4000000
// CONFIG1
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator: High-speed crystal/resonator on RA6/OSC2/CLKOUT and RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = OFF       // Internal External Switchover bit (Internal/External Switchover mode is disabled)
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is disabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)
// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.
#include <xc.h>
// 1. LED Ping-Pong: M?t LED ch?y t? trái sang ph?i, r?i b?t ng??c l?i v? trái (gi?ng qu? bóng bàn).
void Ping_Pong(unsigned char pattern) // 0x08
{
    PORTD = pattern;
    char direction = 1; // Kh?i t?o bi?n h??ng ban ??u là 1 ( t? trái sang ph?i ) , 2 ( t? ph?i sang trái )
    while(1)
    {
        if ( PORTD == 0x80 ) direction = 1; // LED ch?m biên trái , ??i h??ng thành 1 
        if ( PORTD == 0X01 ) direction = 2;  // LED ch?m biên ph?i , ??i h??ng thành 2 
        if ( direction == 1 ) 
        {
            PORTD = (unsigned char)(PORTD >> 1); // d?ch ph?i LED
            __delay_ms(500);
        }
        else
        {
            PORTD = (unsigned char)(PORTD << 1); // d?ch trái LED
            __delay_ms(500);  
        }
    }
}
// 2. LED ??uôi sáng?: Khi LED di chuy?n, các LED phía sau v?n sáng 1?2 b??c r?i m?i t?t (gi?ng ánh sao b?ng).
void StarTail(char start) //0x08
{
    char current = start; // l?u l?i tr?ng thái ban ??u cho vòng l?p k? ti?p
    PORTD = start;
    while(1)
    {
        // Tr?ng thái = Bit ?èn hi?n t?i ( ?uôi ) + Bit ?èn k? ti?p
        PORTD = (char)( current | (current >> 1) );  // Hi?n t?i : 0010 0000 -> Tr?ng thái : 0010 0000 OR 0001 0000 ) = 0011 0000 
        __delay_ms(500);
        current = (char)(current >> 1);  // C?p nh?t bit ?èn k? ti?p 
        if ( current == 0x01 ) // LED t?i biên ph?i
        {
            PORTD = (char)( current | start ); // Tr?ng thái = Bit LED cu?i + Bit LED ??u | 0000 0001 OR 1000 0000 |
            __delay_ms(500);
            current = start; // ??t l?i tr?ng thái ?èn b?ng tr?ng thái start ban ??u ( 1000 0000 )
        }
    }
}
// 3. LED theo s? m? 2: L?n l??t hi?n th? giá tr?: 1, 2, 4, 8, ?, 128, r?i quay l?i 1.

void RunPower2(char start) //0x01
{
    PORTD = start; // ??t tr?ng thái ban ??u 0000 0001 
    __delay_ms(500);
    while(1)
    {
        PORTD = (char)(PORTD << 1); // T?ng s? m? 2 = D?ch trái PORTD 1 ??n v? 
        __delay_ms(500);
        if ( PORTD == 0x80 ) // PORTD ch?m LED biên trái
        {
            PORTD = start; // ??a v? tr?ng thái ban ??u = 1
            __delay_ms(500);
        }
    }
}
void main(void) {
    TRISD = 0x00; // c?u hình t?t c? chân PORTD là output ( 0000 0000 )
    // Bài 1: Ping-Pong
    // Ping_Pong(0x80); // kh?i t?o LED ban ??u là LED1 tính t? trái sang ph?i
    // Bài 2: ?uôi sáng
    // StarTail(0x80);
    // Bài 3: S? m? 2
    // RunPower2(0x01);
    return;
}
