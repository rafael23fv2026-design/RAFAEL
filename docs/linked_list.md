# Tahap 04 — Pointer, Linked List Manual, CRUD (K14)

## Struktur
- `Candidate` (`src/air_record.h`): menyimpan field data K14 (id, nama lokasi, konsentrasi A/B, kategori lokasi, durasi paparan, indeks paparan gabungan, kategori risiko, kelompok rentan, status, data_origin, seed, alasanStatus).
- `Node` (`src/linked_list.h`): `Candidate data; Node* next;` (singly linked list manual).
- `LinkedList`: menyimpan `Node* head` dan `int size`.

## Penggunaan Pointer
- `head` menunjuk node pertama; `head == nullptr` berarti list kosong.
- `Node* cur = head` dipakai untuk traversal; setiap langkah `cur = cur->next`.
- Insert: `new Node(c)` mengalokasikan node di heap; pointer `next` dihubungkan.
- Delete: node dilepas dari rantai (`prev->next = cur->next` atau `head = cur->next`), lalu `delete cur`; pointer di-null (`head=nullptr` saat clear, `cur->next=nullptr` sebelum delete) untuk mencegah dangling pointer.
- Tidak ada double free: setiap node yang dihapus tepat sekali, `clear()` berjalan di destructor.
- Tidak ada memory leak: destructor memanggil `clear()`; semua node hasil `new` di-`delete`.
- Demo alamat: menu "Tampilkan alamat node" mencetak `node@<alamat> id=... next=<alamat>` untuk menunjukkan konsep pointer/alamat.

## Operasi & Kompleksitas
| Operasi | Kompleksitas Waktu | Catatan |
|---|---:|---|
| `insertBack` | O(n) | traversal ke tail (tanpa tail pointer); cek duplikat ID juga O(n) |
| `insertFront` | O(n) | karena cek duplikat ID O(n); penyisipan pointer O(1) |
| `findById` | O(n) | linear traversal |
| `updateById` | O(n) | cari node lalu update O(1) |
| `deleteById` | O(n) | cari node + relink O(1) |
| `display/traverse` | O(n) | kunjungi semua node |
| `count/isEmpty` | O(1) | menyimpan size |
| `clear/destructor` | O(n) | delete semua node |

## CRUD & Validasi
- Load CSV: `loadCsvToList()` membaca `data/dataset_synthetic.csv`, memvalidasi header/kolom/parse.
- Jika satu baris gagal parse/format/ID invalid: laporkan nomor baris dan **tidak commit record parsial** (loader memvalidasi ke list sementara, commit hanya jika semua baris valid).
- Field wajib kosong -> `DATA_INCOMPLETE`; nilai/rentang/kategori salah -> `INVALID`; parse numerik gagal -> baris ditolak dengan nomor baris.
- ID duplikat ditolak.
- Kasus diuji: list kosong, satu node, banyak node, ID duplikat, ID tidak ditemukan, delete head/middle/tail, delete semua posisi, load 30 CSV, bad CSV line.
