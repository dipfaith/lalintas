// Mendefinisikan pin untuk setiap lampu
const int pinMerah  = 8;
const int pinKuning = 9;
const int pinHijau  = 10;

// Waktu tunda dalam milidetik (5000 ms = 5 detik)
const int waktuTunda = 5000;

void setup() {
  // Mengatur semua pin LED sebagai OUTPUT
  pinMode(pinMerah, OUTPUT);
  pinMode(pinKuning, OUTPUT);
  pinMode(pinHijau, OUTPUT);
}

void loop() {
  // 1. Lampu MERAH menyala selama 5 detik
  digitalWrite(pinMerah, HIGH);
  digitalWrite(pinKuning, LOW);
  digitalWrite(pinHijau, LOW);
  delay(waktuTunda);

  // 2. Lampu KUNING menyala selama 5 detik
  digitalWrite(pinMerah, LOW);
  digitalWrite(pinKuning, HIGH);
  digitalWrite(pinHijau, LOW);
  delay(waktuTunda);

  // 3. Lampu HIJAU menyala selama 5 detik
  digitalWrite(pinMerah, LOW);
  digitalWrite(pinKuning, LOW);
  digitalWrite(pinHijau, HIGH);
  delay(waktuTunda);
}