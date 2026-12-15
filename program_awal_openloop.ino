// Tes motor + pembacaan RPM - Kelompok 10
// PWM 10-bit (0-1023) di pin 9, frekuensi ±15,6 kHz

volatile unsigned long pulsa = 0;
volatile unsigned long waktuTerakhir = 0;

const unsigned long JEDA_MIN = 100;     // debounce sensor (mikrodetik)
const int JUMLAH_LUBANG = 20;           // jumlah lubang piringan
const unsigned long PERIODE_MS = 500;   // selang hitung RPM (ms)
const int PWM_MAKS = 1023;              // resolusi PWM 10-bit

int pwmTarget = 0;                      // PWM tujuan (0-1023, diisi lewat Serial Monitor)
int pwmSekarang = 0;                    // PWM yang sedang diberikan (naik perlahan)
unsigned long waktuRamp = 0;
unsigned long waktuCetak = 0;

void hitung() {
  unsigned long sekarang = micros();
  if (sekarang - waktuTerakhir >= JEDA_MIN) {
    pulsa++;
    waktuTerakhir = sekarang;
  }
}

// Atur PWM 10-bit pin 9 (OC1A)
void tulisPWM(int nilai) {
  if (nilai <= 0) {
    TCCR1A &= ~(1 << COM1A1);   // lepas PWM dari pin 9
    digitalWrite(9, LOW);       // motor benar-benar mati
  } else {
    if (nilai > PWM_MAKS) nilai = PWM_MAKS;
    OCR1A = nilai;
    TCCR1A |= (1 << COM1A1);    // sambungkan PWM ke pin 9
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(9, OUTPUT);
  digitalWrite(9, LOW);

  // Timer1: Fast PWM 10-bit, tanpa prescaler -> 16 MHz / 1024 = ±15,6 kHz
  TCCR1A = (1 << WGM11) | (1 << WGM10);
  TCCR1B = (1 << WGM12) | (1 << CS10);
  OCR1A = 0;

  pinMode(2, INPUT);
  attachInterrupt(digitalPinToInterrupt(2), hitung, RISING);

  Serial.println("Ketik nilai PWM (0-1023) lalu tekan Enter");
  Serial.println("waktu_ms,PWM,duty_persen,pulsa,RPM");
  waktuCetak = millis();
}

void loop() {
  unsigned long sekarang = millis();

  // 1. Baca nilai PWM baru dari Serial Monitor
  if (Serial.available() > 0) {
    String masukan = Serial.readStringUntil('\n');
    masukan.trim();
    if (masukan.length() > 0) {
      int nilai = masukan.toInt();
      if (nilai >= 0 && nilai <= PWM_MAKS) {
        pwmTarget = nilai;
        Serial.print("PWM target diubah ke: ");
        Serial.println(pwmTarget);
      }
    }
  }

  // 2. Soft start: PWM naik/turun 20 langkah setiap 10 ms
  if (sekarang - waktuRamp >= 10) {
    waktuRamp = sekarang;
    if (pwmSekarang < pwmTarget) {
      pwmSekarang += 20;
      if (pwmSekarang > pwmTarget) pwmSekarang = pwmTarget;
    } else if (pwmSekarang > pwmTarget) {
      pwmSekarang -= 20;
      if (pwmSekarang < pwmTarget) pwmSekarang = pwmTarget;
    }
    tulisPWM(pwmSekarang);
  }

  // 3. Hitung dan tampilkan RPM setiap 0,5 detik
  if (sekarang - waktuCetak >= PERIODE_MS) {
    waktuCetak += PERIODE_MS;
    noInterrupts();
    unsigned long n = pulsa;
    pulsa = 0;
    interrupts();

    float rpm = n * 60000.0 / (JUMLAH_LUBANG * PERIODE_MS);
    float duty = pwmSekarang * 100.0 / PWM_MAKS;

    Serial.print(sekarang);
    Serial.print(",");
    Serial.print(pwmSekarang);
    Serial.print(",");
    Serial.print(duty, 1);
    Serial.print(",");
    Serial.print(n);
    Serial.print(",");
    Serial.println(rpm);
  }
}