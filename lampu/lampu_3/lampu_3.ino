// Pin Arah 1 (tetap seperti semula)
const int hijau1  = 10;
const int kuning1 = 9;
const int merah1  = 8;

// Pin Arah 2 (tetap seperti semula)
const int hijau2  = 5;
const int kuning2 = 6;
const int merah2  = 7;

// Pin Arah 3 (tambahan baru)
const int hijau3  = 2;
const int kuning3 = 3;
const int merah3  = 4;

// Durasi waktu (dalam milidetik)
const int waktuHijau  = 5000; // 5 detik
const int waktuKuning = 2000; // 2 detik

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
  delay(waktuHijau);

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
  delay(waktuKuning);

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
  delay(waktuHijau);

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
  delay(waktuKuning);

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
  delay(waktuHijau);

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
  delay(waktuKuning);
}

