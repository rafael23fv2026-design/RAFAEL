# Metode M1 — Konsentrasi (K14)

## 1. Rumus & Bobot
| Indikator | Bobot | Arah | Fungsi konversi |
|---|---:|---|---|
| Konsentrasi polutan indeks A | 50% | URGENCY (BENEFIT-like) | `m1_normUrgency(x,minA,maxA)` |
| Konsentrasi polutan indeks B | 30% | URGENCY | `m1_normUrgency(x,minB,maxB)` |
| Lokasi pengukuran | 20% | CATEGORY | `m1_scoreLokasi()` |

`M1 = 0.50*skorA + 0.30*skorB + 0.20*skorLokasi` (total bobot = 100%).

Lokasi: `industri=100`, `jalan=75`, `permukiman=60`, `taman=25`. Kategori kosong/tidak dikenal ditolak (`valid=false`, alasan), bukan diberi angka default.

Normalisasi URGENCY: `score = 100*(x-min)/(max-min)`. Jika `max == min`, semua record indikator tersebut mendapat 50.

## 2. Lokasi Kode
- Header: `src/m1.h`
- Implementasi: `src/m1.cpp`
- Dipakai ranking: `src/algorithms.cpp` (`calculateScores` memanggil `calculateM1`)
- Test: `tests/test_m1.cpp`

## 3. Contoh Perhitungan Manual
Dataset mini: A min=0,max=500; B min=0,max=300.
1. Record `A=250,B=150,industri`: `skorA=50`, `skorB=50`, `skorLokasi=100` → `M1=0.50*50+0.30*50+0.20*100=65.00`.
2. Record `A=500,B=0,jalan`: `skorA=100`, `skorB=0`, `skorLokasi=75` → `M1=50+0+15=65.00`.
3. Record `A=0,B=0,taman`: `M1=0+0+5=5.00`.
4. `A=500,B=300,industri`: `M1=100.00`.
5. Zero-range (`Amin=Amax=100`, `Bmin=Bmax=50`, `permukiman`): `skorA=50`, `skorB=50`, `skorLokasi=60` → `M1=25+15+12=52.00`.

## 4. Presisi
Skor indikator dan M1 disimpan sebagai `double` tanpa pembulatan. Tampilan tabel ranking memakai 2 desimal, tetapi agregasi M2 dan S menggunakan nilai internal M1 apa adanya.

## 5. Asumsi & Keterbatasan
- A dan B adalah unit sintetis berbeda; normalisasi terpisah, tidak dijumlahkan mentah.
- Min/max dihitung dari record `VALID` dalam satu dataset/skenario aktif (lihat `buildRanking`).
- M1 adalah simulasi UAS, bukan penilaian kualitas udara resmi atau rekomendasi klinis.
- Record `DATA_INCOMPLETE`/`INVALID` tidak dihitung dan tidak masuk ranking.
