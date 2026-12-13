#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Alamat I2C untuk 2 LCD (sesuaikan dengan alamat masing-masing LCD, misal 0x27 dan 0x3F)
LiquidCrystal_I2C lcd1(0x27, 16, 2);
LiquidCrystal_I2C lcd2(0x3F, 16, 2);

// Pin Arah 1 (tetap)
const int hijau1  = 10;
const int kuning1 = 9;
const int merah1  = 8;

// Pin Arah 2 (tetap)
const int hijau2  = 5;
const int kuning2 = 6;
const int merah2  = 7;

// Pin Arah 3 (tetap)
const int hijau3  = 2;
const int kuning3 = 3;
const int merah3  = 4;

// Durasi waktu (dalam detik)
const int detikHijau  = 15;
const int detikKuning = 10;

void setup() {
  pinMode(hijau1, OUTPUT);
  pinMode(kuning1, OUTPUT);
  pinMode(merah1, OUTPUT);

  pinMode(hijau2, OUTPUT);
  pinMode(kuning2, OUTPUT);
  pinMode(merah2, OUTPUT);

  pinMode(hijau3, OUTPUT);
  pinMode(kuning3, OUTPUT);
  pinMode(merah3, OUTPUT);

  lcd1.init();
  lcd1.backlight();
  lcd1.clear();

  lcd2.init();
  lcd2.backlight();
  lcd2.clear();
}

void jalankanFase(const char* labelBaris1, int totalDetik) {
  lcd1.setCursor(0, 0);
  lcd1.print("                "); // bersihkan baris 1 LCD 1
  lcd1.setCursor(0, 0);
  lcd1.print(labelBaris1);

  lcd2.setCursor(0, 0);
  lcd2.print("                "); // bersihkan baris 1 LCD 2
  lcd2.setCursor(0, 0);
  lcd2.print(labelBaris1);

  for (int sisa = totalDetik; sisa > 0; sisa--) {
    lcd1.setCursor(0, 1);
    lcd1.print("Sisa: ");
    lcd1.print(sisa);
    lcd1.print(" detik    ");

    lcd2.setCursor(0, 1);
    lcd2.print("Sisa: ");
    lcd2.print(sisa);
    lcd2.print(" detik    ");

    delay(1000);
  }
}

void loop() {
  // FASE 1: Arah 1 HIJAU (5 detik) | Arah 2 & 3 MERAH
  digitalWrite(hijau1, HIGH);
  digitalWrite(kuning1, LOW);
  digitalWrite(merah1, LOW);

  digitalWrite(hijau2, LOW);
  digitalWrite(kuning2, LOW);
  digitalWrite(merah2, HIGH);

  digitalWrite(hijau3, LOW);
  digitalWrite(kuning3, LOW);
  digitalWrite(merah3, HIGH);
  jalankanFase("Arah 1: HIJAU", detikHijau);

  // FASE 2: Arah 1 KUNING (2 detik) | Arah 2 & 3 MERAH
  digitalWrite(hijau1, LOW);
  digitalWrite(kuning1, HIGH);
  digitalWrite(merah1, LOW);

  digitalWrite(hijau2, LOW);
  digitalWrite(kuning2, LOW);
  digitalWrite(merah2, HIGH);

  digitalWrite(hijau3, LOW);
  digitalWrite(kuning3, LOW);
  digitalWrite(merah3, HIGH);
  jalankanFase("Arah 1: KUNING", detikKuning);

  // FASE 3: Arah 2 HIJAU (5 detik) | Arah 1 & 3 MERAH
  digitalWrite(hijau1, LOW);
  digitalWrite(kuning1, LOW);
  digitalWrite(merah1, HIGH);

  digitalWrite(hijau2, HIGH);
  digitalWrite(kuning2, LOW);
  digitalWrite(merah2, LOW);

  digitalWrite(hijau3, LOW);
  digitalWrite(kuning3, LOW);
  digitalWrite(merah3, HIGH);
  jalankanFase("Arah 2: HIJAU", detikHijau);

  // FASE 4: Arah 2 KUNING (2 detik) | Arah 1 & 3 MERAH
  digitalWrite(hijau1, LOW);
  digitalWrite(kuning1, LOW);
  digitalWrite(merah1, HIGH);

  digitalWrite(hijau2, LOW);
  digitalWrite(kuning2, HIGH);
  digitalWrite(merah2, LOW);

  digitalWrite(hijau3, LOW);
  digitalWrite(kuning3, LOW);
  digitalWrite(merah3, HIGH);
  jalankanFase("Arah 2: KUNING", detikKuning);

  // FASE 5: Arah 3 HIJAU (5 detik) | Arah 1 & 2 MERAH
  digitalWrite(hijau1, LOW);
  digitalWrite(kuning1, LOW);
  digitalWrite(merah1, HIGH);

  digitalWrite(hijau2, LOW);
  digitalWrite(kuning2, LOW);
  digitalWrite(merah2, HIGH);

  digitalWrite(hijau3, HIGH);
  digitalWrite(kuning3, LOW);
  digitalWrite(merah3, LOW);
  jalankanFase("Arah 3: HIJAU", detikHijau);

  // FASE 6: Arah 3 KUNING (2 detik) | Arah 1 & 2 MERAH
  digitalWrite(hijau1, LOW);
  digitalWrite(kuning1, LOW);
  digitalWrite(merah1, HIGH);

  digitalWrite(hijau2, LOW);
  digitalWrite(kuning2, LOW);
  digitalWrite(merah2, HIGH);

  digitalWrite(hijau3, LOW);
  digitalWrite(kuning3, HIGH);
  digitalWrite(merah3, LOW);
  jalankanFase("Arah 3: KUNING", detikKuning);
}