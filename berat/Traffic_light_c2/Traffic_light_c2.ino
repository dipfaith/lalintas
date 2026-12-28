#include <HX711_ADC.h>

// Sesuaikan pin DOUT dan SCK dengan rangkaian Anda
const int HX711_dout = 6;
const int HX711_sck = 7;

// Pin untuk setiap lampu lalu lintas
const int pinMerah  = 8;
const int pinKuning = 9;
const int pinHijau  = 10;

// Durasi dasar lampu dalam milidetik (Hijau 5s, Kuning 2s, Merah 4s)
const unsigned long durasiHijau  = 15000UL;
const unsigned long durasiKuning = 2000UL; 
const unsigned long durasiMerah  = 4000UL;

HX711_ADC LoadCell(HX711_dout, HX711_sck);

float calibrationValue = 400.0;   // Ganti dengan hasil kalibrasi Anda
float beratSatuBenda = 320.0;      // Contoh berat 1 benda/mobil (gram)
float ambangNol = 2.0;            // Abaikan fluktuasi kecil di bawah ambang ini

unsigned long tPrint = 0;
const unsigned long intervalCetak = 200;

enum StatusLampu {
  LampuMerah,
  LampuKuning,
  LampuHijau
};

StatusLampu statusLampu = LampuMerah;
unsigned long tLampu = 0;
unsigned long durasiLampuAktif = durasiMerah;

int jumlahBenda = 0;
bool bendaSedangDitaruh = false;

unsigned long ambilDurasiLampu(StatusLampu lampu) {
  if (lampu == LampuHijau) {
    return durasiHijau;
  } else if (lampu == LampuKuning) {
    return durasiKuning;
  } else {
    return durasiMerah;
  }
}

void terapkanLampu(StatusLampu lampu) {
  statusLampu = lampu;
  tLampu = millis();
  durasiLampuAktif = ambilDurasiLampu(lampu);

  if (statusLampu == LampuHijau) {
    jumlahBenda = 0;
    bendaSedangDitaruh = false;
  }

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
  terapkanLampu(LampuMerah);

  LoadCell.begin();
  unsigned long stabilizingtime = 2000; // Waktu stabilisasi awal (ms)
  boolean tareSaatMulai = true;         // Otomatis tare (nol-kan) saat nyala
  LoadCell.start(stabilizingtime, tareSaatMulai);

  if (LoadCell.getTareTimeoutFlag()) {
    Serial.println("Timeout tare, cek kabel HX711 dan pin.");
  } else {
    LoadCell.setCalFactor(calibrationValue);
    Serial.println("HX711_ADC siap. Kirim 't' untuk tare ulang.");
  }
}

void loop() {
  static boolean dataSiap = false;

  // Panggil update() sesering mungkin di loop() agar sampel baru terbaca
  if (LoadCell.update()) {
    dataSiap = true;
  }

  // Pergantian lampu lalu lintas non-blocking sesuai durasi tiap fase
  if (millis() - tLampu >= durasiLampuAktif) {
    if (statusLampu == LampuMerah) {
      terapkanLampu(LampuKuning);
    } else if (statusLampu == LampuKuning) {
      terapkanLampu(LampuHijau);
    } else {
      terapkanLampu(LampuMerah);
    }
  }

  if (dataSiap && (millis() - tPrint >= intervalCetak)) {
    float beratTotal = LoadCell.getData();

    if (beratTotal < ambangNol) {
      beratTotal = 0.0;
    }

    int bendaTerbacaSaatIni = round(beratTotal / beratSatuBenda);

    if (statusLampu == LampuHijau) {
      if (bendaTerbacaSaatIni >= 1 && !bendaSedangDitaruh) {
        jumlahBenda++;
        bendaSedangDitaruh = true;
      } else if (bendaTerbacaSaatIni == 0) {
        bendaSedangDitaruh = false;
      }
    } else {
      jumlahBenda = bendaTerbacaSaatIni;
      bendaSedangDitaruh = false;
    }

    Serial.print("Berat Total: ");
    Serial.print(beratTotal, 1);
    Serial.print(" g | Jumlah Benda: ");
    Serial.println(jumlahBenda);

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