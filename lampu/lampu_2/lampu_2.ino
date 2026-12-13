// Pin Arah 1
const int hijau1  = 10;
const int kuning1 = 9;
const int merah1  = 8;

// Pin Arah 2
const int hijau2  = 5;
const int kuning2 = 6;
const int merah2  = 7;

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
}

void loop() {
  // FASE 1: Arah 1 HIJAU (5 detik) | Arah 2 MERAH
  digitalWrite(hijau1, HIGH);
  digitalWrite(kuning1, LOW);
  digitalWrite(merah1, LOW);

  digitalWrite(hijau2, LOW);
  digitalWrite(kuning2, LOW);
  digitalWrite(merah2, HIGH);
  delay(waktuHijau);

  // FASE 2: Arah 1 KUNING (2 detik) | Arah 2 tetap MERAH
  digitalWrite(hijau1, LOW);
  digitalWrite(kuning1, HIGH);
  digitalWrite(merah1, LOW);

  digitalWrite(hijau2, LOW);
  digitalWrite(kuning2, LOW);
  digitalWrite(merah2, HIGH);
  delay(waktuKuning);

  // FASE 3: Arah 1 MERAH | Arah 2 HIJAU (5 detik)
  digitalWrite(hijau1, LOW);
  digitalWrite(kuning1, LOW);
  digitalWrite(merah1, HIGH);

  digitalWrite(hijau2, HIGH);
  digitalWrite(kuning2, LOW);
  digitalWrite(merah2, LOW);
  delay(waktuHijau);

  // FASE 4: Arah 1 tetap MERAH | Arah 2 KUNING (2 detik)
  digitalWrite(hijau1, LOW);
  digitalWrite(kuning1, LOW);
  digitalWrite(merah1, HIGH);

  digitalWrite(hijau2, LOW);
  digitalWrite(kuning2, HIGH);
  digitalWrite(merah2, LOW);
  delay(waktuKuning);
}