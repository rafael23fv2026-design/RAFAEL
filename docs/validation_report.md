# Laporan Validasi, Statistik, dan Sensitivitas (Tahap 11, K14)

## Ruang lingkup
- Validator C++17: `tools/validate_data.cpp` (membaca CSV, cek struktur/rentang/kategori/status/ID, hitung statistik, cek konsistensi turunan, hitung M1/M2/S baseline, jalankan WHAT-IF).
- Dataset: `data/dataset_synthetic.csv` (30 record, seed 42, `SYNTHETIC`).
- Ini simulasi data sintetis; bukan data sensor nyata, bukan bukti empiris/kausal, bukan standar keselamatan/kualitas udara, bukan diagnosis/rekomendasi klinis.

## Hasil validasi aktual (PASS)
Perintah: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tools/validate_data.cpp src/air_record.cpp src/m1.cpp src/m2.cpp -o /tmp/k14_stage11_validate && /tmp/k14_stage11_validate data/dataset_synthetic.csv`
- Header valid: YA (12 kolom sesuai).
- Jumlah record data: 30. Parse error baris: 0.
- ID unik: YA.
- Rentang invalid: 0. Kategori invalid: 0. Status invalid: 0. Origin!=SYNTHETIC: 0. Seed!=42: 0.
- Status count: VALID=30, DATA_INCOMPLETE=0, INVALID=0.

## Statistik deskriptif (30 record, karakteristik data sintetis)
| Indikator | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| Konsentrasi A (unit sintetis) | 0.00 | 500.00 | 208.57 | 207.68 |
| Konsentrasi B (unit sintetis) | 0.00 | 300.00 | 131.49 | 115.90 |
| Durasi paparan (jam) | 0.00 | 24.00 | 9.79 | 10.00 |
| Kelompok rentan (jumlah sintetis) | 0.00 | 1000.00 | 259.10 | 221.50 |
| Indeks paparan gabungan (skor) | 0.00 | 100.00 | 41.86 | 41.94 |

Frekuensi kategori:
- Lokasi: jalan=8, industri=8, permukiman=8, taman=6.
- Risiko: sangat rendah=3, rendah=9, sedang=11, tinggi=6, sangat tinggi=1.

## Konsistensi turunan / hubungan variabel
- `indeks_paparan_gabungan` dicek ulang dengan formula generator: `0.5*((skorA_norm + skorB_norm)/2) + 0.5*skorDurasi_norm` (normalisasi URGENCY min-max pada 30 record).
- Hasil: maxDiff=0.004500 (toleransi pembulatan 0.02 karena CSV disimpan 2 desimal), record melampaui toleransi=0.
- Hubungan A/B/durasi -> indeks paparan adalah hubungan yang sengaja dibangun oleh generator sintetis; bukan bukti hubungan kausal/empiris di dunia nyata.

## Pemeriksaan normalisasi, max==min, pembagian nol, outlier, unit
- max==min: A tidak, B tidak, durasi tidak, rentan tidak. Guard ada: jika max==min maka skor normalisasi = 50 (`m1_normUrgency`/`m2_normUrgency`).
- Pembagian nol: dicegah oleh guard max==min.
- Unit: A dan B adalah unit sintetis berbeda; tidak dijumlahkan mentah. Keduanya dinormalisasi terpisah lalu dibobot (M1: A 50%, B 30%, lokasi 20%).
- Outlier (metode IQR 1.5, indikasi sebaran sintetis, bukan anomali sensor nyata):
  - A: Q1=116.40 Q3=295.02 IQR=178.62 batas [-151.53,562.95], outlier=0.
  - B: Q1=83.00 Q3=167.82 IQR=84.82 batas [-44.23,295.05], outlier=2.
  - Durasi: Q1=5.96 Q3=13.60 IQR=7.64 batas [-5.50,25.06], outlier=0.
  - Rentan: Q1=96.00 Q3=342.00 IQR=246.00 batas [-273.00,711.00], outlier=1.

## Ringkasan skor baseline (VALID saja)
Formula baseline (tidak diubah): `S = 0.50*M1 + 0.50*M2`.
| Skor | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| M1 | 5.00 | 100.00 | 47.65 | 47.30 |
| M2 | 0.00 | 100.00 | 38.68 | 41.39 |
| S final | 2.50 | 100.00 | 43.17 | 42.60 |

Top 5 baseline: 1(100.00), 8(75.42), 5(67.65), 2(66.10), 3(62.68).

## Sensitivitas bobot (WHAT-IF, terpisah; baseline tetap)
| Skenario | Top 5 (ID: S) | Record berubah peringkat vs baseline |
|---|---|---:|
| Baseline S=0.50*M1+0.50*M2 | 1:100.00, 8:75.42, 5:67.65, 2:66.10, 3:62.68 | 0/30 |
| WHAT-IF M1-dominan S=0.70*M1+0.30*M2 | 1:100.00, 8:80.88, 5:72.12, 2:71.05, 3:65.11 | 8/30 |
| WHAT-IF M2-dominan S=0.30*M1+0.70*M2 | 1:100.00, 8:69.97, 5:63.18, 2:61.16, 3:60.24 | 7/30 |
| WHAT-IF M1-sedikit-dominan S=0.60*M1+0.40*M2 | 1:100.00, 8:78.15, 5:69.88, 2:68.57, 3:63.89 | 6/30 |

Temuan: Top 5 stabil (ID 1,8,5,2,3) pada semua skenario WHAT-IF; nilai skor berubah dan 6-8 record di luar/top-tengah bergeser peringkat. Ini hanya sensitivitas skenario pada bobot simulasi, bukan bukti prioritas nyata.

## Keterbatasan
- Data 100% sintetis (seed 42), bukan hasil pengukuran/sensor.
- Rentang/kategori/bobot adalah asumsi skenario UAS; tidak merepresentasikan standar kualitas udara atau kebijakan resmi.
- Outlier adalah indikasi sebaran numerik sintetis.
- Sensitivitas tidak mengubah baseline dan tidak membuktikan validitas model.

## Rekomendasi
- Pertahankan baseline dari data dictionary; tampilkan WHAT-IF terpisah jika dibutuhkan.
- Pertahankan validasi ID unik/rentang/kategori/status sebelum skor/ranking.
- Jangan menggabungkan A dan B mentah; pertahankan normalisasi terpisah.
- Jika data nyata digunakan di masa depan, perlu validasi domain dan sumber data terpisah (di luar lingkup UAS ini).
