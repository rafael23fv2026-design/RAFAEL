# TEST_PARITY — C++17 vs Demo Web JS

Demo web (`web/`/`docs/`) adalah statis HTML/CSS/JS untuk akses dosen; bukan eksekusi binary C++17. Logika/ringkasan rumus diselaraskan dengan spesifikasi C++17.

## Metode
- C++17: build `g++ -std=c++17 -Wall -Wextra -pedantic -I. ... -o /tmp/k14_stage10/app` dan `/tmp/k14_stage10/test_data_validation` / smoke ranking.
- Web JS: `node --check web/app.js` (sintaks) + skrip Node yang memakai fungsi rumus yang sama (`normUrgency`, bobot M1/M2/S, Selection Sort tie-break) terhadap `data/dataset_synthetic.csv`.
- Status: PASS untuk 5 test vector numerik/ranking di bawah. (UI browser interaktif: NOT RUN otomatis di sini; perlu buka URL/browser.)

## Test Vectors

| ID | Input (dari dataset) | Expected M1 | Expected M2 | Expected S | Status/ranking C++17 | Status/ranking Web JS | Hasil |
|---:|---|---:|---:|---:|---|---|---|
| 1 | A=500, B=300, lokasi=industri, durasi=24, risiko=sangat tinggi, rentan=1000, status VALID | 100.00 | 100.00 | 100.00 | VALID, rank 1 | VALID, rank 1 | PASS |
| 8 | A=390.55, B=300, lokasi=industri, durasi=13.93, risiko=tinggi, rentan=245, VALID | 89.06 | 61.79 | 75.42 | VALID, rank 2 | VALID, rank 2 | PASS |
| 5 | A=367.43, B=220.76, lokasi=industri, durasi=16.95, risiko=tinggi, rentan=56, VALID | 78.82 | 56.48 | 67.65 | VALID, rank 3 | VALID, rank 3 | PASS |
| 2 | A=345.93, B=238.69, lokasi=industri, durasi=12.26, risiko=tinggi, rentan=96, VALID | 78.46 | 53.74 | 66.10 | VALID, rank 4 | VALID, rank 4 | PASS |
| 25 | A=0, B=0, lokasi=taman, durasi=0, risiko=sangat rendah, rentan=0, VALID | 5.00 | 0.00 | 2.50 | VALID, rank terakhir (30) | VALID, rank terakhir (30) | PASS |

## Bukti ringkas
- C++ ranking smoke: `Ringkasan: VALID=30, DATA_INCOMPLETE=0, INVALID=0`, `Comparisons: 435, Swaps: 20`, top 5 `1,8,5,2,3`.
- Node JS parity script output: `comparisons 435 swaps 20`, top5 `1,8,5,2,3`, nilai M1/M2/S ID 1,8,5,2,25 sama (2 desimal).
- Catatan: perbedaan floating-point kecil dapat muncul sebelum pembulatan tampil; nilai tampil 2 desimal sama.
