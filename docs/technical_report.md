# Laporan Teknis — K14 Pemantauan Polusi Udara dan Analisis Risiko

## 1. Masalah & Kebutuhan
Masalah: mensimulasikan pemantauan 30 titik pengukuran polusi udara sintetis untuk menentukan prioritas risiko. Kebutuhan: data terstruktur, validasi, perhitungan skor modular (M1/M2), ranking, pencarian, riwayat aksi, dan persistensi CSV. Semua bersifat simulasi akademik (bukan sensor/kebijakan/diagnosis).

## 2. Desain
- IPO: lihat `docs/design.md`.
- Flowchart Mermaid: `docs/design.md`.
- Struktur data: `struct Candidate` (record), `Node` (pointer `next`), `LinkedList` manual, `HistoryStack` array tetap (LIFO), `RankingRow/RankingSummary`.

## 3. Formula
- Normalisasi URGENCY/BENEFIT-like: `100*(x-min)/(max-min)`, max==min => 50.
- M1 (bobot 50/30/20): `M1 = 0.50*skorA + 0.30*skorB + 0.20*skorLokasi`. Lokasi: jalan=75, industri=100, permukiman=60, taman=25.
- M2 (bobot 40/35/25): `skorPaparan = 0.5*((skorA+skorB)/2) + 0.5*skorDurasi`; `M2 = 0.40*skorPaparan + 0.35*skorRisiko + 0.25*skorRentan`. Risiko: sangat rendah=0..sangat tinggi=100.
- Final: `S = 0.50*M1 + 0.50*M2`. Presisi internal `double`, tampil 2 desimal.

## 4. Generator Data
- `tools/generate_data.cpp` (C++17, seed 42) menghasilkan `data/dataset_synthetic.csv` tepat 30 record, ID unik 1..30, rentang/kategori valid, status VALID, data_origin SYNTHETIC. `indeks_paparan_gabungan` dihitung oleh generator (konsisten dengan formula, selisih pembulatan CSV kecil).

## 5. Pemetaan 6 Materi RPS
| Materi | Bukti file/fungsi | Bukti eksekusi |
|---|---|---|
| Sorting manual | `src/algorithms.cpp` `selectionSortRanking` (Selection Sort, swap seluruh record, comparisons/swaps) | `tests/test_sort_search.cpp`, ranking app menampilkan comparisons/swaps |
| Searching manual | `src/algorithms.cpp` `linearSearchById`, `linearSearchByNama` (visited count) | `tests/test_sort_search.cpp`, menu 3/7 |
| Pointer | `Node* next`, `LinkedList::getHead()`, traversal pointer | `src/linked_list.h/.cpp`, menu 11 tampil alamat node |
| Linked List manual | `insertBack/insertFront/findById/updateById/deleteById/clear` | `src/linked_list.cpp`, `tests/test_linked_list.cpp` |
| Stack LIFO manual | `HistoryStack` array `top` push/pop/peek/isEmpty/isFull | `src/history_stack.h/.cpp`, menu 8/12, `tests/test_stack_filehandling.cpp` |
| Call stack | log `[CALL]/[RET]` `showRanking->buildRankingSummary->calculateScores->calculateM1/M2` | `src/algorithms.cpp`, smoke ranking |

## 6. Implementasi
- `src/air_record.*`: struct + parse/validasi CSV.
- `src/linked_list.*`: linked list + load/save CSV.
- `src/m1.*`, `src/m2.*`: perhitungan modul.
- `src/algorithms.*`: search/sort/ranking.
- `src/history_stack.*`: undo stack.
- `src/main.cpp`: menu console.

## 7. Pengujian & Validasi
- Test C++17: `test_linked_list`, `test_sort_search`, `test_m1`, `test_m2`, `test_integration`, `test_stack_filehandling`, `test_data_validation` (PASS).
- Clean build app: PASS (`-Wall -Wextra -pedantic`).
- Validator data: `tools/validate_data.cpp` PASS (30 record, ID unik, rentang/kategori/origin/seed valid, maxDiff indeks 0.0045). Statistik/sensitivitas WHAT-IF di `docs/validation_report.md` (baseline tidak diubah).

## 8. Keterbatasan
- Data sintetis, bukan bukti empiris/kausal/kebijakan.
- Demo web JS statis hanya cermin spesifikasi untuk akses dosen; bukan binary C++.
- Belum ada deploy GitHub Pages terverifikasi (butuh persetujuan publikasi eksplisit pemilik repo).

## 9. Kendala Aktual
- `git push`/publikasi/deploy Pages diblokir sampai ada persetujuan eksplisit: "Saya menyetujui repository kelompok ini dipublikasikan secara public..." dan audit tidak ada data pribadi/secret.
- `WEB_DEMO_URL.txt` berstatus NOT VERIFIED (belum deploy/tes tanpa login).
