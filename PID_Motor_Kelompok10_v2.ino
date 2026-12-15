// Kendali Kecepatan Motor DC dengan PID Diskrit - Kelompok 10
// Arduino Uno | PWM 10-bit (0-1023) ±15,6 kHz di pin 9 | sensor optocoupler di pin 2
// Ta = 0,1 detik | RPM metode periode | PID + bias + zona mati + pembatas error
// Dorongan awal: mulai PWM 180, naik +10 tiap Ta jika motor belum berputar (maks 250),
// dan langsung dihentikan begitu sensor mendeteksi putaran (3 pulsa)
//
// Perintah di Serial Monitor (9600, Newline):
//   180      -> mode manual: PWM tetap 180 (uji open-loop, pakai soft start)
//   sp 3000  -> mode PID: kecepatan dijaga di 3000 RPM
//   stop     -> motor berhenti
//   kp 0.01488 | ki 0.07442 | kd 0  -> ganti parameter PID

volatile unsigned long pulsa = 0;
volatile unsigned long waktuTerakhir = 0;
volatile unsigned long tAwal = 0;       // waktu pulsa pertama dalam satu Ta (mikrodetik)
volatile unsigned long tAkhir = 0;      // waktu pulsa terakhir dalam satu Ta (mikrodetik)

const unsigned long JEDA_MIN = 100;     // debounce sensor (mikrodetik)
const int JUMLAH_LUBANG = 20;           // jumlah lubang piringan
const unsigned long TA_MS = 100;        // periode sampling Ta (ms)
const float TA = TA_MS / 1000.0;        // periode sampling Ta (detik)
const int PWM_MAKS = 1023;              // resolusi PWM 10-bit
const int PWM_MULAI = 180;              // dorongan awal saat motor masih diam
const int KICK_NAIK = 10;               // kenaikan dorongan awal tiap Ta jika motor belum berputar
const int KICK_MAKS = 250;              // batas dorongan awal

// Model plant dari Bab 2.2 (untuk menghitung bias)
const float K_PLANT = 53.75;            // RPM per satuan PWM 10-bit
const float U0 = 85.9;                  // deadzone (PWM 10-bit)

const float ZONA_MATI = 30.0;           // error <= 30 RPM (1%) dianggap 0 oleh PID
const float BATAS_ERROR = 200.0;        // error yang diolah PID dibatasi ±200 RPM

// Parameter PID (nilai awal = Variasi 3 hasil simulasi Bab 2.4)
float Kp = 0.01488;
float Ki = 0.07442;
float Kd = 0.0;

bool modePID = false;                   // false = manual (open-loop), true = PID
float setpoint = 0;                     // kecepatan target (RPM)
float integral = 0;
float errorLama = 0;
float rpm = 0;

int pwmTarget = 0;                      // PWM tujuan mode manual (0-1023)
int pwmSekarang = 0;                    // PWM yang sedang diberikan ke motor
unsigned long waktuRamp = 0;
unsigned long waktuSampling = 0;
unsigned long waktuMulai = 0;           // waktu perintah terakhir (untuk kolom waktu_s)
unsigned long tReferensi = 0;           // waktu pulsa terakhir pada Ta sebelumnya
bool adaReferensi = false;

int kickPWM = PWM_MULAI;                // besar dorongan awal saat ini
bool kickAktif = false;                 // true = PWM sedang berisi dorongan awal
int pwmBias = 0;                        // PWM bias (dipakai setelah dorongan awal dihentikan)

// Interrupt: catat jumlah pulsa serta waktu pulsa pertama dan terakhir
void hitung() {
  unsigned long sekarang = micros();
  if (sekarang - waktuTerakhir >= JEDA_MIN) {
    if (pulsa == 0) tAwal = sekarang;
    tAkhir = sekarang;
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

bool semuaAngka(String s) {
  for (unsigned int i = 0; i < s.length(); i++) {
    if (s[i] < '0' || s[i] > '9') return false;
  }
  return true;
}

void tampilkanPengaturan() {
  Serial.print("# Setpoint="); Serial.print(setpoint, 0);
  Serial.print(" RPM | Kp="); Serial.print(Kp, 5);
  Serial.print(" Ki="); Serial.print(Ki, 5);
  Serial.print(" Kd="); Serial.println(Kd, 5);
}

// Baca perintah dari Serial Monitor
void bacaPerintah() {
  if (Serial.available() == 0) return;
  String s = Serial.readStringUntil('\n');
  s.trim();
  s.toLowerCase();
  if (s.length() == 0) return;

  if (s == "stop") {
    modePID = false;
    setpoint = 0;
    pwmTarget = 0;
    pwmSekarang = 0;
    kickAktif = false;
    tulisPWM(0);
    Serial.println("# Motor berhenti");
  } else if (s.startsWith("sp ")) {
    float spBaru = s.substring(3).toFloat();
    if (!modePID || setpoint <= 0) {    // baru masuk mode PID: reset PID
      integral = 0;
      errorLama = 0;
      kickPWM = PWM_MULAI;
    }
    modePID = true;
    setpoint = spBaru;
    waktuMulai = millis();
    tampilkanPengaturan();
    Serial.println("waktu_s,setpoint,RPM,error,PWM");
  } else if (s.startsWith("kp ")) {
    Kp = s.substring(3).toFloat();
    tampilkanPengaturan();
  } else if (s.startsWith("ki ")) {
    Ki = s.substring(3).toFloat();
    tampilkanPengaturan();
  } else if (s.startsWith("kd ")) {
    Kd = s.substring(3).toFloat();
    tampilkanPengaturan();
  } else if (semuaAngka(s) && s.toInt() <= PWM_MAKS) {
    modePID = false;                    // angka saja = mode manual
    setpoint = 0;
    kickAktif = false;
    pwmTarget = s.toInt();
    waktuMulai = millis();
    Serial.print("# PWM manual: ");
    Serial.println(pwmTarget);
    Serial.println("waktu_s,PWM,duty_persen,pulsa,RPM");
  } else {
    Serial.println("# Perintah tidak dikenal");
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

  Serial.println("# Ketik angka 0-1023 (PWM manual) atau sp 3000 (PID)");
  Serial.println("# Perintah lain: stop | kp 0.01488 | ki 0.07442 | kd 0");
  tampilkanPengaturan();
  waktuSampling = millis();
}

void loop() {
  bacaPerintah();
  unsigned long sekarang = millis();

  // 0. Dorongan awal dihentikan begitu motor mulai berputar (sudah ada 3 pulsa)
  if (kickAktif) {
    noInterrupts();
    unsigned long nSementara = pulsa;
    interrupts();
    if (nSementara >= 3) {
      kickAktif = false;
      pwmSekarang = pwmBias;
      tulisPWM(pwmSekarang);
    }
  }

  // 1. Mode manual: soft start, PWM naik/turun 20 langkah setiap 10 ms
  if (!modePID && sekarang - waktuRamp >= 10) {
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

  // 2. Setiap Ta = 0,1 detik: hitung RPM, jalankan PID, kirim data
  if (sekarang - waktuSampling >= TA_MS) {
    waktuSampling += TA_MS;

    // 2a. Ambil data pulsa selama Ta
    noInterrupts();
    unsigned long n = pulsa;
    unsigned long t1 = tAwal;
    unsigned long t2 = tAkhir;
    pulsa = 0;
    interrupts();

    // 2b. Hitung RPM dengan metode periode (waktu antar-pulsa)
    if (n >= 1 && adaReferensi) {
      rpm = n * 60000000.0 / (JUMLAH_LUBANG * (float)(t2 - tReferensi));
    } else if (n >= 2) {
      rpm = (n - 1) * 60000000.0 / (JUMLAH_LUBANG * (float)(t2 - t1));
    } else {
      rpm = 0;
    }
    if (n >= 1) {
      tReferensi = t2;
      adaReferensi = true;
    } else {
      adaReferensi = false;
    }

    // 2c. Mode PID: PID diskrit + bias + zona mati + pembatas error
    float error = setpoint - rpm;
    if (modePID) {
      int pwm = 0;
      kickAktif = false;
      if (setpoint <= 0) {
        integral = 0;
        errorLama = 0;
      } else {
        float bias = U0 + setpoint / K_PLANT;                        // bias dari model plant
        float errorPID = (abs(error) <= ZONA_MATI) ? 0 : error;      // zona mati ±1%
        errorPID = constrain(errorPID, -BATAS_ERROR, BATAS_ERROR);   // pembatas error ±200 RPM

        float integralBaru = integral + errorPID * TA;
        float turunan = (errorPID - errorLama) / TA;
        float u = bias + Kp * errorPID + Ki * integralBaru + Kd * turunan;

        if (u > PWM_MAKS) u = PWM_MAKS;          // saturasi atas
        else if (u < 0) u = 0;                   // saturasi bawah
        else integral = integralBaru;            // anti-windup

        errorLama = errorPID;
        pwm = (int)(u + 0.5);                    // bulatkan ke 0-1023
        pwmBias = (int)(bias + 0.5);

        if (rpm == 0) {                          // motor masih diam: dorongan awal
          if (pwm < kickPWM) {
            pwm = kickPWM;
            kickAktif = true;
          }
          kickPWM = min(kickPWM + KICK_NAIK, KICK_MAKS);   // naik bertahap jika belum berputar
        } else {
          kickPWM = PWM_MULAI;
        }
      }
      pwmSekarang = pwm;
      pwmTarget = pwm;
      tulisPWM(pwmSekarang);
    }

    // 2d. Kirim data (CSV) untuk grafik
    float waktu = (sekarang - waktuMulai) / 1000.0;
    if (modePID && setpoint > 0) {
      Serial.print(waktu, 1);
      Serial.print(",");
      Serial.print(setpoint, 0);
      Serial.print(",");
      Serial.print(rpm, 0);
      Serial.print(",");
      Serial.print(error, 0);
      Serial.print(",");
      Serial.println(pwmSekarang);
    } else if (!modePID && (pwmTarget > 0 || pwmSekarang > 0)) {
      Serial.print(waktu, 1);
      Serial.print(",");
      Serial.print(pwmSekarang);
      Serial.print(",");
      Serial.print(pwmSekarang * 100.0 / PWM_MAKS, 1);
      Serial.print(",");
      Serial.print(n);
      Serial.print(",");
      Serial.println(rpm, 0);
    }
  }
}
