#include "../src/history_stack.h"
#include "../src/linked_list.h"

#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

static Candidate mk(int id, const std::string& nama, const std::string& lokasi,
                    const std::string& risiko, double a, double b, double d, int rentan) {
    Candidate c;
    c.id = id;
    c.namaLokasi = nama;
    c.konsentrasiA = a;
    c.konsentrasiB = b;
    c.lokasiKategori = lokasi;
    c.durasiPaparanJam = d;
    c.indeksPaparanGabungan = 50.0;
    c.kategoriRisiko = risiko;
    c.kelompokRentan = rentan;
    c.status = "VALID";
    c.dataOrigin = "SYNTHETIC";
    c.seed = 42;
    c.alasanStatus = "ok";
    return c;
}

static bool sameCandidate(const Candidate& a, const Candidate& b) {
    return a.id == b.id && a.namaLokasi == b.namaLokasi &&
           std::fabs(a.konsentrasiA - b.konsentrasiA) < 1e-9 &&
           std::fabs(a.konsentrasiB - b.konsentrasiB) < 1e-9 &&
           a.lokasiKategori == b.lokasiKategori &&
           std::fabs(a.durasiPaparanJam - b.durasiPaparanJam) < 1e-9 &&
           std::fabs(a.indeksPaparanGabungan - b.indeksPaparanGabungan) < 1e-9 &&
           a.kategoriRisiko == b.kategoriRisiko &&
           a.kelompokRentan == b.kelompokRentan &&
           a.status == b.status && a.dataOrigin == b.dataOrigin && a.seed == b.seed;
}

static void assertUnchangedSentinel(const LinkedList& list) {
    assert(list.count() == 1);
    Node* n = list.findById(99);
    assert(n != nullptr);
    assert(n->data.namaLokasi == "SENTINEL");
}

static void testStackPrimitives() {
    HistoryStack st;
    HistoryAction a;
    assert(st.isEmpty());
    assert(!st.isFull());
    assert(!st.peek(a));
    assert(!st.pop(a));

    for (int i = 1; i <= HistoryStack::KAPASITAS; ++i) {
        HistoryAction x;
        x.deskripsi = "A" + std::to_string(i);
        assert(st.push(x));
    }
    assert(st.isFull());
    assert(st.size() == HistoryStack::KAPASITAS);
    HistoryAction extra;
    extra.deskripsi = "OVERFLOW";
    assert(!st.push(extra));
    assert(st.peek(a) && a.deskripsi == "A50");

    assert(st.pop(a) && a.deskripsi == "A50");
    assert(st.pop(a) && a.deskripsi == "A49");
    assert(!st.isEmpty());
    st.clear();
    assert(st.isEmpty());
    std::cout << "[PASS] stack push/pop/peek/isEmpty/isFull/overflow LIFO\n";
}

static void testUndoCrud() {
    LinkedList list;
    HistoryStack st;
    std::string err;
    Candidate base = mk(1, "Lokasi A", "jalan", "sedang", 100, 80, 5, 200);
    assert(list.insertBack(base, err));

    HistoryAction add;
    add.type = ACT_ADD;
    add.after = mk(2, "Lokasi B", "taman", "rendah", 10, 20, 1, 50);
    add.deskripsi = "TAMBAH 2";
    assert(st.push(add));
    assert(list.insertBack(add.after, err));
    assert(applyUndo(st, list, err));
    assert(list.count() == 1 && list.findById(2) == nullptr);
    assert(err.find("Undo TAMBAH 2") != std::string::npos);

    HistoryAction upd;
    upd.type = ACT_UPDATE;
    upd.before = base;
    upd.after = mk(1, "Lokasi A ubah", "industri", "tinggi", 400, 250, 20, 900);
    upd.deskripsi = "UBAH 1";
    assert(st.push(upd));
    assert(list.updateById(1, upd.after, err));
    assert(applyUndo(st, list, err));
    assert(sameCandidate(list.findById(1)->data, base));

    HistoryAction del;
    del.type = ACT_DELETE;
    del.before = base;
    del.deskripsi = "HAPUS 1";
    assert(st.push(del));
    assert(list.deleteById(1, del.after, err));
    assert(applyUndo(st, list, err));
    assert(list.count() == 1 && sameCandidate(list.findById(1)->data, base));
    assert(!applyUndo(st, list, err));
    std::cout << "[PASS] undo add/update/delete dengan stack LIFO\n";
}

static void testRoundTripEscaping() {
    const std::string path = "/tmp/k14_roundtrip_stage9.csv";
    LinkedList source;
    std::string err;
    Candidate tricky = mk(7, "Titik, \"Utama\"", "jalan", "sangat tinggi", 123.456789123, 45.678912345, 12.3456789, 777);
    assert(source.insertBack(tricky, err));
    assert(saveListToCsv(source, path, err));

    LinkedList target;
    int n = loadCsvReplaceList(path, target, err);
    assert(n == 1);
    assert(target.count() == 1);
    assert(sameCandidate(target.findById(7)->data, tricky));
    std::cout << "[PASS] round-trip CSV dengan escaping koma dan tanda kutip\n";
}

static void writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path.c_str());
    out << content;
}

static void testLoadErrorsAndTransaction() {
    const std::string header = "id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,indeks_paparan_gabungan,kategori_risiko,kelompok_rentan,status,data_origin,seed\n";
    LinkedList active;
    std::string err;
    assert(active.insertBack(mk(99, "SENTINEL", "jalan", "rendah", 1, 1, 1, 1), err));

    assert(loadCsvReplaceList("/tmp/k14_tidak_ada_stage9.csv", active, err) < 0);
    assert(err.find("Gagal membuka file") != std::string::npos);
    assertUnchangedSentinel(active);

    writeFile("/tmp/k14_kosong_stage9.csv", "");
    assert(loadCsvReplaceList("/tmp/k14_kosong_stage9.csv", active, err) < 0);
    assert(err.find("File kosong") != std::string::npos);
    assertUnchangedSentinel(active);

    writeFile("/tmp/k14_rusak_stage9.csv", header + "1,A,10,10,jalan,1,50,rendah,10,VALID,SYNTHETIC,42\n2,B,xx,10,jalan,1,50,rendah,10,VALID,SYNTHETIC,42\n");
    assert(loadCsvReplaceList("/tmp/k14_rusak_stage9.csv", active, err) < 0);
    assert(err.find("Baris 3") != std::string::npos);
    assertUnchangedSentinel(active);

    writeFile("/tmp/k14_kurang_stage9.csv", header + "1,A,10,10,jalan,1,50,rendah,10,VALID,SYNTHETIC\n");
    assert(loadCsvReplaceList("/tmp/k14_kurang_stage9.csv", active, err) < 0);
    assert(err.find("jumlah kolom") != std::string::npos);
    assertUnchangedSentinel(active);

    writeFile("/tmp/k14_dup_stage9.csv", header + "1,A,10,10,jalan,1,50,rendah,10,VALID,SYNTHETIC,42\n1,B,20,20,taman,2,50,rendah,20,VALID,SYNTHETIC,42\n");
    assert(loadCsvReplaceList("/tmp/k14_dup_stage9.csv", active, err) < 0);
    assert(err.find("duplikat") != std::string::npos);
    assertUnchangedSentinel(active);

    LinkedList emptySource;
    assert(!saveListToCsv(emptySource, "/tmp/k14_tidak_ada_dir_stage9/out.csv", err));
    assert(err.find("Gagal membuka file") != std::string::npos);
    std::cout << "[PASS] file errors + transactional load menjaga data aktif\n";
}

int main() {
    testStackPrimitives();
    testUndoCrud();
    testRoundTripEscaping();
    testLoadErrorsAndTransaction();
    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
