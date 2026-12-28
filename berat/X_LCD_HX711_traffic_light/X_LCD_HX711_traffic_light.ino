#include <HX711_ADC.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Sesuaikan pin DOUT dan SCK dengan rangkaian Anda
const int HX711_dout = 6;
const int HX711_sck = 7;

// Pin untuk setiap lampu lalu lintas
const int pinMerah  = 8;
const int pinKuning = 9;
const int pinHijau  = 10;

// Alamat I2C LCD 16x2 umumnya 0x27 (atau 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);
HX711_ADC LoadCell(HX711_dout, HX711_sck);

float calibrationValue = 200.0;   // Ganti dengan hasil kalibrasi Anda
float beratSatuBenda = 219.0;      // Contoh berat 1 benda/mobil (gram)
float ambangNol = 2.0;            // Abaikan fluktuasi kecil di bawah ambang ini

// Durasi dasar lampu 5000 ms (5 detik) sesuai kode awal
const long durasiDasarMs = 10000L;
const long minDurasiMs   = 1000L;

unsigned long tPrint = 0;
const unsigned long intervalCetak = 500;
unsigned long tPesanLCD = 0;
bool tampilPesanSementara = false;

enum StatusLampu {
  LampuMerah,
  LampuKuning,
  LampuHijau
};

StatusLampu statusLampu = LampuMerah;
unsigned long tLampu = 0;
unsigned long durasiLampuSekarang = 5000UL;

float beratTotal = 0.0;
int jumlahBenda = 0;

void tulisBaris16(uint8_t baris, const char* teks) {
  char buf[17];
  snprintf(buf, sizeof(buf), "%-16s", teks);
  buf[16] = '\0';
  lcd.setCursor(0, baris);
  lcd.print(buf);
}

void tampilLCD(const char* baris1, const char* baris2, unsigned long durasiMs = 0) {
  tulisBaris16(0, baris1);
  tulisBaris16(1, baris2);
  if (durasiMs > 0) {
    tampilPesanSementara = true;
    tPesanLCD = millis() + durasiMs;
  } else {
    tampilPesanSementara = false;
  }
}

unsigned long hitungDurasiLampu(StatusLampu lampu, int jumlahMobil) {
  long durasiMs = durasiDasarMs;

  if (lampu == LampuHijau) {
    if (jumlahMobil > 4) {
      durasiMs = durasiDasarMs + 5000L;
    } else {
      durasiMs = durasiDasarMs - 5000L;
    }
  } else if (lampu == LampuKuning) {
    durasiMs = 10000L;
  } else {
    if (jumlahMobil > 4) {
      durasiMs = durasiDasarMs - 1000L;
    } else {
      durasiMs = durasiDasarMs + 1000L;
    }
  }

  if (durasiMs < minDurasiMs) {
    durasiMs = minDurasiMs;
  }
  return (unsigned long)durasiMs;
}

void terapkanLampu(StatusLampu lampu, int jumlahMobil) {
  statusLampu = lampu;
  tLampu = millis();
  durasiLampuSekarang = hitungDurasiLampu(lampu, jumlahMobil);

  if (statusLampu == LampuMerah) {
    digitalWrite(pinMerah, HIGH);
    digitalWrite(pinKuning, LOW);
    digitalWrite(pinHijau, LOW);
  } else if (statusLampu == LampuKuning) {
    digitalWrite(pinMerah, LOW);
    digitalWrite(pinKuning, HIGH);
    digitalWrite(pinHijau, LOW);
  } else {
    digitalWrite(pinMerah, LOW);
    digitalWrite(pinKuning, LOW);
    digitalWrite(pinHijau, HIGH);
  }
}

void setup() {
  Serial.begin(57600);
  delay(10);

  pinMode(pinMerah, OUTPUT);
  pinMode(pinKuning, OUTPUT);
  pinMode(pinHijau, OUTPUT);

  lcd.init();
  lcd.backlight();
  tampilLCD("HX711_ADC Siap", "Kosongkan beban");

  terapkanLampu(LampuMerah, 0);

  LoadCell.begin();
  unsigned long stabilizingtime = 2000; // Waktu stabilisasi awal (ms)
  boolean tareSaatMulai = true;         // Otomatis tare (nol-kan) saat nyala (pastikan kosong)
  LoadCell.start(stabilizingtime, tareSaatMulai);

  if (LoadCell.getTareTimeoutFlag()) {
    Serial.println("Timeout tare, cek kabel HX711 dan pin.");
    tampilLCD("Error HX711", "Cek kabel/pin");
  } else {
    LoadCell.setCalFactor(calibrationValue);
    Serial.println("HX711_ADC siap. Pastikan kosong saat kirim 't' untuk tare.");
    tampilLCD("Mobil: 0", "Lampu: MERAH", 1500);
  }
}

void loop() {
  static boolean dataSiap = false;

  // Panggil update() sesering mungkin di loop() agar sampel baru terbaca
  if (LoadCell.update()) {
    dataSiap = true;
  }

  unsigned long sekarang = millis();
  unsigned long berlalu = sekarang - tLampu;

  // Pergantian lampu lalu lintas non-blocking berdasarkan durasi aktif
  if (berlalu >= durasiLampuSekarang) {
    if (statusLampu == LampuMerah) {
      terapkanLampu(LampuKuning, jumlahBenda);
    } else if (statusLampu == LampuKuning) {
      terapkanLampu(LampuHijau, jumlahBenda);
    } else {
      terapkanLampu(LampuMerah, jumlahBenda);
    }
    berlalu = 0;
  }

  unsigned long sisaMs = (durasiLampuSekarang > berlalu) ? (durasiLampuSekarang - berlalu) : 0;
  unsigned long sisaDetik = (sisaMs + 999UL) / 1000UL;

  if (dataSiap && (sekarang - tPrint >= intervalCetak)) {
    float bacaan = LoadCell.getData();

    if (bacaan < ambangNol) {
      bacaan = 0.0;
    }
    beratTotal = bacaan;
    jumlahBenda = round(beratTotal / beratSatuBenda);

    const char* namaLampu = (statusLampu == LampuMerah) ? "MERAH" :
                            (statusLampu == LampuKuning) ? "KUNING" : "HIJAU";

    Serial.print("Berat Total: ");
    Serial.print(beratTotal, 1);
    Serial.print(" g | Jumlah Benda: ");
    Serial.print(jumlahBenda);
    Serial.print(" | Lampu: ");
    Serial.print(namaLampu);
    Serial.print(" | Sisa: ");
    Serial.print(sisaDetik);
    Serial.println(" s");

    if (tampilPesanSementara && (sekarang >= tPesanLCD)) {
      tampilPesanSementara = false;
    }

    if (!tampilPesanSementara) {
      char strBerat[8];
      dtostrf(beratTotal, 5, 1, strBerat);

      char line1[17];
      char line2[17];
      snprintf(line1, sizeof(line1), "Mbl:%2d %5sg", jumlahBenda, strBerat);
      snprintf(line2, sizeof(line2), "%-6s Sisa:%2lus", namaLampu, sisaDetik);
      tampilLCD(line1, line2);
    }

    dataSiap = false;
    tPrint = millis();
  }

  // Kirim huruf 't' lewat Serial Monitor untuk tare tanpa memblokir loop()
  if (Serial.available() > 0) {
    char perintah = Serial.read();
    if (perintah == 't') {
      LoadCell.tareNoDelay();
      tampilLCD("Tare ulang...", "Jangan sentuh", 2000);
    }
  }

  if (LoadCell.getTareStatus()) {
    Serial.println("Tare selesai.");
    tampilLCD("Tare selesai", "Siap menimbang", 1500);
  }
}