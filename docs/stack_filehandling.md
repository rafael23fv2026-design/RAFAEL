# Stack Manual, Riwayat/Undo, dan File Handling (Tahap 09)

## Stack aplikasi
- Implementasi: array tetap `HistoryAction data[50]`, `top` sebagai indeks elemen teratas.
- Operasi manual: `push`, `pop`, `peek`, `isEmpty`, `isFull`, `size`, `clear`; overflow dicek sebelum menulis.
- Menu 8 menampilkan riwayat dari `top` ke bawah (LIFO: aksi terakhir tampil pertama).
- Menu 12 memanggil `applyUndo`: pop aksi teratas lalu membalik ADD (hapus ID), UPDATE (kembalikan `before`), DELETE (insert `before`).
- Jika aksi gagal dibatalkan (misal ID bentrok), stack tidak di-pop sehingga data tidak berubah.

## File CSV
- Format 12 kolom tetap: `id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,indeks_paparan_gabungan,kategori_risiko,kelompok_rentan,status,data_origin,seed`.
- `csvEscapeField` membungkus field mengandung koma, tanda kutip, newline, atau carriage return; tanda kutip dalam field digandakan (`""`).
- Parser `splitCsv` membaca kutip dan koma di dalam kutip; newline di dalam field tidak didukung oleh format baris-per-baru ini.
- Presisi numerik disimpan dengan `max_digits10`; tampilan tetap 2 desimal di tabel/ranking.

## Load transaksional
- `loadCsvReplaceList` mem-parsing seluruh file ke `LinkedList` sementara.
- Jika ada baris rusak, kolom kurang, ID duplikat, file kosong, atau error baca, data aktif tidak disentuh.
- Data aktif hanya di-clear dan diganti setelah seluruh validasi berhasil.
- Error tulis/baca dicek dari stream (`ofstream`/`ifstream`) dan dilaporkan ke menu.

## Stack data vs Call Stack
- Stack data aplikasi adalah struktur eksplisit di heap/stack frame `HistoryStack`; isinya `HistoryAction` dan dipakai untuk undo.
- Call Stack runtime adalah rekaman frame fungsi yang dibuat otomatis saat pemanggilan bertingkat (misal `showRanking -> buildRankingSummary -> calculateScores -> calculateM1/M2`) dan dilepas saat fungsi kembali.
- Stack aplikasi bisa bertahan lintas menu sampai program selesai; frame Call Stack hanya hidup selama pemanggilan fungsi berlangsung.
- Keduanya LIFO, tetapi stack aplikasi dikelola oleh kode pengguna; Call Stack dikelola oleh runtime C++.
