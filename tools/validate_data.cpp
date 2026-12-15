#include "../src/air_record.h"
#include "../src/m1.h"
#include "../src/m2.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Row {
    Candidate c;
    double skorA=0, skorB=0, skorLokasi=0, skorDurasi=0, skorPaparan=0, skorRisiko=0, skorRentan=0;
    double m1=0, m2=0, s=0;
};

static void sortDoubles(std::vector<double>& a) { // selection sort manual
    for (size_t i=0;i<a.size();++i){ size_t best=i; for(size_t j=i+1;j<a.size();++j) if(a[j]<a[best]) best=j; if(best!=i){ double t=a[i]; a[i]=a[best]; a[best]=t; } }
}
static double median(std::vector<double> a){
    if(a.empty()) return 0;
    sortDoubles(a);
    size_t n=a.size();
    if(n%2==1) return a[n/2];
    return (a[n/2-1]+a[n/2])/2.0;
}
static double mean(const std::vector<double>& a){ if(a.empty()) return 0; double s=0; for(size_t i=0;i<a.size();++i) s+=a[i]; return s/a.size(); }
static double minv(const std::vector<double>& a){ double m=a[0]; for(size_t i=1;i<a.size();++i) if(a[i]<m) m=a[i]; return m; }
static double maxv(const std::vector<double>& a){ double m=a[0]; for(size_t i=1;i<a.size();++i) if(a[i]>m) m=a[i]; return m; }


static int countBy(const std::vector<Row>& rows, const std::string& field, const std::string& val){
    int c=0; for(size_t i=0;i<rows.size();++i){ const Candidate& r=rows[i].c;
        std::string v = (field=="lokasi"?r.lokasiKategori:(field=="risiko"?r.kategoriRisiko:r.status));
        if(v==val) c++; }
    return c;
}

static void printStats(const std::string& name, const std::vector<double>& a){
    std::cout<<std::fixed<<std::setprecision(2);
    std::cout<<"  "<<name<<": min="<<minv(a)<<" max="<<maxv(a)<<" mean="<<mean(a)<<" median="<<median(a)<<"\n";
}

static void computeScores(std::vector<Row>& rows){
    // min/max over VALID only
    std::vector<size_t> vidx;
    for(size_t i=0;i<rows.size();++i) if(rows[i].c.status=="VALID") vidx.push_back(i);
    if(vidx.empty()) return;
    double minA=rows[vidx[0]].c.konsentrasiA,maxA=minA,minB=rows[vidx[0]].c.konsentrasiB,maxB=minB;
    double minD=rows[vidx[0]].c.durasiPaparanJam,maxD=minD,minR=rows[vidx[0]].c.kelompokRentan,maxR=minR;
    for(size_t k=1;k<vidx.size();++k){ const Candidate& c=rows[vidx[k]].c;
        if(c.konsentrasiA<minA) minA=c.konsentrasiA;
        if(c.konsentrasiA>maxA) maxA=c.konsentrasiA;
        if(c.konsentrasiB<minB) minB=c.konsentrasiB;
        if(c.konsentrasiB>maxB) maxB=c.konsentrasiB;
        if(c.durasiPaparanJam<minD) minD=c.durasiPaparanJam;
        if(c.durasiPaparanJam>maxD) maxD=c.durasiPaparanJam;
        if(c.kelompokRentan<minR) minR=c.kelompokRentan;
        if(c.kelompokRentan>maxR) maxR=c.kelompokRentan;
    }
    for(size_t k=0;k<vidx.size();++k){ Row& r=rows[vidx[k]];
        M1Result m1 = calculateM1(r.c.konsentrasiA,r.c.konsentrasiB,r.c.lokasiKategori,minA,maxA,minB,maxB);
        M2Result m2 = calculateM2(m1.skorA,m1.skorB,r.c.durasiPaparanJam,r.c.kategoriRisiko,(double)r.c.kelompokRentan,minD,maxD,minR,maxR);
        r.skorA=m1.skorA; r.skorB=m1.skorB; r.skorLokasi=m1.skorLokasi;
        r.skorDurasi=m2.skorDurasi; r.skorPaparan=m2.skorPaparan; r.skorRisiko=m2.skorRisiko; r.skorRentan=m2.skorRentan;
        r.m1=m1.m1; r.m2=m2.m2; r.s=0.50*r.m1+0.50*r.m2;
    }
}

struct RankItem { int id; double m1; double m2; double s; };
static void sortRank(std::vector<RankItem>& a, double w1, double w2){
    for(size_t i=0;i<a.size();++i){ a[i].s = w1*a[i].m1 + w2*a[i].m2; }
    // selection sort desc S, desc M1, asc ID
    for(size_t i=0;i<a.size();++i){ size_t best=i; for(size_t j=i+1;j<a.size();++j){
        bool better=false;
        if(a[j].s>a[best].s) better=true; else if(std::fabs(a[j].s-a[best].s)<1e-9){ if(a[j].m1>a[best].m1) better=true; else if(std::fabs(a[j].m1-a[best].m1)<1e-9 && a[j].id<a[best].id) better=true; }
        if(better) best=j; }
        if(best!=i){ RankItem t=a[i]; a[i]=a[best]; a[best]=t; }
    }
}
static int rankOf(const std::vector<RankItem>& a, int id){ for(size_t i=0;i<a.size();++i) if(a[i].id==id) return (int)i+1; return -1; }

int main(int argc, char** argv){
    std::string path = (argc>1)?argv[1]:"data/dataset_synthetic.csv";
    std::ifstream in(path.c_str());
    if(!in){ std::cout<<"FAIL: cannot open "<<path<<"\n"; return 2; }
    std::string line; int lineNo=0; bool headerSeen=false; std::string header="";
    std::vector<Row> rows; std::vector<std::string> errors;
    while(std::getline(in,line)){
        lineNo++; if(line.empty()||line=="\r") continue; if(!line.empty()&&line.back()=='\r') line.pop_back();
        if(!headerSeen){ headerSeen=true; header=line; continue; }
        Candidate c; std::string err;
        if(!parseCsvRecordLine(line,lineNo,c,err)){ errors.push_back(err); continue; }
        Row r; r.c=c; rows.push_back(r);
    }
    if(in.bad()){ std::cout<<"FAIL: read error\n"; return 2; }

    std::cout<<"=== VALIDATOR K14 (C++17) ===\n";
    std::cout<<"File: "<<path<<"\n";
    std::cout<<"Header: "<<header<<"\n";
    bool headerOk = (header=="id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,indeks_paparan_gabungan,kategori_risiko,kelompok_rentan,status,data_origin,seed");
    std::cout<<"Header valid: "<<(headerOk?"YA":"TIDAK")<<"\n";
    std::cout<<"Jumlah record data: "<<rows.size()<<"\n";
    std::cout<<"Jumlah parse error baris: "<<errors.size()<<"\n";
    for(size_t i=0;i<errors.size() && i<10;++i) std::cout<<"  - "<<errors[i]<<"\n";

    // ID uniqueness
    bool idUnique=true;
    for(size_t i=0;i<rows.size();++i){
        for(size_t j=i+1;j<rows.size();++j) if(rows[i].c.id==rows[j].c.id){ idUnique=false; std::cout<<"  DUP ID: "<<rows[i].c.id<<"\n"; }
    }
    std::cout<<"ID unik: "<<(idUnique?"YA":"TIDAK")<<"\n";

    // range/category/status checks
    int badRange=0,badCat=0,badStatus=0,badOrigin=0,badSeed=0;
    for(size_t i=0;i<rows.size();++i){ const Candidate& c=rows[i].c;
        if(c.konsentrasiA<0||c.konsentrasiA>500||c.konsentrasiB<0||c.konsentrasiB>300||c.durasiPaparanJam<0||c.durasiPaparanJam>24||c.indeksPaparanGabungan<0||c.indeksPaparanGabungan>100||c.kelompokRentan<0||c.kelompokRentan>1000) badRange++;
        if(!isValidLokasi(c.lokasiKategori)||!isValidRisiko(c.kategoriRisiko)) badCat++;
        if(!(c.status=="VALID"||c.status=="DATA_INCOMPLETE"||c.status=="INVALID")) badStatus++;
        if(c.dataOrigin!="SYNTHETIC") badOrigin++;
        if(c.seed!=42) badSeed++;
    }
    std::cout<<"Rentang invalid: "<<badRange<<"\nKategori invalid: "<<badCat<<"\nStatus invalid: "<<badStatus<<"\nOrigin!=SYNTHETIC: "<<badOrigin<<"\nSeed!=42: "<<badSeed<<"\n";
    std::cout<<"Status count: VALID="<<countBy(rows,"status","VALID")<<" DATA_INCOMPLETE="<<countBy(rows,"status","DATA_INCOMPLETE")<<" INVALID="<<countBy(rows,"status","INVALID")<<"\n";

    // stats
    std::vector<double> A,B,D,R,P;
    for(size_t i=0;i<rows.size();++i){ A.push_back(rows[i].c.konsentrasiA); B.push_back(rows[i].c.konsentrasiB); D.push_back(rows[i].c.durasiPaparanJam); R.push_back((double)rows[i].c.kelompokRentan); P.push_back(rows[i].c.indeksPaparanGabungan); }
    std::cout<<"\n== Statistik deskriptif (30 record) ==\n";
    printStats("Konsentrasi A (unit sintetis)",A);
    printStats("Konsentrasi B (unit sintetis)",B);
    printStats("Durasi paparan (jam)",D);
    printStats("Kelompok rentan (jumlah sintetis)",R);
    printStats("Indeks paparan gabungan (skor)",P);
    std::cout<<"  Frekuensi lokasi: jalan="<<countBy(rows,"lokasi","jalan")<<" industri="<<countBy(rows,"lokasi","industri")<<" permukiman="<<countBy(rows,"lokasi","permukiman")<<" taman="<<countBy(rows,"lokasi","taman")<<"\n";
    std::cout<<"  Frekuensi risiko: sangat rendah="<<countBy(rows,"risiko","sangat rendah")<<" rendah="<<countBy(rows,"risiko","rendah")<<" sedang="<<countBy(rows,"risiko","sedang")<<" tinggi="<<countBy(rows,"risiko","tinggi")<<" sangat tinggi="<<countBy(rows,"risiko","sangat tinggi")<<"\n";

    // derived consistency
    double minA=minv(A),maxA=maxv(A),minB=minv(B),maxB=maxv(B),minD=minv(D),maxD=maxv(D);
    double maxDiff=0; int badDerived=0;
    for(size_t i=0;i<rows.size();++i){ const Candidate& c=rows[i].c;
        double sA=m1_normUrgency(c.konsentrasiA,minA,maxA); double sB=m1_normUrgency(c.konsentrasiB,minB,maxB); double sDur=m1_normUrgency(c.durasiPaparanJam,minD,maxD);
        double exp = 0.5*((sA+sB)/2.0) + 0.5*sDur; double diff=std::fabs(exp-c.indeksPaparanGabungan); if(diff>maxDiff) maxDiff=diff; if(diff>0.02) badDerived++; }
    std::cout<<"\n== Konsistensi turunan ==\n";
    std::cout<<"  Indeks paparan gabungan: maxDiff="<<std::setprecision(6)<<maxDiff<<std::setprecision(2)<<" (toleransi pembulatan 0.02), record melampaui toleransi="<<badDerived<<"\n";
    std::cout<<"  Catatan: indeks adalah karakteristik data sintetis (formula generator), bukan pengukuran sensor/empiris.\n";

    // compute scores
    computeScores(rows);
    std::vector<double> M1,M2,S;
    for(size_t i=0;i<rows.size();++i) if(rows[i].c.status=="VALID"){ M1.push_back(rows[i].m1); M2.push_back(rows[i].m2); S.push_back(rows[i].s); }
    std::cout<<"\n== Ringkasan skor (VALID saja, baseline S=0.50*M1+0.50*M2) ==\n";
    printStats("M1",M1); printStats("M2",M2); printStats("S final",S);

    // normalization/max==min/div0/unit checks
    std::cout<<"\n== Pemeriksaan normalisasi/risiko numerik ==\n";
    std::cout<<"  max==min A? "<<((std::fabs(maxA-minA)<1e-12)?"YA (skor 50)":"TIDAK")<<"\n";
    std::cout<<"  max==min B? "<<((std::fabs(maxB-minB)<1e-12)?"YA (skor 50)":"TIDAK")<<"\n";
    std::cout<<"  max==min durasi? "<<((std::fabs(maxD-minD)<1e-12)?"YA (skor 50)":"TIDAK")<<"\n";
    std::cout<<"  max==min rentan? "<<((std::fabs(maxv(R)-minv(R))<1e-12)?"YA (skor 50)":"TIDAK")<<"\n";
    std::cout<<"  Pembagian nol: dijaga oleh guard max==min -> skor 50 (lihat m1_normUrgency/m2_normUrgency).\n";
    std::cout<<"  Ketidaksesuaian unit: A dan B unit sintetis BERBEDA; tidak dijumlahkan mentah, masing-masing dinormalisasi terpisah lalu dibobot.\n";

    // outlier simple IQR for A,B,D,R
    std::cout<<"  Outlier (IQR 1.5, indikasi sebaran sintetis):\n";
    auto outlierReport=[&](const std::string& name,std::vector<double> a){
        sortDoubles(a); size_t n=a.size(); double q1=a[n/4]; double q3=a[(3*n)/4]; double iqr=q3-q1; double lo=q1-1.5*iqr; double hi=q3+1.5*iqr; int cnt=0; for(size_t i=0;i<a.size();++i) if(a[i]<lo||a[i]>hi) cnt++;
        std::cout<<"    "<<name<<": Q1="<<q1<<" Q3="<<q3<<" IQR="<<iqr<<" batas=["<<lo<<","<<hi<<"] outlier="<<cnt<<"\n";
    };
    outlierReport("A",A); outlierReport("B",B); outlierReport("D",D); outlierReport("Rentan",R);

    // sensitivity WHAT-IF (baseline unchanged)
    std::cout<<"\n== Sensitivitas WHAT-IF (baseline TIDAK diubah) ==\n";
    std::vector<RankItem> base;
    for(size_t i=0;i<rows.size();++i) if(rows[i].c.status=="VALID"){ RankItem it; it.id=rows[i].c.id; it.m1=rows[i].m1; it.m2=rows[i].m2; it.s=rows[i].s; base.push_back(it);} 
    std::vector<RankItem> b0=base; sortRank(b0,0.50,0.50);
    std::cout<<"  Baseline (tetap): S=0.50*M1+0.50*M2\n";
    std::cout<<"  Top5 baseline: "; for(int i=0;i<5 && i<(int)b0.size();++i) std::cout<<b0[i].id<<"("<<std::fixed<<std::setprecision(2)<<b0[i].s<<") "; std::cout<<"\n";
    struct Sc { double w1; double w2; const char* name; };
    Sc scs[3]={{0.70,0.30,"WHAT-IF M1-dominan"},{0.30,0.70,"WHAT-IF M2-dominan"},{0.60,0.40,"WHAT-IF M1-sedikit-dominan"}};
    for(int si=0;si<3;++si){ std::vector<RankItem> srt=base; sortRank(srt,scs[si].w1,scs[si].w2);
        std::cout<<"  "<<scs[si].name<<" (S="<<scs[si].w1<<"*M1+"<<scs[si].w2<<"*M2): Top5 "; for(int i=0;i<5 && i<(int)srt.size();++i) std::cout<<srt[i].id<<"("<<std::fixed<<std::setprecision(2)<<srt[i].s<<") "; std::cout<<"\n";
        int changed=0; for(size_t i=0;i<b0.size();++i){ if(rankOf(srt,b0[i].id)!=rankOf(b0,b0[i].id)) changed++; }
        std::cout<<"    Jumlah record berubah peringkat vs baseline: "<<changed<<" dari "<<b0.size()<<"\n";
        // show notable movers among top baseline
        for(int i=0;i<5 && i<(int)b0.size();++i){ int id=b0[i].id; int rb=rankOf(b0,id); int rs=rankOf(srt,id); if(rb!=rs) std::cout<<"    ID "<<id<<": rank "<<rb<<" -> "<<rs<<"\n"; }
    }
    std::cout<<"  Interpretasi: perubahan peringkat adalah sensitivitas skenario WHAT-IF pada data sintetis; bukan bukti empiris/kausal.\n";

    bool pass = headerOk && rows.size()==30 && errors.empty() && idUnique && badRange==0 && badCat==0 && badStatus==0 && badOrigin==0 && badSeed==0 && badDerived==0;
    std::cout<<"\nHASIL VALIDASI: "<<(pass?"PASS":"FAIL")<<"\n";
    return pass?0:1;
}
