#include <HX711_ADC.h>

// Sesuaikan pin DOUT dan SCK dengan rangkaian Anda
const int HX711_dout = 6;
const int HX711_sck = 7;

// Pin lampu lalu lintas (sesuaikan dengan pin Arduino Anda)
const int PIN_MERAH = 8;
const int PIN_KUNING = 9;
const int PIN_HIJAU = 10;

HX711_ADC LoadCell(HX711_dout, HX711_sck);

float calibrationValue = 600.0;   // Ganti dengan hasil kalibrasi Anda
float beratSatuBenda = 219.0;      // Contoh berat 1 benda/mobil (gram)
float ambangNol = 2.0;            // Abaikan fluktuasi kecil di bawah ambang ini
float batasBeratLampu = 80.0;     // Ambang batas berat lampu lalu lintas (gram)

enum FaseLampu {
  FASE_HIJAU,
  FASE_KUNING,
  FASE_MERAH
};

FaseLampu faseSekarang = FASE_HIJAU;
unsigned long tMulaiFase = 0;
unsigned long durasiFaseMs = 5000UL;
float beratTotal = 0.0;

unsigned long tPrint = 0;
const unsigned long intervalCetak = 500;

void setLampu(bool hijau, bool kuning, bool merah) {
  digitalWrite(PIN_HIJAU, hijau ? HIGH : LOW);
  digitalWrite(PIN_KUNING, kuning ? HIGH : LOW);
  digitalWrite(PIN_MERAH, merah ? HIGH : LOW);
}

unsigned long hitungDurasiFase(FaseLampu fase, float berat) {
  if (fase == FASE_HIJAU) {
    return (berat > batasBeratLampu) ? 20000UL : 5000UL;
  } else if (fase == FASE_KUNING) {
    return 10000UL;
  } else {
    return (berat < batasBeratLampu) ? 20000UL : 5000UL;
  }
}

void mulaiFase(FaseLampu faseBaru, float beratSaatIni) {
  faseSekarang = faseBaru;
  tMulaiFase = millis();
  durasiFaseMs = hitungDurasiFase(faseBaru, beratSaatIni);

  if (faseSekarang == FASE_HIJAU) {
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

  pinMode(PIN_HIJAU, OUTPUT);
  pinMode(PIN_KUNING, OUTPUT);
  pinMode(PIN_MERAH, OUTPUT);
  setLampu(false, false, false);

  LoadCell.begin();
  unsigned long stabilizingtime = 2000; // Waktu stabilisasi awal (ms)
  boolean tareSaatMulai = true;         // Otomatis tare (nol-kan) saat nyala
  LoadCell.start(stabilizingtime, tareSaatMulai);

  if (LoadCell.getTareTimeoutFlag()) {
    Serial.println("Timeout tare, cek kabel HX711 dan pin.");
  } else {
    LoadCell.setCalFactor(calibrationValue);
    mulaiFase(FASE_HIJAU, 0.0);
    Serial.println("HX711_ADC siap. Kirim 't' untuk tare ulang.");
  }
}

void loop() {
  static boolean dataSiap = false;

  // Panggil update() sesering mungkin di loop() agar sampel baru terbaca
  if (LoadCell.update()) {
    dataSiap = true;
  }

  unsigned long sekarang = millis();
  unsigned long berlalu = sekarang - tMulaiFase;
  if (berlalu >= durasiFaseMs) {
    if (faseSekarang == FASE_HIJAU) {
      mulaiFase(FASE_KUNING, beratTotal);
    } else if (faseSekarang == FASE_KUNING) {
      mulaiFase(FASE_MERAH, beratTotal);
    } else {
      mulaiFase(FASE_HIJAU, beratTotal);
    }
    berlalu = 0;
  }

  unsigned long sisaMs = (durasiFaseMs > berlalu) ? (durasiFaseMs - berlalu) : 0;
  unsigned long sisaDetik = (sisaMs + 999UL) / 1000UL;

  if (dataSiap && (sekarang - tPrint >= intervalCetak)) {
    float bacaan = LoadCell.getData();

    if (bacaan < ambangNol) {
      bacaan = 0.0;
    }
    beratTotal = bacaan;

    int jumlahBenda = round(beratTotal / beratSatuBenda);

    const char* namaLampu = (faseSekarang == FASE_HIJAU) ? "HIJAU" :
                            (faseSekarang == FASE_KUNING) ? "KUNING" : "MERAH";

    Serial.print("Berat Total: ");
    Serial.print(beratTotal, 1);
    Serial.print(" g | Jumlah Benda: ");
    Serial.print(jumlahBenda);
    Serial.print(" | Lampu: ");
    Serial.print(namaLampu);
    Serial.print(" | Sisa: ");
    Serial.print(sisaDetik);
    Serial.println(" s");

    dataSiap = false;
    tPrint = millis();
  }

  // Kirim huruf 't' lewat Serial Monitor untuk tare tanpa memblokir loop()
  if (Serial.available() > 0) {
    char perintah = Serial.read();
    if (perintah == 't') {
      LoadCell.tareNoDelay();
    }
  }

  if (LoadCell.getTareStatus()) {
    Serial.println("Tare selesai.");
  }
}
