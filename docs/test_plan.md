# Test Plan & Hasil Aktual (Tahap 10, K14)

## Lingkungan
- OS: Linux (Codespaces), compiler: `g++` C++17.
- Dataset: `data/dataset_synthetic.csv` (30 record, seed 42).
- Build bersih: `g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp src/m2.cpp src/history_stack.cpp -o /tmp/k14_stage10/app` (EXIT 0, tanpa warning).

## Test Plan (aktual)

| ID | Tujuan | Prasyarat | Input/Langkah | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TP01 | Clean build C++17 | Source ada | Compile app dengan `-Wall -Wextra -pedantic` | Build sukses tanpa error | EXIT 0 | PASS |
| TP02 | CRUD linked list + pointer/node | Build test | Jalankan `tests/test_linked_list.cpp` | Empty/single/many, dup/not-found, delete head/middle/tail/all, load 30 CSV, bad CSV baris+no partial | `ALL TESTS PASSED` (termasuk `[PASS] bad CSV line reported with line number, no partial commit`) | PASS |
| TP03 | Sorting manual + searching + call stack | Build test | Jalankan `tests/test_sort_search.cpp` | Linear search found/not-found/visited; selection sort desc; tie-break S desc,M1 desc,ID asc; edge empty/single/reverse; skip non-VALID | `ALL TESTS PASSED`, comparisons/swaps tampil, log `[CALL]/[RET]` tampil | PASS |
| TP04 | M1 sesuai spesifikasi | Build test | Jalankan `tests/test_m1.cpp` | URGENCY A/B, mapping lokasi, M1 50/30/20, max==min=50, unknown/empty ditolak, presisi internal | `ALL TESTS PASSED` | PASS |
| TP05 | M2 sesuai spesifikasi | Build test | Jalankan `tests/test_m2.cpp` | URGENCY durasi/rentan, mapping risiko, paparan, M2 40/35/25, max==min=50, invalid/empty ditolak, presisi | `ALL TESTS PASSED` | PASS |
| TP06 | Integrasi M1/M2/S + ranking VALID-only | Build test | Jalankan `tests/test_integration.cpp` | Summary VALID/DATA_INCOMPLETE/INVALID, S=0.50M1+0.50M2, empty list aman | `ALL TESTS PASSED` | PASS |
| TP07 | Stack LIFO + file handling transaksional | Build test | Jalankan `tests/test_stack_filehandling.cpp` | push/pop/peek/isEmpty/isFull/overflow; undo ADD/UPDATE/DELETE; round-trip CSV escaping; file tidak ada/kosong/rusak/field kurang/ID duplikat; data aktif tetap saat load gagal | `ALL TESTS PASSED` | PASS |
| TP08 | Validasi 30 record, ID unik, rentang, kategori, relasi sintetis | Build test | Jalankan `tests/test_data_validation.cpp` + cek Python | 30 row, ID unik 1..30, semua rentang/kategori/status/origin/seed valid; indeks paparan konsisten dengan formula generator | `ALL TESTS PASSED` (`[PASS] 30 record...`, `[PASS] relasi indeks_paparan_gabungan konsisten (maxDiff=0.00229779)`), cek Python: rows=30, ids_unique=True, ranges_categories_status_ok=True, max_indeks_diff=0.0045 | PASS |
| TP09 | Batas/incomplete/invalid/tie-break | Build test | `tests/test_data_validation.cpp` | Nilai batas 0/max VALID; kosong->DATA_INCOMPLETE; out-range/kategori salah->INVALID; parse numerik buruk ditolak; tie-break S desc,M1 desc,ID asc | `ALL TESTS PASSED` (`[PASS] batas/incomplete/invalid/bad-parse`, `[PASS] tie-break S desc, M1 desc, ID asc`) | PASS |
| TP10 | Menu: duplikat/tidak ditemukan | App | `printf '2\n1\nDup\n10\n10\njalan\n1\nrendah\n10\n3\n999\n5\n999\n4\n999\n0\n'` | Tolak ID duplikat; cari/ubah/hapus ID tidak ada memberi pesan | `Gagal tambah: ID duplikat: 1`, `ID tidak ditemukan.`, `Gagal hapus: ID tidak ditemukan: 999`, `ID tidak ditemukan.` | PASS |
| TP11 | File kosong / list kosong behavior | App | `: > /tmp/k14_empty_stage10.csv && printf '10\n/tmp/k14_empty_stage10.csv\n1\n3\n1\n4\n1\n5\n1\n6\n8\n0\n' | app` | Load file kosong gagal, data aktif tidak rusak; menu lain tidak crash | `Gagal muat: File kosong: /tmp/k14_empty_stage10.csv` (app tetap jalan sampai keluar) | PASS |
| TP12 | Round-trip save/load + undo smoke | App/test | TP07 + bukti smoke tahap 08/09 | Simpan/muat konsisten; undo LIFO nyata | TP07 PASS (round-trip+escaping). Bukti smoke tercatat: tahap 08 `Tersimpan`, `Muat 30 record`; tahap 09 `Undo berhasil: Undo TAMBAH ID 99` (tidak dijalankan ulang tahap 10) | PASS |
| TP13 | Demo web parity | - | Tidak ada folder `web/` | Jika ada web, bandingkan C++ vs web | N/A (folder `web/` tidak ada). `TEST_PARITY.md` tidak dibuat. | NOT RUN (N/A) |

## Cakupan yang dibuktikan
- CRUD/validasi: tambah/ubah/hapus/cari, duplikat, tidak ditemukan, input invalid/incomplete, batas min/max.
- Algoritma: Linear Search manual (visited), Selection Sort manual (comparisons/swaps, tie-break), call stack `[CALL]/[RET]`.
- Struktur data: pointer/node linked list manual, stack LIFO manual + overflow.
- File: save/load CSV escaping, transactional load, file tidak ada/kosong/rusak/field kurang/ID duplikat.
- Skor: M1, M2, S=0.50M1+0.50M2, hanya VALID masuk ranking.

## Defect / Catatan
- Tidak ada defect formula yang ditemukan; tidak ada perubahan formula.
- `max_indeks_diff` kecil (0.0045) berasal dari pembulatan nilai CSV 2 desimal terhadap perhitungan presisi internal; masih dalam toleransi pembulatan tampilan.
