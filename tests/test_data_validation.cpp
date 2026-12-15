#include "../src/air_record.h"
#include "../src/linked_list.h"
#include "../src/algorithms.h"
#include "../src/m1.h"
#include "../src/m2.h"

#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

static bool inSet(const std::string& s, const std::string& a, const std::string& b, const std::string& c, const std::string& d) {
    return s==a||s==b||s==c||s==d;
}
static bool inRisk(const std::string& s){ return s=="sangat rendah"||s=="rendah"||s=="sedang"||s=="tinggi"||s=="sangat tinggi"; }

int main() {
    LinkedList list; std::string err;
    int loaded = loadCsvToList("data/dataset_synthetic.csv", list, err);
    assert(loaded==30);
    assert(list.count()==30);

    bool seen[31]; for(int i=0;i<=30;++i) seen[i]=false;
    std::vector<Candidate> v;
    Node* cur=list.getHead();
    while(cur){ v.push_back(cur->data); cur=cur->next; }
    assert((int)v.size()==30);

    double minA=v[0].konsentrasiA,maxA=v[0].konsentrasiA,minB=v[0].konsentrasiB,maxB=v[0].konsentrasiB,minD=v[0].durasiPaparanJam,maxD=v[0].durasiPaparanJam;
    for(size_t i=0;i<v.size();++i){
        const Candidate& c=v[i];
        assert(c.id>=1 && c.id<=30);
        assert(!seen[c.id]); seen[c.id]=true;
        assert(!c.namaLokasi.empty());
        assert(c.konsentrasiA>=0.0 && c.konsentrasiA<=500.0);
        assert(c.konsentrasiB>=0.0 && c.konsentrasiB<=300.0);
        assert(inSet(c.lokasiKategori,"jalan","industri","permukiman","taman"));
        assert(c.durasiPaparanJam>=0.0 && c.durasiPaparanJam<=24.0);
        assert(c.indeksPaparanGabungan>=0.0 && c.indeksPaparanGabungan<=100.0);
        assert(inRisk(c.kategoriRisiko));
        assert(c.kelompokRentan>=0 && c.kelompokRentan<=1000);
        assert(c.status=="VALID");
        assert(c.dataOrigin=="SYNTHETIC");
        assert(c.seed==42);
        if(c.konsentrasiA<minA) minA=c.konsentrasiA;
        if(c.konsentrasiA>maxA) maxA=c.konsentrasiA;
        if(c.konsentrasiB<minB) minB=c.konsentrasiB;
        if(c.konsentrasiB>maxB) maxB=c.konsentrasiB;
        if(c.durasiPaparanJam<minD) minD=c.durasiPaparanJam;
        if(c.durasiPaparanJam>maxD) maxD=c.durasiPaparanJam;
    }
    for(int i=1;i<=30;++i) assert(seen[i]);
    std::cout<<"[PASS] 30 record, ID unik 1..30, rentang/kategori/status/origin/seed valid\n";

    // relation: indeks_paparan_gabungan = 0.5*((sA+sB)/2) + 0.5*sD
    double maxDiff=0.0;
    for(size_t i=0;i<v.size();++i){
        const Candidate& c=v[i];
        double sA = m1_normUrgency(c.konsentrasiA, minA, maxA);
        double sB = m1_normUrgency(c.konsentrasiB, minB, maxB);
        double sD = m1_normUrgency(c.durasiPaparanJam, minD, maxD);
        double exp = 0.5*((sA+sB)/2.0) + 0.5*sD;
        double diff = std::fabs(exp - c.indeksPaparanGabungan);
        if(diff>maxDiff) maxDiff=diff;
        assert(diff < 0.01);
    }
    std::cout<<"[PASS] relasi indeks_paparan_gabungan konsisten (maxDiff="<<maxDiff<<")\n";

    // boundary/incomplete/invalid parse cases
    Candidate c; std::string perr;
    assert(parseCsvRecordLine("31,Batas,0,0,taman,0,0,sangat rendah,0,VALID,SYNTHETIC,42",31,c,perr));
    assert(c.status=="VALID");
    assert(parseCsvRecordLine("32,Batas,500,300,industri,24,100,sangat tinggi,1000,VALID,SYNTHETIC,42",32,c,perr));
    assert(c.status=="VALID");
    // incomplete
    assert(parseCsvRecordLine("33,,100,100,jalan,10,50,sedang,100,VALID,SYNTHETIC,42",33,c,perr));
    assert(c.status=="DATA_INCOMPLETE");
    // invalid range
    assert(parseCsvRecordLine("34,X,501,100,jalan,10,50,sedang,100,VALID,SYNTHETIC,42",34,c,perr));
    assert(c.status=="INVALID");
    // invalid category
    assert(parseCsvRecordLine("35,X,100,100,kebun,10,50,sedang,100,VALID,SYNTHETIC,42",35,c,perr));
    assert(c.status=="INVALID");
    // bad numeric parse
    assert(!parseCsvRecordLine("36,X,xx,100,jalan,10,50,sedang,100,VALID,SYNTHETIC,42",36,c,perr));
    std::cout<<"[PASS] batas/incomplete/invalid/bad-parse\n";

    // tie-break ranking
    LinkedList t;
    Candidate x; x.id=3; x.namaLokasi="X"; x.konsentrasiA=100; x.konsentrasiB=100; x.lokasiKategori="jalan"; x.durasiPaparanJam=10; x.indeksPaparanGabungan=50; x.kategoriRisiko="sedang"; x.kelompokRentan=100; x.status="VALID"; x.dataOrigin="SYNTHETIC"; x.seed=42; x.alasanStatus="ok";
    Candidate y=x; y.id=1; y.namaLokasi="Y";
    Candidate z=x; z.id=2; z.namaLokasi="Z"; z.konsentrasiA=500; z.lokasiKategori="industri"; z.kategoriRisiko="sangat tinggi"; z.kelompokRentan=1000; z.durasiPaparanJam=24; // different S/M1 higher
    Candidate w=z; w.id=4; w.namaLokasi="W"; // same as z but higher ID
    std::string e2;
    assert(t.insertBack(x,e2)); assert(t.insertBack(w,e2)); assert(t.insertBack(y,e2)); assert(t.insertBack(z,e2));
    RankingSummary rs = buildRankingSummary(t);
    assert(rs.validCount==4);
    int cmp=0,sw=0; selectionSortRanking(rs.rows,cmp,sw);
    assert(rs.rows[0].data.id==2); // highest S/M1
    assert(rs.rows[1].data.id==4); // tie with 2 but bigger ID comes after
    assert(rs.rows[2].data.id==1); // tie among x/y by ID asc
    assert(rs.rows[3].data.id==3);
    std::cout<<"[PASS] tie-break S desc, M1 desc, ID asc\n";
    std::cout<<"ALL TESTS PASSED\n";
    return 0;
}
