# AGENTS.md — Aturan Kerja OpenCode (K14)

## Identitas
- Repo: UAS algoritma pemrograman, Kelompok K14 (Pemantauan polusi udara dan analisis risiko).
- Model AI yang diizinkan: **hanya Big Pickle melalui OpenCode**. Dilarang model/provider lain, fallback, atau auto-switch.

## Batas Wajib
- FULL STOP jika Big Pickle limit/rate-limit/tidak tersedia/minta bayar/API key berbayar/status gratis tidak jelas. Jangan retry berulang, jangan ganti model, jangan aktifkan billing.
- Gunakan hanya layanan/kuota gratis (GitHub Codespaces, GitHub). Jangan minta/aktifkan pembayaran.
- Jangan pernah menulis token/password/API key/secret ke file, commit, chat, atau log.
- Jangan ubah visibility repo / publish GitHub Pages tanpa persetujuan eksplisit seluruh anggota kelompok sesuai arahan dosen.

## Aturan Teknis
- Implementasi utama: **C++17** (`g++`), standard library saja.
- Jangan pakai `std::sort` (pengganti sorting manual), `std::find` (pengganti searching manual), `std::list` (linked list), `std::stack` (stack).
- Dataset sintetis tepat 30 record, fiktif, seed default 42, deterministik.
- Status record: `VALID`, `DATA_INCOMPLETE`, `INVALID`. Hanya `VALID` dihitung/diranking.
- `DATA_INCOMPLETE` bukan skor 0; nilai di luar rentang = `INVALID`.
- Simpan presisi internal; tampilkan skor 2 desimal. Jangan bulatkan sebelum agregasi.
- Jangan klaim build/test PASS tanpa bukti perintah yang dijalankan.

## Cara Kerja Per Tahap
1. Kerjakan hanya tahap yang diminta (Prompt 01-12 berurutan).
2. Baca file relevan sebelum mengubah; jangan menimpa pekerjaan tanpa cek.
3. Ubah file minimal yang diperlukan.
4. Setelah tahap selesai: jalankan tes yang relevan (jika ada), catat PASS/FAIL/NOT RUN dengan bukti.
5. Perbarui `PROGRESS.md` (tahap, status, bukti, kendala).
6. Laporkan file berubah, perintah, hasil aktual, masalah belum selesai.
7. Jangan lanjut tahap berikutnya sebelum diminta.

## Git/Publikasi
- Jangan commit/push kecuali diminta eksplisit dan ada persetujuan publikasi.
- Sebelum commit/push: cek `git status`, pastikan tidak ada secret/data pribadi.
- Jika publikasi diblokir: catat `PUBLISH_BLOCKED` di `PROGRESS.md`.
