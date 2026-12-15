# Design — K14 Pemantauan Polusi Udara dan Analisis Risiko

## 1. Acuan
- Sumber: `PROJECT_SPEC.md`, `00_README.md`, `01_analisis_spesifikasi.md`.
- Formula akhir: `S = 0.50*M1 + 0.50*M2`.
- Dataset: tepat 30 record sintetis, seed default 42, deterministik.
- Status record: `VALID`, `DATA_INCOMPLETE`, `INVALID` (hanya VALID dihitung/diranking).

## 2. IPO Keseluruhan
| Input | Proses | Output |
|---|---|---|
| Dataset awal 30 record (generate/load file), pilihan menu, input CRUD, kunci pencarian | Validasi -> simpan ke linked list -> hitung skor (VALID saja) -> sorting/searching/undo/file | Tabel data, status validasi, skor M1/M2/S, ranking, hasil pencarian, log aksi/undo, file data |

## 3. IPO Per Modul

### 3.1 M1 — Konsentrasi (bobot 100%)
| Indikator | Bobot | Arah | Input | Proses | Output skor |
|---|---:|---|---|---|---:|
| Konsentrasi polutan indeks A | 50% | URGENCY (BENEFIT-like) | `konsentrasiA` (unit sintetis) | validasi range; normalisasi min-max antar VALID: `100*(x-min)/(max-min)`, jika max==min -> 50 | skor A 0-100 |
| Konsentrasi polutan indeks B | 30% | URGENCY | `konsentrasiB` (unit sintetis) | normalisasi terpisah dari A (satuan/parameter berbeda) | skor B 0-100 |
| Lokasi pengukuran | 20% | CATEGORY | `lokasi` kategori | mapping rubrik: jalan=75; industri=100; permukiman=60; taman=25; lainnya/unknown -> INVALID/DATA_INCOMPLETE | skor lokasi |

`M1 = 0.50*skorA + 0.30*skorB + 0.20*skorLokasi`

### 3.2 M2 — Risiko (bobot 100%)
| Indikator | Bobot | Arah | Input | Proses | Output skor |
|---|---:|---|---|---|---:|
| Indeks paparan gabungan | 40% | URGENCY | turunan dari A,B,durasi | formula terpisah (asumsi generator): `0.5 * rata-rata(skorA,skorB) + 0.5 * skorDurasiPaparan`; skorDurasiPaparan = normalisasi URGENCY durasi (jam, range ditetapkan) | skor paparan 0-100 |
| Kategori risiko simulasi | 35% | URGENCY kategori | `risiko` | mapping: sangat rendah=0; rendah=25; sedang=50; tinggi=75; sangat tinggi=100 | skor risiko |
| Kelompok penerima rentan | 25% | URGENCY | `kelompokRentan` (jumlah sintetis) | validasi integer >=0 dalam range; normalisasi min-max URGENCY; max==min -> 50 | skor rentan |

`M2 = 0.40*skorPaparan + 0.35*skorRisiko + 0.25*skorRentan`

### 3.3 Skor Akhir
- Hanya untuk record `VALID`: `S = 0.50*M1 + 0.50*M2`.
- Presisi internal `double`; tampilan 2 desimal (`fixed<<setprecision(2)`). Tidak dibulatkan sebelum agregasi.

## 4. Struktur Data

### 4.1 Candidate / Record
`Candidate` (nama domain: `AirRecord`) menyimpan data mentah + skor turunan + status.
```cpp
struct AirRecord { // Candidate
    int id;                      // unik, 1..30
    std::string namaLokasi;      // fiktif
    double konsentrasiA;         // unit sintetis
    double konsentrasiB;         // unit sintetis
    std::string lokasiKategori;  // jalan/industri/permukiman/taman
    double durasiPaparanJam;     // unit jam sintetis
    std::string kategoriRisiko;  // sangat rendah..sangat tinggi
    int kelompokRentan;          // jumlah sintetis
    // turunan (diisi saat hitung, VALID saja)
    double skorA=0, skorB=0, skorLokasi=0, skorDurasi=0;
    double skorPaparan=0, skorRisiko=0, skorRentan=0;
    double m1=0, m2=0, s=0;
    std::string status;          // VALID / DATA_INCOMPLETE / INVALID
    std::string alasanStatus;    // penjelasan singkat
};
```

### 4.2 Node Linked List Manual
```cpp
struct Node {
    AirRecord data;
    Node* next;
};
```
- `head` pointer menunjuk node pertama.
- CRUD: tambah (append/insert), tampil (traversal), ubah (cari node lalu update), hapus (unlink node).
- Pointer dipakai eksplisit untuk traversal (`Node* cur = head`), sisip/hapus (`prev->next`), dan dealokasi (`delete`).

### 4.3 Stack LIFO Manual (riwayat/undo)
```cpp
struct Action {
    std::string jenis;   // ADD/UPDATE/DELETE
    AirRecord before;    // snapshot bila perlu
    AirRecord after;
};
struct Stack {
    Action data[MAX_ACTION];
    int top;             // -1 jika kosong
};
```
- Operasi: `init`, `isEmpty`, `isFull`, `push`, `pop`, `peek` (semua O(1)).

### 4.4 Struktur Bantu
- Array sementara `Node* refs[30+]` / vector pointer untuk sorting/ranking tanpa memutus linked list.
- Struct min/max per indikator numerik untuk normalisasi.

## 5. Menu Aplikasi (rencana)
1. Muat/Generate dataset (30 record, seed 42)
2. Tampilkan semua data
3. Tambah record
4. Ubah record
5. Hapus record
6. Cari record (Linear Search)
7. Hitung skor & tampilkan ranking (Selection Sort)
8. Undo aksi terakhir (Stack LIFO)
9. Simpan ke file / Muat dari file
0. Keluar

## 6. Validasi dan Error Handling
- Input menu: cek integer/range; salah -> pesan error, kembali ke menu.
- Field wajib kosong -> `DATA_INCOMPLETE` (bukan 0).
- Numerik gagal parse -> `INVALID`.
- Range (rencana, ditetapkan di tahap generator): `konsentrasiA` 0-500, `konsentrasiB` 0-300, `durasiPaparanJam` 0-24, `kelompokRentan` 0-1000 (integer). Di luar range -> `INVALID`.
- Kategori valid:
  - lokasi: `jalan`, `industri`, `permukiman`, `taman`
  - risiko: `sangat rendah`, `rendah`, `sedang`, `tinggi`, `sangat tinggi`
- Kategori kosong -> `DATA_INCOMPLETE`; tidak dikenal -> `INVALID`.
- Record non-VALID: tampilkan alasan, lewati perhitungan/ranking.
- File I/O: cek file bisa dibuka; gagal -> pesan error, tidak crash.
- Stack kosong saat undo -> pesan "tidak ada aksi".
- Duplikasi ID saat tambah -> tolak.

## 7. Aturan Ranking
- Hitung min/max hanya dari record VALID dalam dataset/skenario aktif.
- Hitung skor indikator -> M1/M2 -> S untuk VALID saja.
- Bentuk daftar pointer ke node VALID.
- Selection Sort manual menurun berdasarkan S (S terbesar = prioritas tertinggi).
- Tie-breaker (deterministik): S lebih besar, lalu M1 lebih besar, lalu M2 lebih besar, lalu ID lebih kecil.
- Tampilkan ranking dengan skor 2 desimal; tampilkan juga jumlah VALID/DATA_INCOMPLETE/INVALID.

## 8. Pseudocode

### 8.1 Alur Utama
```text
FUNCTION main()
    init list, stack
    LOOP
        tampilkan menu
        baca pilihan
        SWITCH pilihan
            CASE 1: loadOrGenerateDataset(list, seed=42)
            CASE 2: tampilkanList(list)
            CASE 3: tambahRecord(list, stack)
            CASE 4: ubahRecord(list, stack)
            CASE 5: hapusRecord(list, stack)
            CASE 6: cariRecord(list)
            CASE 7: hitungDanRanking(list)
            CASE 8: undo(stack, list)
            CASE 9: simpanAtauMuat(list)
            CASE 0: keluar
            DEFAULT: pesan error
    END LOOP
END FUNCTION
```

### 8.2 Validasi Record
```text
FUNCTION validasiRecord(r)
    IF ada field wajib kosong THEN return DATA_INCOMPLETE
    IF numerik tidak parseable THEN return INVALID
    IF nilai numerik di luar range THEN return INVALID
    IF kategori tidak dikenal THEN return INVALID
    return VALID
END FUNCTION
```

### 8.3 Hitung Skor (Call Stack)
```text
FUNCTION hitungDanRanking(list)
    kumpulkan refs VALID dari list           // O(n)
    hitungMinMax(refs)                        // O(n)
    FOR tiap ref VALID                        // O(n)
        hitungSkorRecord(ref, minmax)         // call stack
    END FOR
    selectionSortDesc(refs by S)              // O(n^2)
    tampilkanRanking(refs)
END FUNCTION

FUNCTION hitungSkorRecord(nodePtr, minmax)
    nodePtr.data.m1 = hitungM1(nodePtr.data, minmax)
    nodePtr.data.m2 = hitungM2(nodePtr.data, minmax)
    nodePtr.data.s  = 0.50*nodePtr.data.m1 + 0.50*nodePtr.data.m2
END FUNCTION

FUNCTION hitungM1(r, minmax)
    skorA = skorUrgency(r.konsentrasiA, minmax.Amin, minmax.Amax)
    skorB = skorUrgency(r.konsentrasiB, minmax.Bmin, minmax.Bmax)
    skorLok = mapLokasi(r.lokasiKategori)
    return 0.50*skorA + 0.30*skorB + 0.20*skorLok
END FUNCTION

FUNCTION hitungM2(r, minmax)
    skorDur = skorUrgency(r.durasiPaparanJam, minmax.Dmin, minmax.Dmax)
    skorPaparan = 0.5*((skorA+skorB)/2) + 0.5*skorDur
    skorRis = mapRisiko(r.kategoriRisiko)
    skorRent = skorUrgency(r.kelompokRentan, minmax.Rmin, minmax.Rmax)
    return 0.40*skorPaparan + 0.35*skorRis + 0.25*skorRent
END FUNCTION

FUNCTION skorUrgency(x, min, max)
    IF max == min THEN return 50
    return 100 * (x - min) / (max - min)
END FUNCTION
```

### 8.4 Selection Sort (manual)
```text
FUNCTION selectionSortDesc(arr, n)
    FOR i from 0 to n-2
        best = i
        FOR j from i+1 to n-1
            IF lebihPrioritas(arr[j], arr[best]) THEN best = j
        END FOR
        IF best != i THEN swap(arr[i], arr[best]) // swap pointer
    END FOR
END FUNCTION
```

### 8.5 Linear Search (manual)
```text
FUNCTION linearSearchById(head, key)
    cur = head
    pos = 0
    WHILE cur != NULL
        IF cur.data.id == key THEN return (cur, pos)
        cur = cur.next
        pos++
    END WHILE
    return (NULL, -1)
END FUNCTION
```

### 8.6 Stack Undo
```text
FUNCTION push(stack, action)
    IF isFull(stack) THEN return error
    stack.top++; stack.data[top] = action
END FUNCTION

FUNCTION undo(stack, list)
    IF isEmpty(stack) THEN tampilkan "tidak ada aksi"; return
    action = pop(stack)
    balikkan efek action pada list (berdasarkan jenis)
END FUNCTION
```

## 9. Flowchart Mermaid

### 9.1 Alur Utama
```mermaid
flowchart TD
    A[Mulai] --> B[Init linked list + stack]
    B --> C[Tampilkan menu]
    C --> D{Pilihan}
    D -->|1| E[Generate/Muat 30 data seed 42]
    D -->|2| F[Tampilkan semua record]
    D -->|3| G[Tambah record]
    D -->|4| H[Ubah record]
    D -->|5| I[Hapus record]
    D -->|6| J[Cari record Linear Search]
    D -->|7| K[Hitung skor + Ranking]
    D -->|8| L[Undo Stack LIFO]
    D -->|9| M[Simpan/Muat file]
    D -->|0| Z[Selesai]
    D -->|lain| X[Pesan error] --> C
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
```

### 9.2 Input / Validasi
```mermaid
flowchart TD
    A[Input field record] --> B{Field wajib kosong?}
    B -->|Ya| C[Set DATA_INCOMPLETE]
    B -->|Tidak| D{Numerik valid & parseable?}
    D -->|Tidak| E[Set INVALID]
    D -->|Ya| F{Dalam range?}
    F -->|Tidak| E
    F -->|Ya| G{Kategori dikenal?}
    G -->|Tidak| E
    G -->|Ya| H[Set VALID]
    C --> I[Simpan record + alasan]
    E --> I
    H --> I
```

### 9.3 Hitung Skor / Ranking
```mermaid
flowchart TD
    A[Mulai hitung] --> B[Ambil node VALID dari linked list]
    B --> C{Ada VALID?}
    C -->|Tidak| D[Tampilkan pesan tidak ada data VALID]
    C -->|Ya| E[Hitung min/max indikator numerik]
    E --> F[Untuk tiap record VALID: hitung M1, M2, S]
    F --> G[Selection Sort desc by S,tie-breaker]
    G --> H[Tampilkan ranking 2 desimal]
    H --> I[Selesai]
    D --> I
```

### 9.4 Searching
```mermaid
flowchart TD
    A[Input kunci ID/nama] --> B[cur = head, pos=0]
    B --> C{cur == NULL?}
    C -->|Ya| D[Not found]
    C -->|Tidak| E{cocok?}
    E -->|Ya| F[Return node + posisi]
    E -->|Tidak| G[cur = cur.next; pos++]
    G --> C
```

### 9.5 Penyimpanan / Muat
```mermaid
flowchart TD
    A[Pilih simpan/muat] --> B{Mode}
    B -->|Simpan| C[Buka file output]
    C --> D{Berhasil buka?}
    D -->|Tidak| E[Pesan error]
    D -->|Ya| F[Traversal linked list tulis CSV/TSV]
    F --> G[Tutup file]
    B -->|Muat| H[Buka file input]
    H --> I{Berhasil buka?}
    I -->|Tidak| E
    I -->|Ya| J[Baca baris parse field]
    J --> K[Validasi + buat node]
    K --> L[Bangun linked list baru]
    L --> G
```

## 10. Call Stack (jejak pemanggilan)
Contoh saat menu ranking dipilih:
```text
main()
  -> hitungDanRanking(list)
       -> kumpulkanValid(head)
       -> hitungMinMax(refs)
       -> hitungSkorRecord(ref)
            -> hitungM1(record,minmax)
                 -> skorUrgency(A,min,max)
                 -> skorUrgency(B,min,max)
                 -> mapLokasi(kategori)
            -> hitungM2(record,minmax)
                 -> skorUrgency(durasi,...)
                 -> mapRisiko(kategori)
                 -> skorUrgency(rentan,...)
       -> selectionSortDesc(refs,n)
       -> tampilkanRanking(refs)
```
Bukti call stack akan ditampilkan lewat urutan pemanggilan fungsi (dan bisa ditambah log debug saat implementasi).

## 11. Analisis Kompleksitas
| Operasi | Struktur/Algoritma | Kompleksitas Waktu | Ruang | Keterangan |
|---|---|---:|---:|---|
| Generate/muat 30 data | loop | O(n) | O(n) | n = 30 |
| Tampilkan semua | traversal linked list | O(n) | O(1) | kunjungi tiap node |
| Tambah record (append) | linked list | O(n) atau O(1) jika tail | O(1) | O(n) jika cari tail |
| Ubah/hapus/cari by key | Linear Search + pointer relink | O(n) | O(1) | traversal sampai ketemu |
| Hitung min/max + skor VALID | loop | O(n) | O(1) tambahan | n record |
| Selection Sort ranking | Selection Sort manual | O(n^2) | O(1) tambahan | dua loop bersarang |
| Linear Search | Linear Search manual | O(n) | O(1) | cek satu per satu |
| Push/Pop/Peek stack | stack array manual | O(1) | O(k) | k kapasitas stack |
| Simpan/muat file | traversal + I/O | O(n) | O(1) tambahan | per record |

## 12. Kepatuhan Batasan
- Tidak ada source code aplikasi pada tahap ini.
- Tidak pakai `std::sort`, `std::find`, `std::list`, `std::stack` dalam rancangan.
- Tidak ada klaim build/test PASS; tahap desain = NOT RUN build/test.
