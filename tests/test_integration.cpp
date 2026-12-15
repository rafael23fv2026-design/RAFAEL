#include "../src/algorithms.h"

#include <cassert>
#include <cmath>
#include <iostream>

static Candidate mk(int id, const std::string& status, const std::string& lokasi, const std::string& risiko,
                    double a, double b, double d, int r) {
    Candidate c; c.id=id; c.namaLokasi="N"+std::to_string(id); c.konsentrasiA=a; c.konsentrasiB=b;
    c.lokasiKategori=lokasi; c.durasiPaparanJam=d; c.kategoriRisiko=risiko; c.kelompokRentan=r;
    c.indeksPaparanGabungan=50; c.status=status; c.dataOrigin="SYNTHETIC"; c.seed=42;
    c.alasanStatus = status=="VALID" ? "ok" : "uji";
    return c;
}

static void testSummaryAndFinalScore() {
    LinkedList l; std::string e;
    l.insertBack(mk(1,"VALID","industri","sangat tinggi",500,300,24,1000), e);
    l.insertBack(mk(2,"DATA_INCOMPLETE","jalan","sedang",250,150,10,300), e);
    l.insertBack(mk(3,"INVALID","taman","rendah",0,0,0,0), e);
    l.insertBack(mk(4,"VALID","jalan","sedang",250,150,10,300), e);
    RankingSummary s = buildRankingSummary(l);
    assert(s.validCount==2 && s.incompleteCount==1 && s.invalidCount==1);
    assert(s.rows.size()==2);
    for (const auto& row : s.rows) {
        double expect = 0.50*row.m1 + 0.50*row.m2;
        assert(std::fabs(row.s-expect)<1e-9);
        assert(row.s>=0 && row.s<=100);
    }
    std::cout << "[PASS] integration: VALID-only summary + final S=0.50M1+0.50M2\n";
}

static void testEmptyList() {
    LinkedList l;
    RankingSummary s = buildRankingSummary(l);
    assert(s.rows.empty() && s.validCount==0 && s.incompleteCount==0 && s.invalidCount==0);
    int cmp=0, sw=0;
    std::vector<RankingRow> rows;
    selectionSortRanking(rows, cmp, sw);
    assert(cmp==0 && sw==0);
    std::cout << "[PASS] integration: empty list handled\n";
}

int main() {
    testSummaryAndFinalScore();
    testEmptyList();
    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
