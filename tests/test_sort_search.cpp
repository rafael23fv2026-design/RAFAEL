#include "../src/algorithms.h"
#include <cassert>
#include <iostream>
#include <vector>

static Candidate makeC(int id, const std::string& nama, const std::string& lokasi, const std::string& risiko,
                       double a, double b, double d, int rentan, const std::string& status="VALID") {
    Candidate c; c.id=id; c.namaLokasi=nama; c.lokasiKategori=lokasi; c.kategoriRisiko=risiko;
    c.konsentrasiA=a; c.konsentrasiB=b; c.durasiPaparanJam=d; c.kelompokRentan=rentan;
    c.indeksPaparanGabungan=0; c.status=status; c.dataOrigin="SYNTHETIC"; c.seed=42; c.alasanStatus="ok";
    return c;
}

static void testLinearSearch() {
    LinkedList list; std::string err;
    list.insertBack(makeC(1,"Alpha","jalan","rendah",10,10,1,10), err);
    list.insertBack(makeC(2,"Beta","industri","tinggi",20,20,2,20), err);
    list.insertBack(makeC(3,"Gamma","taman","sedang",30,30,3,30), err);
    int visited=0;
    Node* n = linearSearchById(list, 2, visited);
    assert(n != nullptr);
    assert(n->data.id == 2);
    assert(visited == 2);
    Node* n2 = linearSearchById(list, 99, visited);
    assert(n2 == nullptr);
    assert(visited == 3);
    Node* n3 = linearSearchByNama(list, "Gamma", visited);
    assert(n3 != nullptr && n3->data.id == 3);
    assert(visited == 3);
    Node* n4 = linearSearchByNama(list, "Zeta", visited);
    assert(n4 == nullptr);
    assert(visited == 3);
    std::cout << "[PASS] linear search found/not-found + visited count\n";
}

static void testLinearSearchEmptySingle() {
    LinkedList empty; int visited=0;
    assert(linearSearchById(empty, 1, visited) == nullptr);
    assert(visited == 0);
    LinkedList one; std::string err; one.insertBack(makeC(5,"Solo","jalan","rendah",1,1,1,1), err);
    assert(linearSearchById(one,5,visited)!=nullptr);
    assert(visited==1);
    assert(linearSearchById(one,6,visited)==nullptr);
    assert(visited==1);
    std::cout << "[PASS] linear search empty/single\n";
}

static void testSelectionSortBasic() {
    std::vector<RankingRow> arr;
    RankingRow a; a.data=makeC(1,"A","jalan","rendah",1,1,1,1); a.s=10; a.m1=10; a.m2=10; arr.push_back(a);
    RankingRow b; b.data=makeC(2,"B","jalan","rendah",2,2,2,2); b.s=30; b.m1=30; b.m2=30; arr.push_back(b);
    RankingRow c; c.data=makeC(3,"C","jalan","rendah",3,3,3,3); c.s=20; c.m1=20; c.m2=20; arr.push_back(c);
    int cmp=0, sw=0;
    selectionSortRanking(arr, cmp, sw);
    assert(arr[0].data.id==2);
    assert(arr[1].data.id==3);
    assert(arr[2].data.id==1);
    assert(cmp == 3); // n*(n-1)/2 = 3
    std::cout << "[PASS] selection sort basic descending by S\n";
}

static void testSelectionSortTieBreak() {
    std::vector<RankingRow> arr;
    RankingRow a; a.data=makeC(5,"A","jalan","rendah",1,1,1,1); a.s=50; a.m1=40; a.m2=60; arr.push_back(a);
    RankingRow b; b.data=makeC(2,"B","jalan","rendah",1,1,1,1); b.s=50; b.m1=40; b.m2=60; arr.push_back(b); // same S,M1 -> ID asc
    RankingRow c; c.data=makeC(3,"C","jalan","rendah",1,1,1,1); c.s=50; c.m1=70; c.m2=30; arr.push_back(c); // higher M1
    int cmp=0, sw=0;
    selectionSortRanking(arr, cmp, sw);
    assert(arr[0].data.id==3); // highest M1
    assert(arr[1].data.id==2); // tie then smaller ID
    assert(arr[2].data.id==5);
    std::cout << "[PASS] selection sort tie-break (S desc, M1 desc, ID asc)\n";
}

static void testSelectionSortEdge() {
    std::vector<RankingRow> empty; int cmp=0,sw=0;
    selectionSortRanking(empty, cmp, sw);
    assert(cmp==0 && sw==0);
    std::vector<RankingRow> one; RankingRow r; r.data=makeC(1,"A","jalan","rendah",1,1,1,1); r.s=1; one.push_back(r);
    selectionSortRanking(one, cmp, sw);
    assert(cmp==0 && sw==0 && one[0].data.id==1);
    // reverse sorted
    std::vector<RankingRow> rev;
    for(int i=1;i<=5;i++){ RankingRow x; x.data=makeC(i,"N","jalan","rendah",i,i,i,i); x.s=i; x.m1=i; x.m2=i; rev.push_back(x);} // ascending S
    selectionSortRanking(rev, cmp, sw);
    assert(rev[0].s==5 && rev[4].s==1);
    assert(cmp==10); // 5*4/2
    std::cout << "[PASS] selection sort empty/single/reverse\n";
}

static void testBuildRankingSkipsInvalid() {
    LinkedList list; std::string err;
    list.insertBack(makeC(1,"A","industri","sangat tinggi",500,300,24,1000,"VALID"), err);
    list.insertBack(makeC(2,"B","taman","sangat rendah",0,0,0,0,"INVALID"), err);
    list.insertBack(makeC(3,"C","jalan","sedang",250,150,10,300,"VALID"), err);
    std::vector<RankingRow> rows = buildRanking(list);
    assert(rows.size()==2);
    assert((rows[0].data.id==1 && rows[1].data.id==3) || (rows[0].data.id==3 && rows[1].data.id==1));
    // scores should be computed
    bool found1=false; bool found3=false;
    for(auto &r: rows){ if(r.data.id==1){found1=true; assert(r.s>=0 && r.s<=100);} if(r.data.id==3){found3=true;} }
    assert(found1 && found3);
    std::cout << "[PASS] buildRanking skips non-VALID and calculates scores\n";
}

int main(){
    testLinearSearch();
    testLinearSearchEmptySingle();
    testSelectionSortBasic();
    testSelectionSortTieBreak();
    testSelectionSortEdge();
    testBuildRankingSkipsInvalid();
    std::cout<<"ALL TESTS PASSED\n";
    return 0;
}
