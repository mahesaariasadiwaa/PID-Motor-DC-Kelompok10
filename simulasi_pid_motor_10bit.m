% Simulasi respons transien kendali kecepatan motor DC brushed (Subbab 2.4)
% Kelompok 10 - Sistem Kendali dan Mekanika (ACK3AAB3)
% Plant  : kecepatan = K*(u - u0)/(tau*s + 1), u0 = deadzone (PWM minimum agar motor berputar)
% Kontrol: PID diskrit, PWM 10-bit (0-1023), saturasi dan anti-windup (sama dengan Arduino Uno)
clear; clc; close all;

% ===== Parameter plant (Subbab 2.2) =====
K   = 53.75;         % gain plant [RPM per satuan PWM 10-bit] (hasil uji open-loop)
u0  = 85.9;          % deadzone setara PWM (hasil uji open-loop)
tau = 0.2;           % konstanta waktu plant [s] (asumsi tahap desain)

% ===== Parameter kendali dan simulasi =====
setpoint  = 3000;    % kecepatan target [RPM]
Ta        = 0.1;     % periode sampling PID [s]
PWM_MAKS  = 1023;    % resolusi PWM 10-bit
t_sim     = 3;       % lama simulasi [s]
toleransi = 0.02;    % pita settling time 2%
Ts_target = 2.0;     % target settling time [s]
dt        = 0.001;   % langkah waktu simulasi plant [s]

% ===== Variasi gain =====
Kp_P  = 3 / K;                       % Variasi 1: hanya P (K*Kp = 3)
Kp_PI = tau / (K * Ts_target/8);     % Variasi 3: PI hasil desain (pembatalan pole)
Ki_PI = Kp_PI / tau;                 % Ki/Kp = 1/tau
variasi = {'Variasi 1 (Hanya P)',         Kp_P,  0,         0;
           'Variasi 2 (PI, Ki besar)',    Kp_PI, 8*Ki_PI,   0;
           'Variasi 3 (PI hasil desain)', Kp_PI, Ki_PI,     0};

n = round(t_sim/dt); langkah = round(Ta/dt); a = exp(-dt/tau);
t = (0:n-1)' * dt;

figure('Color', 'w', 'Position', [100 100 1000 550]); hold on; grid on;
fprintf('%-30s%9s%9s%9s%8s%8s%8s%8s%8s%8s%10s%10s\n', 'Variasi', 'Kp', 'Ki', 'Kd', ...
        'Td(s)', 'Tr(s)', 'Tp(s)', 'Ts(s)', 'Mp(%)', 'ess(%)', 'y_akhir', 'y_puncak');

for v = 1:size(variasi, 1)
    nama = variasi{v,1}; Kp = variasi{v,2}; Ki = variasi{v,3}; Kd = variasi{v,4};
    kecepatan = 0; u = 0; integral = 0; error_lama = 0; y = zeros(n, 1);

    for i = 0:n-1
        if mod(i, langkah) == 0                            % PID dihitung setiap Ta
            e = setpoint - kecepatan;
            integral_baru = integral + e*Ta;
            turunan = (i > 0) * (e - error_lama) / Ta;
            u_hitung = Kp*e + Ki*integral_baru + Kd*turunan;
            u = min(max(u_hitung, 0), PWM_MAKS);           % saturasi PWM 10-bit
            if u == u_hitung, integral = integral_baru; end % anti-windup
            error_lama = e;
        end
        kecepatan = a*kecepatan + (1 - a)*K*max(u - u0, 0); % plant orde 1 dengan deadzone
        y(i+1) = kecepatan;
    end

    % ===== Parameter respons transien =====
    y_akhir = y(end);
    Td = t(find(y >= 0.5*y_akhir, 1));                                 % delay time
    Tr = t(find(y >= 0.9*y_akhir, 1)) - t(find(y >= 0.1*y_akhir, 1));  % rise time 10-90%
    [y_puncak, i_puncak] = max(y);
    Mp = max(0, (y_puncak - y_akhir)/y_akhir*100);                     % maximum overshoot
    if Mp > 0.1, Tp = t(i_puncak); else, Tp = NaN; end                 % peak time
    di_luar = find(abs(y - y_akhir) > toleransi*y_akhir);
    if isempty(di_luar), Ts = 0; else, Ts = t(min(di_luar(end)+1, n)); end  % settling time 2%
    ess = abs(setpoint - y_akhir)/setpoint*100;                        % steady-state error

    fprintf('%-30s%9.4f%9.4f%9.4f%8.3f%8.3f%8.3f%8.3f%8.2f%8.2f%10.1f%10.1f\n', ...
            nama, Kp, Ki, Kd, Td, Tr, Tp, Ts, Mp, ess, y_akhir, y_puncak);
    plot(t, y, 'LineWidth', 1.5, 'DisplayName', nama);
end

plot([0 t_sim], [setpoint setpoint], 'k--', 'DisplayName', 'Setpoint 3000 RPM');
plot([0 t_sim], setpoint*(1+toleransi)*[1 1], ':', 'Color', [0.5 0.5 0.5], 'DisplayName', 'Pita toleransi 2%');
plot([0 t_sim], setpoint*(1-toleransi)*[1 1], ':', 'Color', [0.5 0.5 0.5], 'HandleVisibility', 'off');
title('Simulasi Step Response dengan Variasi Gain PID');
xlabel('Waktu (detik)'); ylabel('Kecepatan (RPM)');
legend('Location', 'southeast');
saveas(gcf, 'Gambar 2.2 Simulasi Step Response.png');
