# PROJECT_SPEC — K14 Pemantauan Polusi Udara dan Analisis Risiko

## 1. Identitas Kelompok
- Kelompok: **K14**
- Tema: **Pemantauan polusi udara dan analisis risiko**
- Studi kasus: pemantauan kualitas udara sintetis untuk membantu prioritas tindak lanjut berbasis skor.
- Sumber spesifikasi: `00_README.md` dan `01_analisis_spesifikasi.md` (prompt resmi UAS).  
- Dokumen sumber pembagian kelompok/workbook data dictionary di workspace: **tidak ditemukan file tambahan** saat pemeriksaan (`find / -maxdepth 3 ...` tidak menghasilkan kecocokan). Definisi indikator/bobot mengikuti spesifikasi K14 pada prompt resmi.

## 2. Masalah
Pengukuran polusi udara menghasilkan beberapa indikator (konsentrasi polutan, lokasi, paparan, risiko, kelompok rentan) yang sulit dibandingkan manual antar titik pantau. Dibutuhkan alat simulasi berbasis console untuk mengelola 30 data sintetis, menghitung skor modul, memberi ranking prioritas, dan menelusuri riwayat aksi secara terstruktur.

## 3. Tujuan
1. Menyediakan aplikasi console C++17 yang mengelola tepat 30 record data sintetis pemantauan polusi udara.
2. Menghitung skor M1 (Konsentrasi) dan M2 (Risiko) dengan bobot yang ditetapkan, lalu skor akhir `S = 0.50*M1 + 0.50*M2`.
3. Mengintegrasikan 6 materi wajib RPS: sorting manual, searching manual, pointer, linked list manual, stack LIFO manual, dan call stack.
4. Menyediakan bukti pengujian, dokumentasi, dan demo web statis yang parity dengan logika C++17.

## 4. Aktor
- **Pengguna/Dosen/Asisten:** menjalankan program, melihat data, mencari, mengurutkan, melihat ranking, melakukan undo aksi tertentu.
- **Pengembang (mahasiswa kelompok):** memelihara kode, data sintetis, dan dokumentasi.

## 5. Ruang Lingkup
### Termasuk
- Dataset sintetis tepat 30 record titik/lokasi pengukuran fiktif.
- Input/lihat/tambah/ubah/hapus data melalui menu console (CRUD pada linked list).
- Validasi status record (`VALID`, `DATA_INCOMPLETE`, `INVALID`).
- Perhitungan M1, M2, S untuk record VALID.
- Sorting ranking manual (Selection Sort) dan searching manual (Linear Search).
- Stack LIFO untuk riwayat aksi/undo.
- Penyimpanan/muat data ke file teks (CSV/TSV sederhana) sebagai pendukung.
- Demo web statis (HTML/CSS/JS) untuk uji parity pada tahap akhir.

### Tidak termasuk (non-fitur)
- Data sensor nyata, integrasi IoT, API eksternal, database berbayar.
- Diagnosis kesehatan, rekomendasi klinis, atau klaim standar kualitas udara resmi.
- Penggunaan `std::sort`, `std::find`, `std::list`, `std::stack` sebagai pengganti implementasi manual materi wajib.
- Fitur jaringan/runtime server untuk C++ di GitHub Pages.
- Pembayaran, billing, atau layanan berbayar apa pun.

## 6. Kebutuhan Fungsional
- KF1: Sistem dapat memuat/generate tepat 30 data sintetis awal (seed default 42) dan menampilkannya.
- KF2: Sistem dapat menambah, menampilkan, mengubah, dan menghapus record (CRUD) pada linked list manual.
- KF3: Sistem memvalidasi field dan menetapkan status `VALID`, `DATA_INCOMPLETE`, atau `INVALID`.
- KF4: Sistem menghitung skor indikator, M1, M2, dan S hanya untuk record VALID.
- KF5: Sistem mengurutkan ranking secara manual (Selection Sort) berdasarkan S atau kriteria yang ditentukan.
- KF6: Sistem mencari record secara manual (Linear Search) berdasarkan kunci yang ditentukan (mis. id/nama lokasi).
- KF7: Sistem mencatat aksi tertentu ke stack LIFO manual dan menyediakan undo.
- KF8: Sistem menyimpan/memuat data ke file lokal repository/workspace.
- KF9: Sistem menampilkan laporan/ringkasan ranking dan bukti pengujian.

## 7. Kebutuhan Nonfungsional
- KNF1: Dapat dikompilasi dengan `g++ -std=c++17` di GitHub Codespaces.
- KNF2: Hanya menggunakan standard library C++.
- KNF3: Kode modular, mudah diuji, dan ada pemisahan fungsi.
- KNF4: Tidak ada secret/token/password di repository.
- KNF5: Hasil skor tampil 2 desimal; presisi internal tidak dibulatkan sebelum agregasi.
- KNF6: Deterministik untuk seed dan algoritma yang sama.

## 8. Input — Proses — Output
| Input | Proses | Output |
|---|---|---|
| Dataset sintetis 30 record / input user | Validasi field, set status record | Daftar record + status VALID/DATA_INCOMPLETE/INVALID |
| Record VALID | Normalisasi indikator, hitung M1/M2/S | Skor indikator, M1, M2, S (2 desimal saat tampil) |
| Daftar record VALID | Selection Sort manual berdasarkan S | Tabel ranking |
| Kunci pencarian | Linear Search manual | Record ditemukan / tidak ditemukan |
| Aksi CRUD/ranking | Push snapshot/aksi ke stack manual | Riwayat aksi, hasil undo (LIFO) |
| Perintah simpan/muat | File handling teks | File data lokal, data termuat |

## 9. Status Data dan Aturan Validasi
- `VALID`: semua field yang dibutuhkan ada, tipe/format benar, dan nilai dalam rentang/kategori yang didefinisikan. Hanya status ini yang dihitung dan masuk ranking.
- `DATA_INCOMPLETE`: ada field wajib kosong/tidak diketahui. **Bukan skor 0**. Record ditampilkan sebagai tidak lengkap dan dikeluarkan dari perhitungan/ranking.
- `INVALID`: nilai di luar rentang atau kategori tidak dikenal. Record ditampilkan sebagai invalid dan dikeluarkan dari perhitungan/ranking.
- Konversi angka: field numerik kosong -> `DATA_INCOMPLETE`; gagal parse/non-numeric -> `INVALID`; di luar rentang -> `INVALID`.
- Kategori tidak dikenal -> `INVALID` (atau `DATA_INCOMPLETE` jika kosong).

## 10. Definisi Indikator (K14) — TIDAK DIUBAH
**Modul:** M1-Konsentrasi dan M2-Risiko  
**Formula skor akhir:** `S = 0.50*M1 + 0.50*M2`

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Konsentrasi polutan indeks A | 50% | unit sintetis | URGENCY | Konsentrasi lebih tinggi mendapat skor urgensi lebih tinggi; satuan/parameter A didefinisikan |
| M1 | Konsentrasi polutan indeks B | 30% | unit sintetis | URGENCY | Parameter B berbeda dari A; normalisasi terpisah |
| M1 | Lokasi pengukuran | 20% | kategori | CATEGORY | Jalan=75; industri=100; permukiman=60; taman=25; bobot skenario |
| M2 | Indeks paparan gabungan | 40% | skor 0–100 | URGENCY | Definisikan formula terpisah; asumsi generator: 0.5×rata-rata skor konsentrasi A/B + 0.5×skor durasi paparan |
| M2 | Kategori risiko simulasi | 35% | kategori | URGENCY | Sangat rendah=0; rendah=25; sedang=50; tinggi=75; sangat tinggi=100 |
| M2 | Kelompok penerima rentan | 25% | jumlah sintetis | URGENCY | Jumlah lebih besar mendapat skor lebih tinggi; bukan data individu nyata |

**Catatan domain khusus:** Semua konsentrasi, durasi, indeks paparan, dan risiko adalah sintetis, bukan hasil sensor atau kategori resmi kualitas udara. Jangan menjumlahkan konsentrasi beda satuan; normalisasi masing-masing parameter terpisah.

**Agregasi:** untuk setiap modul, `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot indikator per modul harus tepat 100%. Formula akhir kelompok diterapkan setelah modul valid.

## 11. Aturan Konversi Skor
- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: diperlakukan seperti BENEFIT (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, tetapkan skor 50 untuk seluruh record indikator tersebut dan jelaskan.
- Ordinal urgency level 0–4: 0, 25, 50, 75, 100. Ordinal cost level 0–4: 100, 75, 50, 25, 0.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama. Jangan bandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori menggunakan rubrik eksplisit. Kategori belum didefinisikan harus dilaporkan sebagai asumsi yang disetujui sebelum simulasi, bukan diberi angka diam-diam.

## 12. Pemetaan 6 Materi RPS ke Fitur
| Materi RPS | Wujud nyata di aplikasi | Fungsi/komponen rencana | Bukti yang akan ditunjukkan |
|---|---|---|---|
| Sorting manual (Selection Sort) | Mengurutkan ranking record VALID berdasarkan skor akhir S (desc) atau field lain | `selectionSortRanking()` pada array/vector pointer ke node | Sebelum/sesudah sort; jumlah swap/pass; test vector |
| Searching manual (Linear Search) | Mencari record berdasarkan ID atau nama lokasi | `linearSearchById()` / `linearSearchByName()` | Query ditemukan/tidak ditemukan; indeks/posisi; test vector |
| Pointer | Node linked list memakai pointer `next`; pertukaran ranking memakai pointer/ referensi; passing parameter by pointer/reference | `Node*`, alamat node, swap pointer | Cetak alamat node/pointer pada demo/debug |
| Linked List manual | Penyimpanan utama record CRUD (tambah/tampil/ubah/hapus) | `struct Node`, `append/insert/update/delete/traverse` | Operasi CRUD mengubah isi list; traversal |
| Stack LIFO manual | Riwayat aksi untuk undo (mis. undo tambah/hapus/ubah) | `struct Stack`, `push`, `pop`, `isEmpty`, `peek` | Push saat aksi, pop saat undo; urutan LIFO |
| Call Stack | Rantai pemanggilan fungsi bertingkat untuk perhitungan skor/ranking | `menu -> prosesRanking -> hitungSkor -> hitungM1/hitungM2 -> normalisasi` | Jejak pemanggilan fungsi/log call stack di output/debug |

## 13. Rencana Struktur Data (awal)
- `struct AirRecord` / `class`: id, nama lokasi, konsentrasiA, konsentrasiB, lokasiKategori, durasiPaparan, kategoriRisiko, kelompokRentan, skor/field turunan, status.
- `struct Node { AirRecord data; Node* next; }` untuk linked list manual.
- `struct Action` + array/manual stack untuk undo.
- Array/vector sementara berisi pointer ke node untuk sorting/searching/ranking tanpa mengganti struktur linked list utama.

## 14. Risiko dan Batasan
- Risiko salah normalisasi jika min/max tidak dihitung dari 30 record VALID dalam skenario sama. Mitigasi: hitung min/max eksplisit dan uji.
- Risiko mencampur satuan A/B. Mitigasi: normalisasi terpisah per parameter.
- Risiko data incomplete dianggap nol. Mitigasi: status `DATA_INCOMPLETE` dan exclude dari ranking.
- Batasan: console only, tanpa dependency eksternal, tanpa data nyata, tanpa layanan berbayar.
- Batasan AI: hanya Big Pickle via OpenCode; jika limit -> FULL STOP.

## 15. Acceptance Criteria Tahap 01
- [x] Kode kelompok/tema cocok (K14, pemantauan polusi udara dan analisis risiko).
- [x] `PROJECT_SPEC.md` ada dan memuat masalah, tujuan, aktor, ruang lingkup, fitur/non-fitur, KF/KNF, IPO, status data, risiko, batasan, acceptance criteria.
- [x] Definisi indikator/bobot/arah/formula/catatan K14 disalin tanpa mengubah bobot.
- [x] Tabel pemetaan 6 materi RPS ke fungsi aplikasi nyata ada.
- [x] Status `VALID`, `DATA_INCOMPLETE`, `INVALID` didefinisikan; hanya VALID dihitung/diranking.
- [x] `AGENTS.md` dan `PROGRESS.md` dibuat.
- [x] Tidak ada coding fitur aplikasi pada tahap ini.

## 16. Rencana Pengujian Tahap Lanjut (ringkas)
- Uji compile C++17 (`g++ -std=c++17`).
- Uji dataset tepat 30 record dan seed 42.
- Uji validasi VALID/DATA_INCOMPLETE/INVALID.
- Uji perhitungan M1/M2/S dengan test vector manual.
- Uji Selection Sort dan Linear Search terhadap kasus normal/batas.
- Uji CRUD linked list dan undo stack LIFO.
- Uji parity minimal 5 test vector C++ vs web demo.
