# PROGRESS — K14 Pemantauan Polusi Udara dan Analisis Risiko

## Ringkasan
- Kelompok: K14
- Model: Big Pickle (OpenCode) — sesuai batasan
- Status umum: Tahap 01-12 selesai (kode/dok lokal). Publikasi/deploy BLOCKED menunggu persetujuan eksplisit.

## Log Tahap

| Tahap | File Prompt | Status | Bukti / Catatan | Kendala |
|---:|---|---|---|---|
| 01 | 01_analisis_spesifikasi.md | DONE | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` dibuat. | Workbook/data dictionary sumber tidak ditemukan di workspace; pakai spesifikasi K14 dari prompt resmi. |
| 02 | 02_desain_ipo_flowchart.md | DONE | `docs/design.md` (IPO, pseudocode, Mermaid, kompleksitas). | - |
| 03 | 03_generator_30_data_cpp17.md | DONE | Generator C++17 + `data/dataset_synthetic.csv` 30 record + `docs/data_dictionary.md`. | - |
| 04 | 04_pointer_linked_list_crud.md | DONE | Linked list manual + CRUD + load CSV + test. `docs/linked_list.md`. | - |
| 05 | 05_sort_search_callstack.md | DONE | Selection Sort manual (swap seluruh record, tie-break S desc,M1 desc,ID asc), Linear Search manual (ID+nama), call stack nyata `showRanking()->buildRanking()->calculateScores()` dengan log [CALL]/[RET]. `docs/algorithm_notes.md`. | - |
| 06 | 06_implementasi_m1.md | DONE | `src/m1.h/.cpp` (normalisasi URGENCY A/B, mapping lokasi eksplisit, M1 50/30/20, max==min=50), dipakai di `calculateScores()`; `tests/test_m1.cpp`; `docs/m1_method.md`. | - |
| 07 | 07_implementasi_m2.md | DONE | `src/m2.h/.cpp` (normalisasi URGENCY durasi/rentan, mapping risiko eksplisit, skorPaparan, M2 40/35/25, tolak kosong/invalid), dipakai di `calculateScores()`; `tests/test_m2.cpp`; `docs/m2_method.md`. | - |
| 08 | 08_integrasi_menu_ranking.md | DONE | Menu konsol terintegrasi (CRUD, M1/M2, S=0.50M1+0.50M2, ranking, search, riwayat, simpan/muat, demo pointer); validasi input/EOF/list kosong; tampil rekap & alasan VALID/DATA_INCOMPLETE/INVALID. `tests/test_integration.cpp`, `docs/menu_integration.md`. | - |
| 09 | 09_stack_filehandling.md | DONE | Stack manual array kapasitas 50 (push/pop/peek/isEmpty/isFull/overflow), riwayat LIFO + undo ADD/UPDATE/DELETE, CSV escaping + save/load transaksional, error file lengkap. `src/history_stack.*`, `tests/test_stack_filehandling.cpp`, `docs/stack_filehandling.md`. | - |
| 10 | 10_pengujian.md | DONE | Test plan + bukti aktual (clean build, 7 test binary PASS, validasi dataset 30 record, smoke menu error/kosong). `docs/test_plan.md`, `tests/test_data_validation.cpp`. | - |
| 11 | 11_validasi_sensitivitas.md | DONE | Validator C++17 + statistik + konsistensi turunan + cek normalisasi/outlier/unit + sensitivitas WHAT-IF (baseline tetap). `tools/validate_data.cpp`, `docs/validation_report.md`. | - |
| 12 | 12_dokumentasi_demo_audit.md | DONE (lokal) / PUBLISH_BLOCKED | README, laporan teknis, demo guide, RPS mapping, web demo statis, TEST_PARITY, WEB_DEMO_URL.txt, audit secret. Belum commit/push/deploy Pages tanpa persetujuan eksplisit publik. | - |

## Bukti Tahap 01-04 (ringkas)
- Tahap 01: spec/docs proyek dibuat; build/test NOT RUN (analisis).
- Tahap 02: `docs/design.md`; build/test NOT RUN (desain).
- Tahap 03: `g++ ... tools/generate_data.cpp` + run -> 30 record seed 42; validasi Python (30 row, ID unik, range, SYNTHETIC, deterministik) PASS.
- Tahap 04: `g++ ... tests/test_linked_list.cpp ...` + run -> `ALL TESTS PASSED` (empty/single/many, dup/not-found, delete head/middle/tail/all, load 30 CSV, bad CSV baris 3 no partial). Smoke app `printf '7\n0\n'` -> 30 record loaded.

## Bukti Tahap 05
- Perintah compile:
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_sort_search.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp -o /tmp/test_sort_search` (PASS)
- Perintah run test:
  - `/tmp/test_sort_search` -> PASS. Hasil: linear search found/not-found+visited; empty/single; selection sort basic desc; tie-break (S desc,M1 desc,ID asc); edge empty/single/reverse; buildRanking skip non-VALID + calculateScores. `ALL TESTS PASSED`.
- Compile app:
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp -o /tmp/k14_stage5` (PASS)
- Smoke run:
  - `printf '3\n1\n8\nTitik-taman-5\n0\n' | /tmp/k14_stage5` -> Linear Search ID visited=1 ditemukan ID1; Linear Search nama visited=25 ditemukan Titik-taman-5 (PASS)
  - `printf '9\n0\n' | /tmp/k14_stage5` -> jejak `[CALL] showRanking()->buildRanking()->calculateScores()`/`[RET]` muncul; `selectionSortRanking() masuk n=30`, `comparisons=435 swaps=20` (PASS)
- File: `src/algorithms.h/.cpp`, update `src/main.cpp`, `tests/test_sort_search.cpp`, `docs/algorithm_notes.md`.

## Bukti Tahap 06
- Perintah compile+run unit test M1:
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_m1.cpp src/m1.cpp -o /tmp/test_m1 && /tmp/test_m1` (PASS)
  - Hasil aktual: `[PASS] urgency normalization`, `[PASS] kategori mapping`, `[PASS] manual calculation`, `[PASS] edge min/max/zero-range`, `[PASS] unknown/empty rejected`, `[PASS] internal precision kept`, `ALL TESTS PASSED`.
- Regresi: `g++ ... tests/test_sort_search.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp -o /tmp/test_sort_search_m1 && /tmp/test_sort_search_m1` -> `ALL TESTS PASSED`.
- App: `g++ ... src/main.cpp ... src/m1.cpp -o /tmp/k14_stage6` (PASS); `printf '9\n0\n' | /tmp/k14_stage6` -> ranking n=30, comparisons=435 swaps=20 (PASS).
- File: `src/m1.h`, `src/m1.cpp` (baru), `src/algorithms.cpp` (calculateScores pakai calculateM1), `tests/test_m1.cpp`, `docs/m1_method.md`.

## Bukti Tahap 07
- Perintah compile+run unit test M2:
  - `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_m2.cpp src/m2.cpp -o /tmp/test_m2 && /tmp/test_m2` (PASS)
  - Hasil aktual: `[PASS] urgency normalization`, `[PASS] risk category mapping`, `[PASS] manual calculation 55.50`, `[PASS] extreme low/high`, `[PASS] zero-range`, `[PASS] invalid/empty refused`, `[PASS] internal precision`, `ALL TESTS PASSED`.
- Regresi: M1 `ALL TESTS PASSED`; sort/search dengan `src/m2.cpp` `ALL TESTS PASSED`.
- App: `g++ ... src/main.cpp ... src/m1.cpp src/m2.cpp -o /tmp/k14_stage7` (PASS); ranking `printf '9\n0\n'` → n=30, comparisons=435 swaps=20 (PASS).
- File: `src/m2.h`, `src/m2.cpp` (baru), `src/algorithms.cpp` (calculateScores pakai calculateM2), `tests/test_m2.cpp`, `docs/m2_method.md`.

## Bukti Tahap 08
- Compile: `g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp src/m2.cpp -o /tmp/k14_stage8` (PASS).
- Unit integrasi: `g++ ... tests/test_integration.cpp ... -o /tmp/test_integration && /tmp/test_integration` -> `ALL TESTS PASSED` (VALID-only summary, S=0.50M1+0.50M2, empty list, sort n=0).
- End-to-end 30 record: `printf '6\n0\n' | /tmp/k14_stage8` -> `Ringkasan: VALID=30, DATA_INCOMPLETE=0, INVALID=0`, `=== RANKING K14 (S = 0.50*M1 + 0.50*M2) ===`, `Comparisons: 435, Swaps: 20` (PASS).
- Simpan/muat: `printf '9\n/tmp/simpan_stage8.csv\n10\n/tmp/simpan_stage8.csv\n7\n0\n' | /tmp/k14_stage8` -> `Tersimpan`, `Muat 30 record` (PASS).
- Nonangka menu: `printf '3\nabc\n3\n999\n8\n0\n'` tidak crash/infinite loop (PASS).
- File: `src/main.cpp` (integrasi menu), `src/algorithms.h/.cpp` (RankingSummary + tampilan komponen), `tests/test_integration.cpp`, `docs/menu_integration.md`.

## Bukti Tahap 09
- Unit stack/file: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tests/test_stack_filehandling.cpp src/air_record.cpp src/linked_list.cpp src/history_stack.cpp -o /tmp/test_stack_filehandling && /tmp/test_stack_filehandling` (PASS).
- Hasil aktual: `[PASS] stack push/pop/peek/isEmpty/isFull/overflow LIFO`, `[PASS] undo add/update/delete dengan stack LIFO`, `[PASS] round-trip CSV dengan escaping koma dan tanda kutip`, `[PASS] file errors + transactional load menjaga data aktif`, `ALL TESTS PASSED`.
- App: `g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp src/m2.cpp src/history_stack.cpp -o /tmp/k14_stage9` (PASS).
- Smoke menu undo: `printf '2\n99\nUndo, "Utama"\n500\n300\nindustri\n24\nsangat tinggi\n1000\n8\n12\n3\n99\n0\n' | /tmp/k14_stage9` -> `Record ditambah.`, `Riwayat aksi (LIFO, terbaru duluan): [1] TAMBAH ID 99`, `Total aksi: 1 / 50`, `Undo berhasil: Undo TAMBAH ID 99`, `ID tidak ditemukan` (PASS).
- Smoke load gagal: `printf '10\n/tmp/k14_tidak_ada_menu_stage9.csv\n1\n0\n' | /tmp/k14_stage9` -> `Gagal muat`, lalu `Total node: 30` (data aktif tetap utuh, PASS).
- Regresi dengan source tahap 09: `test_linked_list`, `test_sort_search`, `test_m1`, `test_m2`, `test_integration`, `test_stack_filehandling` -> semuanya `ALL TESTS PASSED`.
- File: `src/history_stack.h/.cpp` (baru), `src/main.cpp` (menu undo + `loadCsvReplaceList` + `saveListToCsv`), `src/linked_list.h/.cpp` (save escaping, `readCsvToTemp`, replace transaksional), `src/air_record.h/.cpp` (`csvEscapeField`, parser kutip), `tests/test_stack_filehandling.cpp`, `docs/stack_filehandling.md`.

## Bukti Tahap 10
- Clean build: `g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp src/m2.cpp src/history_stack.cpp -o /tmp/k14_stage10/app` (EXIT 0).
- Unit/integrasi (PASS, `ALL TESTS PASSED`): `test_linked_list`, `test_sort_search` (comparisons/swaps + [CALL]/[RET]), `test_m1`, `test_m2`, `test_integration`, `test_stack_filehandling`, `test_data_validation`.
- `test_data_validation.cpp` (baru): verifikasi 30 record/ID unik 1..30/rentang/kategori/status/origin/seed, relasi indeks paparan (maxDiff=0.00229779), batas min/max, DATA_INCOMPLETE/INVALID/bad-parse, tie-break S desc,M1 desc,ID asc.
- Cek dataset Python: rows=30, ids_unique=True, ranges_categories_status_ok=True, max_indeks_diff=0.0045.
- Smoke menu: duplikat/tidak ditemukan memberi pesan benar; file kosong `Gagal muat: File kosong...` dan data aktif tidak rusak. Demo web: NOT RUN (folder `web/` tidak ada).
- File: `docs/test_plan.md`, `tests/test_data_validation.cpp`.

## Bukti Tahap 11
- Compile validator: `g++ -std=c++17 -Wall -Wextra -pedantic -I. tools/validate_data.cpp src/air_record.cpp src/m1.cpp src/m2.cpp -o /tmp/k14_stage11_validate` (EXIT 0, warning diperbaiki).
- Run: `/tmp/k14_stage11_validate data/dataset_synthetic.csv` -> `HASIL VALIDASI: PASS`.
- Hasil aktual: 30 record, header valid, parse error 0, ID unik, rentang/kategori/status/origin/seed invalid 0; VALID=30/DATA_INCOMPLETE=0/INVALID=0; statistik deskriptif+frekuensi kategori dihitung; konsistensi indeks paparan maxDiff=0.004500 (<=0.02) 0 record melampaui; max==min tidak terjadi, guard div0 ada, A/B unit berbeda dinormalisasi terpisah; outlier IQR (B=2, Rentan=1) sebagai indikasi sebaran sintetis.
- Sensitivitas WHAT-IF (baseline tetap 0.50/0.50): M1-dominan 8/30 berubah peringkat, M2-dominan 7/30, M1-sedikit-dominan 6/30; Top5 stabil. Ditandai skenario sintetis, bukan bukti empiris/kausal.
- File: `tools/validate_data.cpp`, `docs/validation_report.md` (temuan/keterbatasan/rekomendasi).

## Bukti Tahap 12
- Clean build final: `g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp src/m2.cpp src/history_stack.cpp -o /tmp/k14_stage12/air_monitor` (PASS).
- Test final (PASS): `test_linked_list`, `test_sort_search`, `test_m1`, `test_m2`, `test_integration`, `test_stack_filehandling`, `test_data_validation` -> `ALL TESTS PASSED`; `tools/validate_data.cpp` -> `HASIL VALIDASI: PASS`.
- Web/parity: `node --check web/app.js` OK; skrip parity Node terhadap dataset memberi top5 `1,8,5,2,3`, comparisons 435 swaps 20, nilai M1/M2/S ID 1,8,5,2,25 sama (2 desimal) dengan C++; detail di `TEST_PARITY.md`.
- Audit secret: scan pola token/key/private-key/password/api_key/secret -> tidak ada match.
- Dokumen: `README.md`, `docs/technical_report.md`, `docs/demo_guide.md`, `docs/rps_mapping.md`, `docs/final_audit.md`, `TEST_PARITY.md`, `WEB_DEMO_URL.txt`, `web/*`, `docs/*` (salinan web untuk Pages).
- Deploy Pages: NOT RUN / NOT VERIFIED (tidak ada URL diuji tanpa login). `WEB_DEMO_URL.txt` berisi NOT VERIFIED.

## Status Publikasi
- AUTH_BLOCKED: tidak. `gh auth status` menunjukkan akun `rafael23fv2026-design` login via `GITHUB_TOKEN` (token tidak dicatat).
- PUBLISH_BLOCKED: belum ada persetujuan eksplisit dari pemilik/seluruh anggota kelompok sesuai arahan dosen untuk publikasi public + GitHub Pages. Belum ada pernyataan: "Saya menyetujui repository kelompok ini dipublikasikan secara public dan demo diterbitkan melalui GitHub Pages. Saya sudah memeriksa bahwa tidak ada data pribadi, token, password, API key, atau secret."
- Commit/push: NOT RUN (menunggu persetujuan eksplisit + audit final oleh pemilik).
- GitHub Pages: NOT RUN (menunggu persetujuan + push). URL: NOT VERIFIED.

## Catatan FULL STOP
- Tidak terjadi limit Big Pickle / kuota Codespaces / permintaan pembayaran. Hentikan publikasi/deploy sampai persetujuan eksplisit diberikan.
