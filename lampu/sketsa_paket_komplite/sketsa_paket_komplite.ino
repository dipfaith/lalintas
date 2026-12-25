#include <HX711_ADC.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Sesuaikan pin DOUT dan SCK dengan rangkaian Anda
const int HX711_dout = 3;
const int HX711_sck = 2;

// Pin lampu lalu lintas (sesuaikan dengan pin Arduino Anda)
const int PIN_MERAH = 8;
const int PIN_KUNING = 9;
const int PIN_HIJAU = 10;

// Alamat I2C LCD 16x2 umumnya 0x27 (atau 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);
HX711_ADC LoadCell(HX711_dout, HX711_sck);

float calibrationValue = 420.0;   // Ganti dengan hasil kalibrasi Anda
float beratSatuBenda = 20.0;      // Berat 1 benda/mobil (gram)
float ambangNol = 2.0;            // Abaikan fluktuasi kecil di bawah ambang ini
float bebanKalibrasi = 100.0;     // Ganti sesuai berat benda acuan saat kalibrasi (gram)
float batasBeratLampu = 20.0;     // Ambang batas berat lampu lalu lintas (gram)

enum FaseLampu {
  FASE_MERAH,
  FASE_KUNING,
  FASE_HIJAU
};

FaseLampu faseSekarang = FASE_MERAH;
unsigned long tMulaiFase = 0;
unsigned long durasiFaseMs = 15000;

float beratTotal = 0.0;
bool modeKalibrasi = false;
unsigned long tPrint = 0;
const unsigned long intervalCetak = 500;

void tampilLCD(const char* baris1, const char* baris2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(baris1);
  lcd.setCursor(0, 1);
  lcd.print(baris2);
}

void setLampu(bool merah, bool kuning, bool hijau) {
  digitalWrite(PIN_MERAH, merah ? HIGH : LOW);
  digitalWrite(PIN_KUNING, kuning ? HIGH : LOW);
  digitalWrite(PIN_HIJAU, hijau ? HIGH : LOW);
}

unsigned long hitungDurasiFase(FaseLampu fase, float berat) {
  if (fase == FASE_MERAH) {
    return (berat > batasBeratLampu) ? 5000UL : 15000UL;
  } else if (fase == FASE_KUNING) {
    return 8000UL;
  } else {
    return (berat > batasBeratLampu) ? 15000UL : 9000UL;
  }
}

void mulaiFase(FaseLampu faseBaru, float beratSaatIni) {
  faseSekarang = faseBaru;
  tMulaiFase = millis();
  durasiFaseMs = hitungDurasiFase(faseBaru, beratSaatIni);

  if (faseSekarang == FASE_MERAH) {
    setLampu(true, false, false);
  } else if (faseSekarang == FASE_KUNING) {
    setLampu(false, true, false);
  } else {
    setLampu(false, false, true);
  }
}

void setup() {
  Serial.begin(57600);
  delay(10);

  pinMode(PIN_MERAH, OUTPUT);
  pinMode(PIN_KUNING, OUTPUT);
  pinMode(PIN_HIJAU, OUTPUT);
  setLampu(false, false, false);

  lcd.init();
  lcd.backlight();
  tampilLCD("HX711_ADC Siap", "Stabilisasi...");

  LoadCell.begin();
  unsigned long stabilizingtime = 2000;
  boolean tareSaatMulai = true;
  LoadCell.start(stabilizingtime, tareSaatMulai);

  if (LoadCell.getTareTimeoutFlag()) {
    Serial.println("Timeout tare, cek kabel HX711 dan pin.");
    tampilLCD("Error HX711", "Cek kabel/pin");
  } else {
    LoadCell.setCalFactor(calibrationValue);
    mulaiFase(FASE_MERAH, 0.0);
    Serial.println("Siap. Kirim 't' = tare, 'r' = kalibrasi dengan beban acuan.");
    tampilLCD("Timbangan Siap", "t=Tare r=Kalibr");
  }
}

void loop() {
  static boolean dataSiap = false;

  if (LoadCell.update()) {
    dataSiap = true;
  }

  unsigned long sekarang = millis();
  unsigned long berlalu = sekarang - tMulaiFase;
  if (berlalu >= durasiFaseMs) {
    if (faseSekarang == FASE_MERAH) {
      mulaiFase(FASE_KUNING, beratTotal);
    } else if (faseSekarang == FASE_KUNING) {
      mulaiFase(FASE_HIJAU, beratTotal);
    } else {
      mulaiFase(FASE_MERAH, beratTotal);
    }
    berlalu = 0;
  }

  unsigned long sisaMs = (durasiFaseMs > berlalu) ? (durasiFaseMs - berlalu) : 0;
  unsigned long sisaDetik = (sisaMs + 999UL) / 1000UL; // Pembulatan ke atas agar 1..15s terlihat jelas

  if (dataSiap && (sekarang - tPrint >= intervalCetak)) {
    float bacaan = LoadCell.getData();

    if (bacaan < ambangNol) {
      bacaan = 0.0;
    }
    beratTotal = bacaan;

    int jumlahBenda = round(beratTotal / beratSatuBenda);

    const char* namaLampu = (faseSekarang == FASE_MERAH) ? "MERAH" :
                            (faseSekarang == FASE_KUNING) ? "KUNING" : "HIJAU";

    Serial.print("Berat Total: ");
    Serial.print(beratTotal, 1);
    Serial.print(" g | Jumlah: ");
    Serial.print(jumlahBenda);
    Serial.print(" | Lampu: ");
    Serial.print(namaLampu);
    Serial.print(" | Sisa: ");
    Serial.print(sisaDetik);
    Serial.println(" s");

    if (!modeKalibrasi) {
      char strBerat[8];
      dtostrf(beratTotal, 6, 1, strBerat);

      char kodeLampu = (faseSekarang == FASE_MERAH) ? 'M' :
                       (faseSekarang == FASE_KUNING) ? 'K' : 'H';

      char line1[17];
      char line2[17];
      snprintf(line1, sizeof(line1), "Berat:%s g", strBerat);
      snprintf(line2, sizeof(line2), "%c Sisa:%2lus", kodeLampu, sisaDetik);
      tampilLCD(line1, line2);
    }

    dataSiap = false;
    tPrint = millis();
  }

  // 't' = tare ulang, 'r' = kalibrasi memakai bebanKalibrasi di atas timbangan
  if (Serial.available() > 0) {
    char perintah = Serial.read();
    if (perintah == 't') {
      LoadCell.tareNoDelay();
      tampilLCD("Tare ulang...", "Jangan sentuh");
    } else if (perintah == 'r') {
      modeKalibrasi = true;
      tampilLCD("Kalibrasi...", "Tunggu sebentar");
      LoadCell.refreshDataSet();
      calibrationValue = LoadCell.getNewCalibration(bebanKalibrasi);
      LoadCell.setCalFactor(calibrationValue);
      modeKalibrasi = false;

      Serial.print("Calibration factor baru: ");
      Serial.println(calibrationValue, 2);

      char strCal[9];
      dtostrf(calibrationValue, 7, 1, strCal);

      char calLine[17];
      snprintf(calLine, sizeof(calLine), "Cal:%s", strCal);
      tampilLCD("Kalibrasi Selesai", calLine);
      tPrint = millis() + 1500;
    }
  }

  if (LoadCell.getTareStatus()) {
    Serial.println("Tare selesai.");
    tampilLCD("Tare selesai", "Siap menimbang");
  }
}

