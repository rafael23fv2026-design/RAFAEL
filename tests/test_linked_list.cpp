#include "../src/linked_list.h"

#include <cassert>
#include <fstream>
#include <iostream>

static Candidate makeCandidate(int id, const std::string& nama, const std::string& lokasi,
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

static void testEmpty() {
    LinkedList list;
    assert(list.isEmpty());
    assert(list.count() == 0);
    assert(list.getHead() == nullptr);
    assert(list.findById(1) == nullptr);
    Candidate del;
    std::string err;
    bool ok = list.deleteById(1, del, err);
    assert(!ok);
    std::cout << "[PASS] empty list\n";
}

static void testSingleNode() {
    LinkedList list;
    std::string err;
    assert(list.insertBack(makeCandidate(1,"A","jalan","rendah",10,10,1,10), err));
    assert(list.count() == 1);
    assert(!list.isEmpty());
    Node* n = list.findById(1);
    assert(n != nullptr);
    assert(n->next == nullptr);
    Candidate updated = makeCandidate(1,"A-ubah","jalan","sedang",20,20,2,20);
    assert(list.updateById(1, updated, err));
    assert(list.findById(1)->data.namaLokasi == "A-ubah");
    Candidate del;
    assert(list.deleteById(1, del, err));
    assert(list.isEmpty());
    assert(list.count() == 0);
    std::cout << "[PASS] single node insert/update/delete\n";
}

static void testManyAndPositions() {
    LinkedList list;
    std::string err;
    // insert 3 nodes
    assert(list.insertBack(makeCandidate(1,"N1","jalan","rendah",1,1,1,1), err));
    assert(list.insertBack(makeCandidate(2,"N2","industri","sedang",2,2,2,2), err));
    assert(list.insertBack(makeCandidate(3,"N3","taman","tinggi",3,3,3,3), err));
    assert(list.count() == 3);
    // delete head
    Candidate del;
    assert(list.deleteById(1, del, err));
    assert(del.id == 1);
    assert(list.count() == 2);
    assert(list.getHead() != nullptr);
    assert(list.getHead()->data.id == 2);
    // delete tail
    assert(list.deleteById(3, del, err));
    assert(del.id == 3);
    assert(list.count() == 1);
    assert(list.getHead()->data.id == 2);
    assert(list.getHead()->next == nullptr);
    // add more and delete middle
    assert(list.insertBack(makeCandidate(4,"N4","jalan","rendah",4,4,4,4), err));
    assert(list.insertBack(makeCandidate(5,"N5","jalan","rendah",5,5,5,5), err));
    assert(list.count() == 3); // ids 2,4,5
    assert(list.deleteById(4, del, err));
    assert(del.id == 4);
    assert(list.count() == 2);
    assert(list.findById(4) == nullptr);
    assert(list.getHead()->data.id == 2);
    assert(list.getHead()->next->data.id == 5);
    std::cout << "[PASS] many nodes + delete head/middle/tail\n";
}

static void testDuplicateAndNotFound() {
    LinkedList list;
    std::string err;
    assert(list.insertBack(makeCandidate(10,"X","jalan","rendah",1,1,1,1), err));
    bool dup = list.insertBack(makeCandidate(10,"Y","jalan","rendah",1,1,1,1), err);
    assert(!dup);
    assert(err.find("duplikat") != std::string::npos);
    Node* nf = list.findById(99);
    assert(nf == nullptr);
    Candidate del;
    std::string err2;
    bool delMissing = list.deleteById(99, del, err2);
    assert(!delMissing);
    assert(err2.find("tidak ditemukan") != std::string::npos);
    std::string err3;
    bool updMissing = list.updateById(99, makeCandidate(99,"Z","jalan","rendah",1,1,1,1), err3);
    assert(!updMissing);
    std::cout << "[PASS] duplicate ID and not-found cases\n";
}

static void testLoadCsv() {
    LinkedList list;
    std::string err;
    int loaded = loadCsvToList("data/dataset_synthetic.csv", list, err);
    assert(loaded == 30);
    assert(list.count() == 30);
    assert(list.findById(1) != nullptr);
    assert(list.findById(30) != nullptr);
    assert(list.findById(31) == nullptr);
    std::cout << "[PASS] load CSV 30 records\n";
}

static void testBadCsvLine() {
    const std::string badPath = "/tmp/bad_k14.csv";
    {
        std::ofstream out(badPath);
        out << "id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,indeks_paparan_gabungan,kategori_risiko,kelompok_rentan,status,data_origin,seed\n";
        out << "1,Titik-jalan-1,10,10,jalan,1,10,rendah,10,VALID,SYNTHETIC,42\n";
        out << "2,Titik-jalan-2,xx,10,jalan,1,10,rendah,10,VALID,SYNTHETIC,42\n"; // bad parse
    }
    LinkedList list;
    std::string err;
    int loaded = loadCsvToList(badPath, list, err);
    assert(loaded == -1);
    assert(err.find("Baris 3") != std::string::npos);
    assert(list.count() == 0); // no partial record committed
    assert(list.isEmpty());
    std::cout << "[INFO] bad CSV reported: " << err << "\n";
    std::cout << "[PASS] bad CSV line reported with line number, no partial commit\n";
}

static void testDeleteAllPositions() {
    LinkedList list;
    std::string err;
    for (int i = 1; i <= 5; ++i) {
        assert(list.insertBack(makeCandidate(i, "N"+std::to_string(i), "jalan", "rendah", i, i, i, i), err));
    }
    Candidate del;
    assert(list.deleteById(1, del, err)); // head
    assert(list.deleteById(3, del, err)); // middle (remaining 2,4,5)
    assert(list.deleteById(5, del, err)); // tail
    assert(list.deleteById(2, del, err));
    assert(list.deleteById(4, del, err)); // last
    assert(list.isEmpty());
    assert(list.count() == 0);
    std::cout << "[PASS] delete all positions until empty\n";
}

int main() {
    testEmpty();
    testSingleNode();
    testManyAndPositions();
    testDuplicateAndNotFound();
    testLoadCsv();
    testBadCsvLine();
    testDeleteAllPositions();
    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
