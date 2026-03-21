#include <Arduino.h>
#include <stdint.h>

typedef enum {
    S_HELLO,
    S_VILASA,
    S_CLEAR
} state_t;

state_t state = S_HELLO;
uint32_t timer = 0;

void pulse() {
  PORTB |= (1<<1);
  delayMicroseconds(1);
  PORTB &= ~(1<<1);
  delayMicroseconds(150);
}

void send4(int x) {
  if(x&1) PORTD |= (1<<4); else PORTD &= ~(1<<4);
  if(x&2) PORTD |= (1<<5); else PORTD &= ~(1<<5);
  if(x&4) PORTD |= (1<<6); else PORTD &= ~(1<<6);
  if(x&8) PORTD |= (1<<7); else PORTD &= ~(1<<7);
  pulse();
}

void cmd(int x) {
  PORTB &= ~(1<<0);
  send4(x>>4);
  send4(x);
}

void data(char x) {
  PORTB |= (1<<0);
  send4(x>>4);
  send4(x);
}


void lcd_clear() {
  cmd(0x01);
  delay(2);
}

void lcd_print(char *str) {
  while(*str) {
    data(*str++);
  }
}

uint32_t get_tick() {
  return millis();   
}


void lcd_task() {
  switch(state)
  {
    case S_HELLO:
      lcd_clear();
      cmd(0x80);  
      lcd_print("HELLO WORLD");
      timer = get_tick();
      state = S_VILASA;
      break;

    case S_VILASA:
      if(get_tick() - timer > 2000)
      {
        lcd_clear();
        cmd(0x80);
        lcd_print("HI VILASA");
        timer = get_tick();
        state = S_CLEAR;
      }
      break;

    case S_CLEAR:
      if(get_tick() - timer > 2000)
      {
        lcd_clear();
        timer = get_tick();
        state = S_HELLO;
      }
      break;
  }
}


void setup() {
  DDRB |= (1<<0) | (1<<1);
  DDRD |= (1<<4) | (1<<5) | (1<<6) | (1<<7);

  delay(100);

  send4(3); delay(5);
  send4(3); delay(5);
  send4(3); delay(1);
  send4(2);

  cmd(0x28);
  cmd(0x0C);
  cmd(0x06);
  cmd(0x01);
  delay(5);
}

void loop() {
  lcd_task();   
}


