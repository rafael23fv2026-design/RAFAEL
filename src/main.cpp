#include "linked_list.h"
#include "algorithms.h"
#include "history_stack.h"

#include <iostream>
#include <string>

static bool readInt(const std::string& label, int& out, bool allowEmpty = false) {
    std::string line;
    std::cout << label;
    if (!std::getline(std::cin, line)) {
        std::cout << "EOF terdeteksi.\n";
        return false;
    }
    if (trimCopy(line).empty() && allowEmpty) return false;
    char* end = nullptr;
    long val = std::strtol(line.c_str(), &end, 10);
    if (end == line.c_str() || *end != '\0') {
        std::cout << "Input harus berupa integer.\n";
        out = 0;
        return false;
    }
    out = static_cast<int>(val);
    return true;
}

static bool readDouble(const std::string& label, double& out) {
    std::string line;
    std::cout << label;
    if (!std::getline(std::cin, line)) {
        std::cout << "EOF terdeteksi.\n";
        return false;
    }
    char* end = nullptr;
    double val = std::strtod(line.c_str(), &end);
    if (end == line.c_str() || *end != '\0') {
        std::cout << "Input harus berupa angka.\n";
        out = 0.0;
        return false;
    }
    out = val;
    return true;
}

static bool readLineSafe(const std::string& label, std::string& out, bool allowEmpty = false) {
    std::cout << label;
    if (!std::getline(std::cin, out)) {
        std::cout << "EOF terdeteksi.\n";
        return false;
    }
    out = trimCopy(out);
    if (out.empty() && !allowEmpty) {
        std::cout << "String kosong tidak diperbolehkan.\n";
        return false;
    }
    return true;
}

static bool inputCandidate(Candidate& c, bool isNew) {
    if (isNew) {
        int id = 0;
        if (!readInt("ID (integer): ", id)) return false;
        if (id <= 0) { std::cout << "ID harus positif.\n"; return false; }
        c.id = id;
    }
    if (!readLineSafe("Nama lokasi: ", c.namaLokasi)) return false;
    if (!readDouble("Konsentrasi A (0-500): ", c.konsentrasiA)) return false;
    if (!readDouble("Konsentrasi B (0-300): ", c.konsentrasiB)) return false;
    if (!readLineSafe("Lokasi kategori (jalan/industri/permukiman/taman): ", c.lokasiKategori, true)) return false;
    if (!readDouble("Durasi paparan jam (0-24): ", c.durasiPaparanJam)) return false;
    if (!readLineSafe("Kategori risiko (sangat rendah/rendah/sedang/tinggi/sangat tinggi): ", c.kategoriRisiko, true)) return false;
    double rentan = 0.0;
    if (!readDouble("Kelompok rentan (0-1000): ", rentan)) return false;
    c.kelompokRentan = static_cast<int>(rentan);
    c.indeksPaparanGabungan = 0.0;
    c.dataOrigin = "SYNTHETIC";
    c.seed = 42;
    bool missing = c.namaLokasi.empty() || c.lokasiKategori.empty() || c.kategoriRisiko.empty();
    bool rangeBad = (c.konsentrasiA < 0 || c.konsentrasiA > 500 || c.konsentrasiB < 0 || c.konsentrasiB > 300 ||
                     c.durasiPaparanJam < 0 || c.durasiPaparanJam > 24 || c.kelompokRentan < 0 || c.kelompokRentan > 1000);
    bool catBad = (!isValidLokasi(c.lokasiKategori) || !isValidRisiko(c.kategoriRisiko));
    if (missing) { c.status = "DATA_INCOMPLETE"; c.alasanStatus = "field wajib kosong/tidak diketahui"; }
    else if (rangeBad || catBad) { c.status = "INVALID"; c.alasanStatus = "nilai di luar rentang/kategori tidak dikenal"; }
    else { c.status = "VALID"; c.alasanStatus = "ok"; }
    return true;
}

int main() {
    LinkedList list;
    std::string err;
    int loaded = loadCsvReplaceList("data/dataset_synthetic.csv", list, err);
    if (loaded < 0) std::cout << "Gagal memuat CSV awal: " << err << "\n";
    else std::cout << "Dataset dimuat: " << loaded << " record\n";

    HistoryStack riwayat;
    while (true) {
        std::cout << "\n=== K14 Air Monitor (Integrasi M1/M2 + Ranking) ===\n";
        std::cout << "1. Tampilkan semua\n";
        std::cout << "2. Tambah record\n";
        std::cout << "3. Cari by ID (Linear Search)\n";
        std::cout << "4. Ubah record by ID\n";
        std::cout << "5. Hapus record by ID\n";
        std::cout << "6. Hitung skor (M1/M2/S) + ranking\n";
        std::cout << "7. Cari by nama lokasi (Linear Search)\n";
        std::cout << "8. Tampilkan riwayat aksi\n";
        std::cout << "9. Simpan ke CSV\n";
        std::cout << "10. Muat dari CSV\n";
        std::cout << "11. Demo pointer (alamat node)\n";
        std::cout << "12. Undo aksi terakhir (Stack LIFO)\n";
        std::cout << "0. Keluar\n";
        int pilih = -1;
        if (!readInt("Pilih menu: ", pilih, true)) {
            char c;
            if (!std::cin.get(c)) break;
            std::cout << "Pilihan tidak valid.\n";
            continue;
        }
        if (std::cin.eof()) break;
        if (pilih == 0) break;

        if (pilih == 1) {
            list.display();
        } else if (pilih == 2) {
            if (list.isEmpty()) std::cout << "List kosong.\n";
            Candidate c;
            if (!inputCandidate(c, true)) continue;
            std::string e;
            if (list.insertBack(c, e)) {
                HistoryAction a;
                a.type = ACT_ADD;
                a.before = Candidate();
                a.after = c;
                a.deskripsi = "TAMBAH ID " + std::to_string(c.id);
                if (!riwayat.push(a)) std::cout << "Record ditambah, tetapi riwayat penuh (undo tidak tersedia).";
                else std::cout << "Record ditambah.";
                std::cout << "\n";
            } else std::cout << "Gagal tambah: " << e << "\n";
        } else if (pilih == 3) {
            if (list.isEmpty()) { std::cout << "List kosong.\n"; continue; }
            int id = 0; if (!readInt("ID: ", id)) continue;
            int visited = 0;
            Node* n = linearSearchById(list, id, visited);
            std::cout << "(Linear Search visited=" << visited << ")\n";
            if (!n) std::cout << "ID tidak ditemukan.\n";
            else { printCandidateHeader(); printCandidateRow(n->data); }
        } else if (pilih == 4) {
            if (list.isEmpty()) { std::cout << "List kosong.\n"; continue; }
            int id = 0; if (!readInt("ID yang diubah: ", id)) continue;
            Node* n = list.findById(id);
            if (!n) { std::cout << "ID tidak ditemukan.\n"; continue; }
            Candidate before = n->data;
            Candidate c = n->data;
            std::cout << "Masukkan data baru (ID tetap " << id << ")\n";
            if (!inputCandidate(c, false)) continue;
            std::string e;
            if (list.updateById(id, c, e)) {
                HistoryAction a;
                a.type = ACT_UPDATE;
                a.before = before;
                a.after = c;
                a.deskripsi = "UBAH ID " + std::to_string(id);
                if (!riwayat.push(a)) std::cout << "Record diubah, tetapi riwayat penuh (undo tidak tersedia).";
                else std::cout << "Record diubah.";
                std::cout << "\n";
            } else std::cout << "Gagal ubah: " << e << "\n";
        } else if (pilih == 5) {
            if (list.isEmpty()) { std::cout << "List kosong.\n"; continue; }
            int id = 0; if (!readInt("ID yang dihapus: ", id)) continue;
            Candidate del; std::string e;
            if (list.deleteById(id, del, e)) {
                HistoryAction a;
                a.type = ACT_DELETE;
                a.before = del;
                a.after = Candidate();
                a.deskripsi = "HAPUS ID " + std::to_string(id);
                if (!riwayat.push(a)) std::cout << "Record dihapus, tetapi riwayat penuh (undo tidak tersedia).";
                else std::cout << "Record dihapus.";
                std::cout << "\n";
            } else std::cout << "Gagal hapus: " << e << "\n";
        } else if (pilih == 6) {
            showRanking(list);
        } else if (pilih == 7) {
            if (list.isEmpty()) { std::cout << "List kosong.\n"; continue; }
            std::string nama;
            if (!readLineSafe("Nama lokasi (exact): ", nama)) continue;
            int visited = 0;
            Node* n = linearSearchByNama(list, nama, visited);
            std::cout << "(Linear Search visited=" << visited << ")\n";
            if (!n) std::cout << "Nama tidak ditemukan.\n";
            else { printCandidateHeader(); printCandidateRow(n->data); }
        } else if (pilih == 8) {
            riwayat.display();
        } else if (pilih == 9) {
            std::string path;
            if (!readLineSafe("Path CSV: ", path)) continue;
            std::string e;
            bool ok = saveListToCsv(list, path, e);
            std::cout << (ok ? "Tersimpan.\n" : "Gagal: " + e + "\n");
        } else if (pilih == 10) {
            std::string path;
            if (!readLineSafe("Path CSV: ", path)) continue;
            std::string e;
            int n = loadCsvReplaceList(path, list, e);
            if (n < 0) std::cout << "Gagal muat: " << e << "\n";
            else std::cout << "Muat " << n << " record.\n";
        } else if (pilih == 11) {
            std::cout << "Head: " << list.getHead() << "\n";
            list.displayWithAddresses();
        } else if (pilih == 12) {
            std::string e;
            if (applyUndo(riwayat, list, e)) std::cout << "Undo berhasil: " << e << "\n";
            else std::cout << "Gagal undo: " << e << "\n";
        } else {
            std::cout << "Pilihan di luar menu.\n";
        }
    }
    return 0;
}
