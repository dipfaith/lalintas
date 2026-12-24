#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <HX711_ADC.h>

// Alamat umum LCD I2C 16x2 (0x27 atau 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Konstruktor HX711_ADC(dout, sck)
const int HX711_dout = 6;
const int HX711_sck  = 7;
HX711_ADC LoadCell(HX711_dout, HX711_sck);

// Ganti dengan nilai kalibrasi hasil sketsa Calibration bawaan HX711_ADC
float calibrationValue = 696.0;

// Pin Lampu Lalu Lintas
const int pinMerah  = 2;
const int pinKuning = 3;
const int pinHijau  = 4;

// Pin Sensor IR
const int pinIR = 5;

// Variabel selisih waktu antar kendaraan
bool irTerdeteksiSebelumnya = false;
bool punyaKendaraanPertama = false;
unsigned long waktuKendaraan1 = 0;
float selisihDetik = 0.0;
int jumlahKendaraan = 0;

// Variabel berat kendaraan
float beratGram = 0.0;
const float batasBeratAktif = 5.0; // Abaikan noise kecil di bawah 5 gram

// Variabel siklus lampu lalu lintas (non-blocking)
unsigned long waktuGantiLampu = 0;
int faseLampu = 0; // 0 = Hijau, 1 = Kuning, 2 = Merah
const unsigned long durasiHijau  = 6000;
const unsigned long durasiKuning = 2000;
const unsigned long durasiMerah  = 6000;

// Variabel interval pembaruan LCD
unsigned long waktuUpdateLCD = 0;
const unsigned long intervalLCD = 250;

void setLampu(bool merah, bool kuning, bool hijau) {
  digitalWrite(pinMerah, merah ? HIGH : LOW);
  digitalWrite(pinKuning, kuning ? HIGH : LOW);
  digitalWrite(pinHijau, hijau ? HIGH : LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(pinMerah, OUTPUT);
  pinMode(pinKuning, OUTPUT);
  pinMode(pinHijau, OUTPUT);
  pinMode(pinIR, INPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Siapkan HX711...");
  lcd.setCursor(0, 1);
  lcd.print("Tare otomatis...");

  LoadCell.begin();
  unsigned long stabilizingTime = 2000; // Waktu stabilisasi tare (ms)
  boolean _tare = true;
  LoadCell.start(stabilizingTime, _tare);

  if (LoadCell.getTareTimeoutFlag()) {
    Serial.println("Timeout tare, cek wiring HX711!");
  }
  LoadCell.setCalFactor(calibrationValue);

  waktuGantiLampu = millis();
  setLampu(false, false, true); // Mulai dari lampu Hijau

  lcd.clear();
}

void loop() {
  static boolean newDataReady = false;
  unsigned long sekarang = millis();

  // 1. Perbarui data HX711 secara berkala tanpa blocking
  if (LoadCell.update()) {
    newDataReady = true;
  }
  if (newDataReady) {
    float bacaan = LoadCell.getData();
    if (bacaan < batasBeratAktif) {
      bacaan = 0.0;
    }
    beratGram = bacaan;
    newDataReady = false;
  }

  // 2. Siklus lampu lalu lintas
  if (faseLampu == 0 && (sekarang - waktuGantiLampu >= durasiHijau)) {
    faseLampu = 1;
    waktuGantiLampu = sekarang;
    setLampu(false, true, false); // Kuning
  } else if (faseLampu == 1 && (sekarang - waktuGantiLampu >= durasiKuning)) {
    faseLampu = 2;
    waktuGantiLampu = sekarang;
    setLampu(true, false, false); // Merah
  } else if (faseLampu == 2 && (sekarang - waktuGantiLampu >= durasiMerah)) {
    faseLampu = 0;
    waktuGantiLampu = sekarang;
    setLampu(false, false, true); // Hijau
  }

  // 3. Deteksi kendaraan lewat Sensor IR (LOW = terdeteksi)
  bool objekTerdeteksi = (digitalRead(pinIR) == LOW);
  if (objekTerdeteksi && !irTerdeteksiSebelumnya) {
    jumlahKendaraan++;
    if (!punyaKendaraanPertama) {
      waktuKendaraan1 = sekarang;
      punyaKendaraanPertama = true;
    } else {
      selisihDetik = (sekarang - waktuKendaraan1) / 1000.0;
      waktuKendaraan1 = sekarang;
    }

    Serial.print("Kendaraan #");
    Serial.print(jumlahKendaraan);
    Serial.print(" | Selisih: ");
    Serial.print(selisihDetik, 2);
    Serial.print(" s | Berat: ");
    Serial.print(beratGram, 1);
    Serial.println(" g");
  }
  irTerdeteksiSebelumnya = objekTerdeteksi;

  // 4. Tampilkan selisih waktu dan berat kendaraan ke LCD 16x2
  if (sekarang - waktuUpdateLCD >= intervalLCD) {
    waktuUpdateLCD = sekarang;

    lcd.setCursor(0, 0);
    lcd.print("Selisih:");
    if (!punyaKendaraanPertama) {
      lcd.print(" --.-s ");
    } else {
      lcd.print(selisihDetik, 1);
      lcd.print("s   ");
    }

    lcd.setCursor(0, 1);
    lcd.print("Berat  :");
    lcd.print(beratGram, 0);
    lcd.print("g     ");
  }
}