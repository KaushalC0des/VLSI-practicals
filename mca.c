// 1
#include <reg51.h>

sbit LED = P1^0;

void delay()
{
    int i, j;
    for(i=0; i<500; i++)
        for(j=0; j<100; j++);
}

void main()
{
    while(1)
    {
        LED = 1;
        delay();

        LED = 0;
        delay();
    }
}

// 1.2


#include <reg51.h>

void delay()
{
    int i, j;
    for(i=0; i<300; i++)
        for(j=0; j<100; j++);
}

void main()
{
    int i;

    while(1)
    {
        for(i=0; i<=99; i++)
        {
            P1 = ((i/10) << 4) | (i%10);
            delay();
        }
    }
}


1.3


#include <reg51.h>

void delay()
{
    int i, j;
    for(i=0; i<300; i++)
        for(j=0; j<100; j++);
}

void main()
{
    unsigned int i;

    while(1)
    {
        for(i=0; i<256; i++)
        {
            P1 = i;
            delay();
        }
    }
}


3


#include <reg51.h>

void delay()
{
    TMOD = 0x01;

    TH0 = 0xFC;
    TL0 = 0x66;

    TR0 = 1;

    while(TF0 == 0);

    TR0 = 0;
    TF0 = 0;
}

void main()
{
    unsigned char step[4] =
    {0x09, 0x0C, 0x06, 0x03};

    int i;

    while(1)
    {
        for(i=0; i<4; i++)
        {
            P2 = step[i];
            delay();
        }
    }
}


4


#include <lpc214x.h>

void delay()
{
    int i, j;

    for(i=0; i<500; i++)
        for(j=0; j<1000; j++);
}

int main()
{
    IO1DIR = 1 << 16;

    while(1)
    {
        IO1SET = 1 << 16;
        delay();

        IO1CLR = 1 << 16;
        delay();
    }
}


5.1


#include <lpc214x.h>

#define RS (1<<20)
#define EN (1<<21)

void delay()
{
    int i;
    for(i=0; i<5000; i++);
}

void pulse()
{
    IO1SET = EN;
    delay();
    IO1CLR = EN;
}

void lcd_cmd(unsigned char cmd)
{
    IO1CLR = RS;

    IO1CLR = 0x000F0000;
    IO1SET = (cmd & 0xF0) << 12;
    pulse();

    IO1CLR = 0x000F0000;
    IO1SET = (cmd & 0x0F) << 16;
    pulse();
}

void lcd_data(unsigned char data)
{
    IO1SET = RS;

    IO1CLR = 0x000F0000;
    IO1SET = (data & 0xF0) << 12;
    pulse();

    IO1CLR = 0x000F0000;
    IO1SET = (data & 0x0F) << 16;
    pulse();
}

void lcd_init()
{
    lcd_cmd(0x02);
    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
}

int main()
{
    IO1DIR |= 0x003F0000;

    lcd_init();

    lcd_data('H');
    lcd_data('E');
    lcd_data('L');
    lcd_data('L');
    lcd_data('O');

    while(1);
}

5.2


#include <lpc214x.h>

#define RS (1<<20)
#define EN (1<<21)

char key[4][4] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

void delay()
{
    int i;
    for(i=0; i<5000; i++);
}

void pulse()
{
    IO1SET = EN;
    delay();
    IO1CLR = EN;
}

void lcd_cmd(unsigned char c)
{
    IO1CLR = RS;
    IO1CLR = 0x000F0000;
    IO1SET = (c & 0xF0) << 12;
    pulse();

    IO1CLR = 0x000F0000;
    IO1SET = (c & 0x0F) << 16;
    pulse();
}

void lcd_data(unsigned char d)
{
    IO1SET = RS;
    IO1CLR = 0x000F0000;
    IO1SET = (d & 0xF0) << 12;
    pulse();

    IO1CLR = 0x000F0000;
    IO1SET = (d & 0x0F) << 16;
    pulse();
}

void lcd_init()
{
    lcd_cmd(0x02);
    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
}

char getkey()
{
    int r, c;

    for(r=0; r<4; r++)
    {
        IO0SET = 0xF0;
        IO0CLR = 1 << (4+r);

        for(c=0; c<4; c++)
        {
            if(!(IO0PIN & (1 << (8+c))))
            {
                while(!(IO0PIN & (1 << (8+c))));
                return key[r][c];
            }
        }
    }

    return 0;
}

int main()
{
    char k;

    IO1DIR |= 0x003F0000;

    IO0DIR |= 0x000000F0;
    IO0DIR &= ~0x00000F00;

    lcd_init();

    while(1)
    {
        k = getkey();

        if(k != 0)
            lcd_data(k);
    }
}


6


#include <lpc214x.h>

unsigned int adc_value;

int main()
{
    PINSEL1 |= (1 << 24);

    AD0CR = (1 << 1) |
            (14 << 8) |
            (1 << 21);

    while(1)
    {
        AD0CR |= (1 << 24);

        while(!(AD0DR1 & (1U << 31)));

        adc_value = (AD0DR1 >> 6) & 0x3FF;

        AD0CR &= ~(7 << 24);
    }
}

7


#include <lpc214x.h>

char line[100];
char lat[20], lon[20];

void uart_init()
{
    PINSEL0 |= 0x05;

    U0LCR = 0x83;
    U0DLL = 97;
    U0DLM = 0;
    U0LCR = 0x03;
}

char uart_read()
{
    while(!(U0LSR & 0x01));
    return U0RBR;
}

void uart_send(char c)
{
    while(!(U0LSR & 0x20));
    U0THR = c;
}

void uart_string(char *s)
{
    while(*s)
        uart_send(*s++);
}

void extract()
{
    int i, j, field = 0;

    j = 0;

    for(i=0; line[i]!='\0'; i++)
    {
        if(line[i] == ',')
        {
            field++;
            j = 0;
            continue;
        }

        if(field == 3 && j < 19)
            lat[j++] = line[i];

        if(field == 5 && j < 19)
            lon[j++] = line[i];
    }

    lat[j < 0 ? 0 : 19] = '\0';
    lon[19] = '\0';
}

int main()
{
    int i;
    char c;

    uart_init();

    while(1)
    {
        i = 0;

        while(1)
        {
            c = uart_read();

            if(c == '\n')
                break;

            if(i < 99)
                line[i++] = c;
        }

        line[i] = '\0';

        if(line[0]=='$' &&
           line[1]=='G' &&
           line[2]=='P' &&
           line[3]=='R' &&
           line[4]=='M' &&
           line[5]=='C')
        {
            extract();

            uart_string("Latitude: ");
            uart_string(lat);

            uart_string("\r\nLongitude: ");
            uart_string(lon);

            uart_string("\r\n");
        }
    }
}


8


#include <lpc214x.h>

void uart_init()
{
    PINSEL0 |= 0x05;

    U0LCR = 0x83;
    U0DLL = 97;
    U0DLM = 0;
    U0LCR = 0x03;
}

void uart_send(char c)
{
    while(!(U0LSR & 0x20));
    U0THR = c;
}

void print_num(unsigned int n)
{
    uart_send((n/10) + '0');
    uart_send((n%10) + '0');
}

int main()
{
    uart_init();

    CCR = 0;

    SEC = 0;
    MIN = 30;
    HOUR = 10;

    DOM = 12;
    MONTH = 12;
    YEAR = 2026;

    CCR = 1;

    while(1)
    {
        print_num(HOUR);
        uart_send(':');

        print_num(MIN);
        uart_send(':');

        print_num(SEC);

        uart_send('\r');
        uart_send('\n');

        while(SEC == SEC);
    }
}

9


#include <lpc214x.h>

void delay()
{
    int i;
    for(i=0; i<50000; i++);
}

void i2c_init()
{
    PINSEL0 |= 0x50;

    I2SCLH = 75;
    I2SCLL = 75;

    I2CONSET = 0x40;
}

void start()
{
    I2CONSET = 0x20;

    while(!(I2CONSET & 0x08));

    I2CONCLR = 0x28;
}

void stop()
{
    I2CONSET = 0x10;
    I2CONCLR = 0x08;
}

void send(unsigned char data)
{
    I2DAT = data;

    I2CONCLR = 0x08;

    while(!(I2CONSET & 0x08));

    I2CONCLR = 0x08;
}

void write_eeprom()
{
    start();

    send(0xA0);
    send(0x00);
    send('A');

    stop();

    delay();
}

void read_eeprom()
{
    start();

    send(0xA0);
    send(0x00);

    start();

    send(0xA1);

    I2CONSET = 0x04;
    I2CONCLR = 0x08;

    while(!(I2CONSET & 0x08));

    I2CONCLR = 0x0C;

    stop();
}

int main()
{
    i2c_init();

    write_eeprom();

    read_eeprom();

    while(1);
}


