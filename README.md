# Perancangan Kendali Kecepatan Motor DC Brushed Menggunakan PID Diskrit Berbasis Mikrokontroler Arduino Uno dengan Umpan Balik Sensor Optocoupler – Kelompok 10

Tugas Besar Sistem Kendali dan Mekanika (ACK3AAB3) – BS1TK-48-REG-06

## Anggota
- Haykal Ihsan Raditya (101032430011) – Hardware & Wiring
- Mahesa Aria Sadiwa (101032400233) – Firmware, PID & Pemodelan
- Aprin Dilan Fadlah Kusuma (101032400120) – Pengujian & Analisis data

## Perangkat Keras
- Arduino Uno (ATmega328P)
- Motor DC brushed RS-385 12 V
- Modul MOSFET IRF520 + dioda flyback 1N4007
- Sensor kecepatan optocoupler LM393 + piringan encoder 20 lubang
- Adaptor 12 V 2 A

## Wiring
| Arduino | Komponen |
|---|---|
| D9 | SIG modul IRF520 (PWM 10-bit, ≈15,6 kHz) |
| D2 | DO sensor optocoupler |
| 5V | VCC sensor |
| GND | GND sensor, GND modul IRF520 |

## Isi Repositori

**Program**
- `program_awal_openloop.ino` – program awal uji open-loop (PWM manual, RPM dihitung per 0,5 s); dipakai untuk identifikasi motor (Tabel 2.1)
- `PID_Motor_Kelompok10_v2.ino` – program final (PID diskrit, Ta = 0,1 s)

**Data uji – folder `data/` (log Serial Monitor)**
- `tabel_2_1_identifikasi_openloop.txt` – identifikasi motor PWM 141–200 (Tabel 2.1), diambil dengan program awal
- `openloop_duty_cycle.txt` – uji duty cycle 10–100 % (Subbab 3.2)
- `openloop_pwm148_160.txt` – uji open-loop PWM 148 dan 160 (Subbab 3.3)
- `v1.txt`, `v2.txt` – Variasi 1 (hanya P) dan Variasi 2 (Ki besar)
- `v3_uji1.txt` … `v3_uji5.txt` – Variasi 3 (PID optimal), 5 kali repetisi
- `gangguan.txt` – uji ketahanan gangguan (Subbab 3.5)

**Script MATLAB – folder `matlab/`**
- `simulasi_pid_motor_10bit.m` – Gambar 2.2 Simulasi step response
- `grafik_openloop.m` – Gambar 3.4 dan 3.5 Karakteristik open-loop
- `gambar_3_6.m` – Gambar 3.6 Step response variasi tuning
- `gambar_3_7.m` – Gambar 3.7 Respons gangguan

**Diagram – folder `drawio_kelompok10/`** (buka di https://app.diagrams.net)
- `gambar_2_1_diagram_blok.drawio` – Gambar 2.1 Diagram blok closed-loop
- `gambar_3_1_skema_wiring.drawio` – Gambar 3.1 Skema wiring sistem
- `gambar_3_3_diagram_alir.drawio` – Gambar 3.3 Diagram alir program PID

**Foto**
- `Foto Realisasi Alat Tubes Kel 10.jpeg` – Gambar 3.2 Foto realisasi alat

## Cara Pakai
1. Upload program ke Arduino Uno, buka Serial Monitor (9600 bps).
2. Perintah:
   - `sp 3000` – mode PID dengan setpoint 3000 RPM
   - `stop` – hentikan motor
   - angka (misal `150`) – mode manual PWM (0–1023)
   - `kp 0.01488`, `ki 0.07442`, `kd 0` – ubah gain
3. Output CSV mode PID: `waktu_s,setpoint,RPM,error,PWM`

## Parameter PID Optimal
Kp = 0,01488 · Ki = 0,07442 · Kd = 0

## Hasil (rata-rata 5 pengujian)
| Parameter | Target | Hasil |
|---|---|---|
| Settling time (Ts) | ≤ 2 s | 1,34 s |
| Maximum overshoot (Mp) | ≤ 10 % | 1,06 % |
| Steady-state error (ess) | ≤ 2 % | 0,14 % |
