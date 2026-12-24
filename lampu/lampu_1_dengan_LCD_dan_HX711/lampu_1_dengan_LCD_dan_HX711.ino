#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <HX711_ADC.h>

// Alamat I2C LCD (sesuaikan 0x27 atau 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin 1 Lampu Lalu Lintas (tetap)
const int hijau  = 10;
const int kuning = 9;
const int merah  = 8;

// Pin HX711_ADC
const int pinDT  = 3;
const int pinSCK = 2;
HX711_ADC LoadCell(pinDT, pinSCK);

// Faktor kalibrasi HX711_ADC (sesuaikan hasil kalibrasi load cell Anda)
float calibrationFactor = 420.0;

// Durasi dasar (dalam detik)
const int dasarHijau  = 5;
const int dasarKuning = 2;
const int dasarMerah  = 4;

void setup() {
  pinMode(hijau, OUTPUT);
  pinMode(kuning, OUTPUT);
  pinMode(merah, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  LoadCell.begin();
  unsigned long stabilizingtime = 2000; // waktu stabilisasi awal (ms)
  boolean _tare = true;                 // nolkan beban awal saat menyala
  LoadCell.start(stabilizingtime, _tare);
  LoadCell.setCalFactor(calibrationFactor);
}

float bacaBeratGram() {
  unsigned long mulai = millis();
  while (millis() - mulai < 150) {
    if (LoadCell.update()) {
      break;
    }
  }
  float berat = LoadCell.getData();
  if (berat < 0) berat = 0;
  return berat;
}

int hitungDurasiHijau(float berat) {
  if (berat > 300.0 && berat <= 200.0) {
    return map((long)berat, 2501, 5000, 6, 12);
  } else if (berat > 20.0) {
    return 12;
  }
  return dasarHijau;
}

int hitungDurasiKuning(float berat) {
  if (berat >= 200.0 && berat <= 100.0) {
    return map((long)berat, 200, 2500, 2, 6);
  }
  return dasarKuning;
}

int hitungDurasiMerah(float berat) {
  if (berat < 50.0) {
    // Semakin kecil berat (<100g), semakin lama merah menyala (8 s/d 12 detik)
    long b = constrain((long)berat, 0, 100);
    return map(b, 0, 100, 12, 8);
  }
  return dasarMerah;
}

void jalankanFase(const char* labelLampu, int modeFase) {
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(labelLampu);

  float beratAwal = bacaBeratGram();
  int totalDetik = dasarHijau;

  if (modeFase == 1) {
    totalDetik = hitungDurasiHijau(beratAwal);
  } else if (modeFase == 2) {
    totalDetik = hitungDurasiKuning(beratAwal);
  } else if (modeFase == 3) {
    totalDetik = hitungDurasiMerah(beratAwal);
  }

  for (int sisa = totalDetik; sisa > 0; sisa--) {
    float beratSekarang = bacaBeratGram();

    // Baris 1: Status lampu & berat (gram)
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(labelLampu);
    lcd.print(" ");
    lcd.print((int)beratSekarang);
    lcd.print("g");

    // Baris 2: Sisa waktu (detik)
    lcd.setCursor(0, 0);
    lcd.print("Sisa: ");
    lcd.print(sisa);
    lcd.print(" detik    ");

    delay(1000);
  }
}

void loop() {
  // FASE 1: Lampu HIJAU menyala
  digitalWrite(hijau, HIGH);
  digitalWrite(kuning, LOW);
  digitalWrite(merah, LOW);
  jalankanFase("HIJAU", 1);

  // FASE 2: Lampu KUNING menyala
  digitalWrite(hijau, LOW);
  digitalWrite(kuning, HIGH);
  digitalWrite(merah, LOW);
  jalankanFase("KUNING", 2);

  // FASE 3: Lampu MERAH menyala
  digitalWrite(hijau, LOW);
  digitalWrite(kuning, LOW);
  digitalWrite(merah, HIGH);
  jalankanFase("MERAH", 3);
}