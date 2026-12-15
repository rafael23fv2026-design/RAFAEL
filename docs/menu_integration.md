# Integrasi Menu, Skor Akhir, dan Ranking (Tahap 08)

## Menu Konsol
1 Tampilkan semua, 2 Tambah, 3 Cari by ID, 4 Ubah, 5 Hapus, 6 Hitung skor + ranking, 7 Cari by nama, 8 Riwayat aksi, 9 Simpan CSV, 10 Muat CSV, 11 Demo pointer, 0 Keluar.

## Alur Skor Akhir
- `showRanking()` -> `buildRankingSummary()` -> `calculateScores()` -> `calculateM1()` + `calculateM2()` -> `selectionSortRanking()`.
- Hanya record `VALID` yang dihitung dan diranking. Rekap `DATA_INCOMPLETE`/`INVALID` ditampilkan beserta alasannya sebagai informasi pengecualian (bukan skor 0).
- Formula akhir K14: `S = 0.50*M1 + 0.50*M2`.
- Tampilan ranking menampilkan skor komponen (`skorA`, `skorB`, lokasi, durasi, paparan, risiko, rentan), M1, M2, S (2 desimal) dan urutan.
- Selection Sort manual tetap memakai tie-break S desc, M1 desc, ID asc.

## Validasi & Error Handling
- Pilihan menu noninteger / di luar menu: pesan error, tidak crash/infinite loop.
- Input numerik nonangka, ID negatif, string kosong, rentang invalid, kategori tak dikenal: ditolak/ditandai status; EOF di menu keluar.
- List kosong: operasi search/ubah/hapus/ranking memberi pesan, tidak crash.
- Simpan/muat CSV: cek file; muat gagal tidak mengcommit data parsial (`loadCsvToList`).

## Bukti Ringkas
- `printf '6\n0\n' | ./app` -> `Ringkasan: VALID=30, DATA_INCOMPLETE=0, INVALID=0`, tabel ranking K14, `Comparisons: 435, Swaps: 20`.
- `printf '9\n/tmp/x.csv\n10\n/tmp/x.csv\n...'` -> `Tersimpan`, `Muat 30 record`.
- `tests/test_integration.cpp`: `ALL TESTS PASSED`.
