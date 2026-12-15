# Kendali Kecepatan Motor DC dengan PID Diskrit – Kelompok 10

Tugas Besar Sistem Kendali dan Mekanika (ACK3AAB3) – BS1TK-48-REG-06

## Anggota
- Haykal Ihsan Raditya (101032430011) – Hardware & Wiring
- Mahesa Aria Sadiwa (101032400233) – Firmware, PID & Pemodelan
- Aprin Dilan Fadlah Kusuma (101032400120) – Pengujian & Analisis Data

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
- `PID_Motor_Kelompok10_v2.ino` – program final (PID diskrit, Ta = 0,1 s)
- `data/` – log Serial Monitor hasil pengujian
  - `openloop_duty_cycle.txt` – uji duty cycle 10–100 % (Subbab 3.2)
  - `openloop_pwm148_160.txt` – uji open-loop PWM 148 dan 160 (Subbab 3.3)
  - `v1.txt`, `v2.txt` – Variasi 1 (hanya P) dan Variasi 2 (Ki besar)
  - `v3_uji1.txt` … `v3_uji5.txt` – Variasi 3 (PID optimal), 5 kali repetisi
  - `gangguan.txt` – uji ketahanan gangguan (Subbab 3.5)
- `matlab/` – script simulasi dan grafik laporan
  - `simulasi_pid_motor_10bit.m` – Gambar 2.2
  - `grafik_openloop.m` – Gambar 3.4 dan 3.5
  - `gambar_3_6.m` – Gambar 3.6
  - `gambar_3_7.m` – Gambar 3.7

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
Ts = 1,34 s · Mp = 1,06 % · ess = 0,14 %
