# Metode M2 — Risiko (K14)

## 1. Rumus & Bobot
| Indikator | Bobot | Arah | Sumber |
|---|---:|---|---|
| Indeks paparan gabungan | 40% | URGENCY | Turunan: `0.5*rata-rata(skorA,skorB) + 0.5*skorDurasiPaparan` |
| Kategori risiko simulasi | 35% | URGENCY kategori | `sangat rendah=0, rendah=25, sedang=50, tinggi=75, sangat tinggi=100` |
| Kelompok penerima rentan | 25% | URGENCY | Jumlah sintetis (bukan data nyata), normalisasi min-max |

`M2 = 0.40*skorPaparan + 0.35*skorRisiko + 0.25*skorRentan` (total bobot = 100%).

`skorA` dan `skorB` berasal dari modul M1 (normalisasi A/B terpisah). `skorDurasiPaparan = 100*(durasi-minD)/(maxD-minD)` (URGENCY); jika `maxD==minD` maka 50. `skorRentan = 100*(rentan-minR)/(maxR-minR)` (URGENCY); jika `maxR==minR` maka 50.

Kategori risiko kosong/tidak dikenal ditolak (`valid=false`), bukan angka default. Nilai durasi/rentan kosong/NaN juga ditolak dan tidak dihitung.

## 2. Lokasi Kode
- Header: `src/m2.h`
- Implementasi: `src/m2.cpp`
- Dipang dari `src/algorithms.cpp` (`calculateScores` memanggil `calculateM1` lalu `calculateM2`)
- Test: `tests/test_m2.cpp`

## 3. Contoh Hitung Manual
Diketahui `skorA=100`, `skorB=80`, `durasi=12 jam` (min 0, max 24 → `skorDurasi=50`), `risiko=sedang (50)`, `rentan=500` (min 0, max 1000 → `skorRentan=50`).
- `skorPaparan = 0.5*((100+80)/2) + 0.5*50 = 70`
- `M2 = 0.40*70 + 0.35*50 + 0.25*50 = 28 + 17.5 + 12.5 = 55.50`

Kasus batas:
- Minimum: `skorA=0, skorB=0, durasi=0, sangat rendah, rentan=0` → `M2=0`.
- Maksimum: `skorA=100, skorB=100, durasi=24, sangat tinggi, rentan=1000` → `M2=100`.
- Zero-range (durasi tetap, rentan tetap): keduanya skor 50; contoh `skorA=50, skorB=50, durasi=7, tinggi, rentan=42` → `M2=0.40*50 + 0.35*75 + 0.25*50 = 56.25`.

## 4. Presisi
Semua skor disimpan `double` tanpa pembulatan sebelum agregasi M2/S. Tampilan ranking 2 desimal.

## 5. Asumsi & Keterbatasan
- Indeks paparan dan kategori risiko adalah simulasi UAS, bukan standar resmi/diagnosis.
- A dan B tetap unit sintetis berbeda; tidak dijumlahkan mentah.
- Min/max dihitung dari record `VALID` dalam dataset/skenario yang sama.
- Rekor `DATA_INCOMPLETE`/`INVALID` tidak dihitung dan tidak masuk ranking.
