# K14 — Pemantauan Polusi Udara dan Analisis Risiko (Simulasi)

Aplikasi console C++17 + demo web statis untuk simulasi pemantauan polusi udara berbasis 30 data sintetis (fiktif). Proyek UAS Algoritma Pemrograman.

> Semua data/rumus/bobot adalah simulasi akademik. Bukan data sensor nyata, bukan standar kualitas udara, bukan diagnosis/rekomendasi klinis/profesional.

## Tujuan
- Memuat 30 record sintetis polusi udara.
- Menghitung skor M1 (konsentrasi/lokasi), M2 (risiko/paparan/rentan), dan skor akhir `S = 0.50*M1 + 0.50*M2`.
- Menyediakan CRUD, pencarian, ranking, riwayat undo, dan simpan/muat CSV.

## Fitur
- Console C++17: menu CRUD, linear search (ID/nama), selection sort ranking (tie-break S desc, M1 desc, ID asc), stack LIFO undo, save/load CSV transaksional, demo pointer linked list, call stack `[CALL]/[RET]`.
- Validasi: `VALID`, `DATA_INCOMPLETE`, `INVALID`; hanya `VALID` dihitung/diranking.
- Demo web statis (`web/` / `docs/`): lihat 30 data, filter/cari, tambah/ubah/hapus simulasi, hitung M1/M2/S, ranking, tampilkan status invalid/incomplete.

## Kebutuhan
- C++17 (`g++`), Linux/Codespaces.
- Tidak ada dependency berbayar, tidak ada API key, tidak ada database/server.

## Build & Run (Codespaces)
```bash
# build aplikasi
g++ -std=c++17 -Wall -Wextra -pedantic -I. \
  src/main.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp src/m2.cpp src/history_stack.cpp \
  -o air_monitor

# jalankan (dari root repo agar path dataset default cocok)
./air_monitor
```

Build/test cepat:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_data_validation.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp src/m2.cpp -o /tmp/test_data_validation
/tmp/test_data_validation
```

## Cara memakai dataset
- Default: `data/dataset_synthetic.csv` (30 record, seed 42).
- Menu 10 memuat CSV (path). Menu 9 menyimpan CSV.
- Format: 12 kolom `id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,indeks_paparan_gabungan,kategori_risiko,kelompok_rentan,status,data_origin,seed`.

## Struktur folder
```text
.
├── README.md
├── PROJECT_SPEC.md
├── AGENTS.md
├── PROGRESS.md
├── TEST_PARITY.md
├── WEB_DEMO_URL.txt
├── data/                 # dataset_synthetic.csv
├── docs/                 # desain, metode, test plan, validasi, demo guide, parity, web (Pages)
├── src/                  # source C++17
├── tests/                # test C++17
├── tools/                # generator/validator C++17
└── web/                  # sumber demo web statis
```

## Demo Web (GitHub Pages)
- URL: lihat `WEB_DEMO_URL.txt` (diisi hanya jika URL aktif dan diuji tanpa login).
- Cara akses dosen: buka URL, muat tabel 30 data, coba cari ID/nama, tambah/ubah/hapus record, lihat ranking VALID dan status DATA_INCOMPLETE/INVALID.
- Batasan: demo web statis (HTML/CSS/JS) untuk kemudahan akses; **bukan** eksekusi binary C++17 dan bukan backend. Implementasi algoritma utama yang dinilai tetap C++17 di `src/`.
- Audit C++: jalankan perintah build/run di atas di Codespaces.

## Troubleshooting
- `Gagal memuat CSV awal`: jalankan dari root repo, atau gunakan menu 10 dengan path yang benar.
- `ID duplikat`: ID harus unik.
- `DATA_INCOMPLETE/INVALID`: record ditampilkan tetapi tidak masuk hitung/ranking.
- Load CSV gagal: data aktif tidak diganti (load transaksional). Periksa format 12 kolom, ID duplikat, rentang/kategori.
- GitHub Pages tidak aktif/404: pastikan Pages diset di branch/folder yang benar dan publikasi sudah disetujui pemilik repo; lihat `PROGRESS.md`.

## Status publikasi
- Belum ada push/publikasi/deploy Pages tanpa persetujuan eksplisit pemilik/kelompok. Lihat `PROGRESS.md`.
