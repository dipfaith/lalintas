#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // ganti ke 0x3F jika sebelumnya pakai 0x3F

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Lampu Lalu Lintas");
  lcd.setCursor(0, 1);
  lcd.print("Siap Jalan!");
}

void loop() {
}
