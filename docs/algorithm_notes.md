# Algorithm Notes — Tahap 05 (K14)

## 1. Selection Sort Manual (Ranking)
- File: `src/algorithms.cpp` (`selectionSortRanking`)
- Kriteria: skor akhir `S` menurun. Tie-break: `S` desc, `M1` desc, `ID` asc.
- Swap: **seluruh record** (`RankingRow` struct, berisi data+M1+M2+S) ditukar, bukan hanya skor.
- Tidak memakai `std::sort`.

Pseudocode:
```text
procedure selectionSortRanking(arr, n):
  for i from 0 to n-2:
    best = i
    for j from i+1 to n-1:
      if isBetter(arr[j], arr[best]): best = j
    if best != i: swap(arr[i], arr[best])  // swap seluruh record
```

Trace singkat (contoh [S=10,id1], [S=30,id2], [S=20,id3]):
- i=0: best=1 (30) -> swap index0<->1 => [30,id2],[10,id1],[20,id3]
- i=1: best=2 (20) -> swap index1<->2 => [30,id2],[20,id3],[10,id1]
- comparisons=3, swaps=2

Kompleksitas: waktu O(n^2) (dua loop), ruang tambahan O(1).

## 2. Linear Search Manual
- File: `src/algorithms.cpp` (`linearSearchById`, `linearSearchByNama`)
- Mencari pada linked list dengan traversal pointer dari `head`.
- Kembalikan pointer node jika ditemukan, `nullptr` jika tidak; `visitedCount` untuk bukti.

Pseudocode:
```text
function linearSearchById(head, key):
  cur=head; visited=0
  while cur != null:
    visited++
    if cur.data.id == key: return (cur, visited)
    cur = cur.next
  return (null, visited)
```

Kompleksitas: waktu O(n), ruang O(1). Kasus: kosong O(1), satu elemen O(1), ditemukan/tidak ditemukan O(n).

## 3. Call Stack (fungsi bertingkat nyata)
Alur nyata (bukan struct palsu): `mainMenu()` -> `showRanking()` -> `buildRanking()` -> `calculateScores()`.
- `showRanking()` memanggil `buildRanking()` untuk mengumpulkan VALID + hitung skor, lalu memanggil `selectionSortRanking()`.
- `buildRanking()` memanggil `calculateScores()` per record VALID.
- Bukti runtime: log `[CALL]`/`[RET ]` pada output fungsi (lihat hasil test).

Contoh jejak:
```text
[CALL] showRanking()
  [CALL] buildRanking()
    [CALL] calculateScores() ID 1
    [RET ] calculateScores() ID 1
  [CALL] buildRanking() keluar
  [CALL] selectionSortRanking()
  [RET ] selectionSortRanking()
[RET ] showRanking()
```

## 4. Lokasi Kode Bukti
- Selection Sort + tie-break: `src/algorithms.cpp:selectionSortRanking`, `isBetter`
- Linear Search ID/nama: `src/algorithms.cpp:linearSearchById`, `linearSearchByNama`
- Call stack chain: `src/algorithms.cpp:showRanking/buildRanking/calculateScores` (dipanggil dari menu `src/main.cpp`)
- Test: `tests/test_sort_search.cpp`
