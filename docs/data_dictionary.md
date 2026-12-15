# Data Dictionary — Dataset Sintetis K14

## Metadata
- File: `data/dataset_synthetic.csv`
- Kelompok: K14 (Pemantauan polusi udara dan analisis risiko)
- Jumlah record: **30** (tepat)
- `data_origin`: `SYNTHETIC` (seluruh record)
- `seed`: `42` (default, deterministik)
- Generator: `tools/generate_data.cpp` (C++17, `<random>`)
- Reproduksi: kompilasi `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data` lalu jalankan `./generate_data` dari root repo.

## Definisi Kolom

| Kolom | Tipe | Satuan/Domain | Rentang/Aturan | Keterangan |
|---|---|---|---|---|
| `id` | int | ID unik | 1..30, unik, tidak duplikat | Pengenal record |
| `nama_lokasi` | string | nama fiktif | `Titik-<kategori>-<n>` | Bukan lokasi nyata |
| `konsentrasi_a` | double | unit sintetis (parameter A) | 0.00–500.00 | Polutan indeks A; lebih tinggi = urgensi lebih tinggi |
| `konsentrasi_b` | double | unit sintetis (parameter B) | 0.00–300.00 | Polutan indeks B; satuan/parameter berbeda dari A, dinormalisasi terpisah |
| `lokasi_kategori` | string (kategori) | {jalan, industri, permukiman, taman} | rubrik M1: jalan=75, industri=100, permukiman=60, taman=25 | Kategori lokasi pengukuran skenario |
| `durasi_paparan_jam` | double | jam (sintetis) | 0.00–24.00 | Durasi paparan skenario |
| `indeks_paparan_gabungan` | double | skor 0–100 | 0.00–100.00 | Turunan: `0.5*rata-rata(normA,normB) + 0.5*normDurasi`; norm min-max antar 30 record |
| `kategori_risiko` | string (kategori) | {sangat rendah, rendah, sedang, tinggi, sangat tinggi} | rubrik M2: 0/25/50/75/100 | Risiko simulasi (probabilistik berbasis indeks paparan) |
| `kelompok_rentan` | int | jumlah sintetis | 0–1000 | Jumlah kelompok penerima rentan (bukan data individu nyata) |
| `status` | string | enum | VALID / DATA_INCOMPLETE / INVALID | Dataset utama: semua VALID |
| `data_origin` | string | konstanta | `SYNTHETIC` | Penanda data fiktif |
| `seed` | int | konstanta | 42 | Seed RNG |

## Distribusi & Hubungan yang Dibangun (skenario, bukan kausalitas empiris)
- Distribusi lokasi (30 record): industri=8, jalan=8, permukiman=8, taman=6.
- `konsentrasi_a` dibangkitkan dengan distribusi normal per kategori (industri/jalan cenderung lebih tinggi, taman lebih rendah) lalu di-clamp ke rentang.
- `konsentrasi_b` berkorelasi moderat dengan A (komponen proporsional dari deviasi A + noise) sehingga hubungan masuk akal, tapi tidak deterministik sempurna.
- `durasi_paparan_jam` bervariasi per kategori (industri/jalan cenderung lebih lama).
- `kelompok_rentan` bervariasi per kategori (permukiman cenderung lebih besar) dengan noise.
- `indeks_paparan_gabungan` dihitung dari normalisasi A,B,durasi (antar 30 record) sesuai asumsi desain.
- `kategori_risiko` dipilih probabilistik di sekitar ambang berbasis indeks paparan (ada noise ±7), sehingga tidak deterministik sempurna.
- Semua nilai dibatasi `clamp` ke rentang valid; tidak ada nilai negatif/NaN/pembagian nol.

## Kasus Uji yang Disisipkan (tetap VALID)
- Batas atas: ID 1 (A=500, B=300, durasi=24, rentan=1000, industri, sangat tinggi).
- Batas bawah: ID 25 (A=0, B=0, durasi=0, rentan=0, taman, sangat rendah).
- Tie input utama: ID 11 dan ID 12 (nilai indikator/rubrik sama, ID berbeda) untuk uji tie-break.

## Asumsi & Keterbatasan
- Data sepenuhnya sintetis untuk simulasi UAS; bukan pengukuran sensor/riil, bukan standar kualitas udara resmi.
- Parameter A dan B adalah unit sintetis berbeda; tidak dijumlahkan langsung, dinormalisasi terpisah.
- Indeks paparan adalah formula simulasi (bukan indeks resmi). Kategori risiko adalah label simulasi.
- Dataset utama 30 record dibuat VALID agar siap untuk ranking; skenario DATA_INCOMPLETE/INVALID akan disiapkan sebagai test fixture terpisah pada tahap pengujian (tanpa menyamarkan kosong sebagai nol).
- Normalisasi min-max bergantung pada komposisi 30 record dalam satu skenario; tidak dibandingkan lintas dataset.
