% Grafik uji open-loop (Subbab 3.x) - Kelompok 10
% Gambar 3.4: hubungan PWM/duty cycle terhadap kecepatan
% Gambar 3.5: step response open-loop (PWM 0 -> 256)
% Semua data berasal dari Serial Monitor (uji open-loop tanpa PID)
clear; clc; close all;

%% ===== Gambar 3.4: PWM vs kecepatan =====
% Data identifikasi (Tabel 2.1, uji 12 Desember)
pwm_id = [141 142 145 150 160 180 200];
rpm_id = [2952 3015 3185 3440 3990 5030 6140];
% Data uji duty cycle (rata-rata saat tunak, 13 Desember)
pwm_dc = [102 256 512];          % duty 10%, 25%, 50%
rpm_dc = [0 8252 11016];
pwm_x  = [767 1023];             % duty 75%, 100% (tidak terbaca sensor)

% Model linear hasil regresi (Subbab 2.2)
K = 53.75; u0 = 85.9;
p_model = linspace(u0, 230, 50);
rpm_model = K*(p_model - u0);

figure('Color','w','Position',[100 100 900 550]); hold on; grid on;
patch([0 110 110 0],[-300 -300 12500 12500],[0.85 0.85 0.85],'EdgeColor','none','FaceAlpha',0.5,'HandleVisibility','off');
text(55, 11800, {'motor diam','(gesekan statis)'}, 'HorizontalAlignment','center','FontSize',9);
plot(pwm_dc, rpm_dc, 'o', 'MarkerSize',9, 'MarkerFaceColor',[0.84 0.15 0.16], 'MarkerEdgeColor','none', 'DisplayName','Uji duty cycle 10%, 25%, 50%');
plot(pwm_id, rpm_id, 's', 'MarkerSize',7, 'MarkerFaceColor',[0.12 0.47 0.71], 'MarkerEdgeColor','none', 'DisplayName','Data identifikasi (Tabel 2.1)');
plot(p_model, rpm_model, '--', 'Color',[0.12 0.47 0.71], 'LineWidth',1.2, 'DisplayName','Model linear: 53,75(PWM - 85,9)');
plot(pwm_x, [0 0], 'x', 'MarkerSize',11, 'LineWidth',2, 'Color',[0.6 0.6 0.6], 'DisplayName','Tidak terbaca sensor (75%, 100%)');
xlim([0 1050]); ylim([-300 12500]);
xticks([0 102 256 512 767 1023]);
xticklabels({'0','102 (10%)','256 (25%)','512 (50%)','767 (75%)','1023 (100%)'});
xlabel('PWM (duty cycle)'); ylabel('Kecepatan terukur (RPM)');
title('Hubungan PWM dan Kecepatan Motor (Open-Loop)');
legend('Location','east');
saveas(gcf, 'Gambar 3.4 Grafik PWM vs Kecepatan.png');

%% ===== Gambar 3.5: step response open-loop PWM 0 -> 256 =====
t = [0.0 0.1 0.2 0.3 0.4 0.5 0.6 0.7 0.8 0.9 1.0 1.1 1.2 1.3 1.4 1.5 1.6 1.7 1.8 1.9 2.0 2.1 ...
    2.2 2.3 2.4 2.5 2.6 2.7 2.8 2.9 3.0 3.1 3.2 3.3 3.4 3.5 3.6 3.7 3.8 3.9 4.0 4.1 4.2 4.3 ...
    4.4 4.5 4.6 4.7 4.8 4.9 5.0 5.1 5.2 5.3 5.4 5.5 5.6 5.7 5.8 5.9 6.0 6.1 6.2 6.3 6.4 6.5 ...
    6.6 6.7 6.8 6.9 7.0 7.1 7.2 7.3 7.4 7.5 7.6 7.7 7.8 7.9 8.0 8.1 8.2 8.3 8.4 8.5 8.6 8.7 ...
    8.8 8.9 9.0 9.1];
pwm = [142 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 ...
    256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 ...
    256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 ...
    256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 ...
    256 256 256 256];
rpm = [0 2098 6178 7503 8021 8087 8121 8052 7972 8092 8075 7997 8043 8086 8049 8059 8123 8110 ...
    8136 8130 8101 8096 8137 8132 8129 8124 8138 8131 8135 8115 8102 8164 8145 8106 8128 8126 ...
    8123 8167 8094 8137 8180 8193 8185 8135 8167 8192 8198 8138 8194 8200 8211 8233 8166 8250 ...
    8226 8232 8131 8154 8242 8241 8250 8273 8272 8261 8304 8274 8252 8268 8293 8310 8220 8313 ...
    8335 8316 8341 8374 8328 8340 8343 8391 8373 8308 8394 8414 8356 8350 8385 8374 8362 8407 ...
    8348 8345];

figure('Color','w','Position',[150 150 900 500]);
yyaxis left
plot(t, rpm, '-o', 'MarkerSize',3, 'LineWidth',1.5); ylabel('Kecepatan (RPM)'); ylim([0 9000]);
yyaxis right
stairs(t, pwm, 'LineWidth',1.2); ylabel('PWM (0-1023)'); ylim([0 1023]);
grid on; xlabel('Waktu (detik)');
title('Step Response Open-Loop (PWM 0 \rightarrow 256)');
legend('RPM terukur','PWM','Location','southeast');
saveas(gcf, 'Gambar 3.5 Step Response Open-Loop.png');
