#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte ROWS = 4; 
const byte COLS = 4; 
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {19, 18, 23, 17};
byte colPins[COLS] = {16, 15, 0, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

float V=0, R=0, I=0;
String buffer="";
int etapa=0; // 0=espera, 1=digitar tensão, 2=digitar resistência

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Lei de Ohm");
  delay(2000);
  lcd.clear();
  lcd.print("1=V  2=R");
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    if (key=='1') { // Seleciona tensão
      etapa=1; buffer="";
      lcd.clear();
      lcd.setCursor(0,0); lcd.print("Digite Tensao V");
    }
    else if (key=='2') { // Seleciona resistencia
      etapa=2; buffer="";
      lcd.clear();
      lcd.setCursor(0,0); lcd.print("Digite Resistencia");
    }
    else if (key=='#') { // Confirma valor digitado
      if (etapa==1) { 
        V = buffer.toFloat(); 
        lcd.clear(); 
        lcd.print("V="); lcd.print(V); lcd.print(" V"); 
      }
      else if (etapa==2) { 
        R = buffer.toFloat(); 
        lcd.clear(); 
        lcd.print("R="); lcd.print(R); lcd.print(" Ohm"); 
      }
      buffer="";
      // Se já temos V e R, calcula corrente
      if (V>0 && R>0) {
        I = V/R;
        lcd.setCursor(0,1);
        lcd.print("I="); lcd.print(I); lcd.print(" A");
      }
    }
    else if (key=='*') { // Reset
      V=0; R=0; I=0; buffer=""; etapa=0;
      lcd.clear(); lcd.print("Reset");
    }
    else { // Digitação de números
      buffer += key;
      lcd.setCursor(0,1);
      lcd.print("                "); // limpa linha
      lcd.setCursor(0,1);
      lcd.print(buffer);
    }
  }
}
