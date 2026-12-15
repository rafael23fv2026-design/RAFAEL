# Pemetaan 6 Materi RPS (K14)

| Materi RPS | Lokasi kode | Fungsi/bukti | Cara demo/tes |
|---|---|---|---|
| Sorting manual | `src/algorithms.cpp`, `src/algorithms.h` | `selectionSortRanking` (Selection Sort), `isBetter` tie-break S desc,M1 desc,ID asc; swap seluruh `RankingRow`; hitung comparisons/swaps | Menu 6; `tests/test_sort_search.cpp` PASS |
| Searching manual | `src/algorithms.cpp` | `linearSearchById`, `linearSearchByNama`; visited count; tidak pakai `std::find` | Menu 3/7; `tests/test_sort_search.cpp` PASS |
| Pointer | `src/linked_list.h/.cpp`, `src/main.cpp` | `Node* next`, `head`, traversal pointer, `getHead()`, alamat node | Menu 11; `tests/test_linked_list.cpp` PASS |
| Linked List manual | `src/linked_list.h/.cpp` | `insertBack/insertFront/findById/updateById/deleteById/clear/loadCsvToList` | Menu 1-5/10; `tests/test_linked_list.cpp` PASS |
| Stack LIFO manual | `src/history_stack.h/.cpp`, `src/main.cpp` | Array tetap `top`, `push/pop/peek/isEmpty/isFull`, overflow check, undo ADD/UPDATE/DELETE | Menu 8/12; `tests/test_stack_filehandling.cpp` PASS |
| Call Stack (fungsi bertingkat) | `src/algorithms.cpp`, `src/m1.cpp`, `src/m2.cpp` | `showRanking -> buildRankingSummary -> calculateScores -> calculateM1/calculateM2` + log `[CALL]/[RET]` | Menu 6 output log; smoke test |

Catatan: `std::vector` dipakai sebagai wadah hasil ranking sementara (bukan pengganti 6 materi wajib); tidak ada `std::sort/std::find/std::list/std::stack`.
