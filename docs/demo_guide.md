# Panduan Demo (8–12 menit) — K14

## Persiapan (local/Codespaces)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -I. src/main.cpp src/air_record.cpp src/linked_list.cpp src/algorithms.cpp src/m1.cpp src/m2.cpp src/history_stack.cpp -o air_monitor
./air_monitor
```

## Skenario Demo
1. **Build & load (1 menit)**: tunjukkan compile sukses, jalankan app, terlihat `Dataset dimuat: 30 record`.
2. **Tampil data (1 menit)**: menu 1 tampilkan tabel 30 record.
3. **Searching manual (1 menit)**: menu 3 cari ID (mis. 1) tampil visited count; menu 7 cari nama (mis. Titik-taman-5).
4. **CRUD + pointer (2 menit)**: menu 2 tambah record, menu 4 ubah, menu 5 hapus; menu 11 tampil alamat node/head (`node@... next=...`) untuk bukti pointer/linked list.
5. **Hitung skor & ranking (2 menit)**: menu 6. Tunjukkan ringkasan VALID/DATA_INCOMPLETE/INVALID, log `[CALL]/[RET]` call stack, tabel ranking M1/M2/S, `Comparisons/Swaps` Selection Sort.
6. **Stack LIFO (1 menit)**: menu 8 tampil riwayat (terbaru duluan), lakukan aksi lalu menu 12 Undo; tunjukkan efek undo.
7. **Save/Load CSV (1 menit)**: menu 9 simpan ke `/tmp/demo.csv`, menu 10 muat kembali; coba path salah untuk lihat error tanpa crash.
8. **Web demo (1-2 menit)**: buka `WEB_DEMO_URL.txt` (atau `web/index.html` lokal). Tunjukkan tabel, cari, tambah/ubah/hapus, ranking, status DATA_INCOMPLETE/INVALID. Jelaskan batasan: web statis JS, C++17 tetap implementasi utama.

## Poin bukti materi RPS
- Sorting: Selection Sort manual + comparisons/swaps.
- Searching: Linear Search manual + visited.
- Pointer/Linked list: node address, next pointer, CRUD.
- Stack: LIFO undo.
- Call stack: jejak pemanggilan fungsi bertingkat.
