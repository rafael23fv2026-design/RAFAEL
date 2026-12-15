#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Record {
    int id;
    std::string namaLokasi;
    double konsentrasiA;
    double konsentrasiB;
    std::string lokasiKategori;
    double durasiPaparanJam;
    double indeksPaparanGabungan;
    std::string kategoriRisiko;
    int kelompokRentan;
    std::string status;
    std::string dataOrigin;
    int seed;
};

static double clamp(double v, double lo, double hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static std::string lokasiByIndex(int idx) {
    static const std::vector<std::string> pool = {
        "industri","industri","industri","industri","industri","industri","industri","industri",
        "jalan","jalan","jalan","jalan","jalan","jalan","jalan","jalan",
        "permukiman","permukiman","permukiman","permukiman","permukiman","permukiman","permukiman","permukiman",
        "taman","taman","taman","taman","taman","taman"
    };
    return pool[static_cast<size_t>(idx)];
}

static std::string namaFor(const std::string& lokasi, int urutPerKategori) {
    return "Titik-" + lokasi + "-" + std::to_string(urutPerKategori);
}

static std::string risikoFromScore(double score, std::mt19937 &rng) {
    std::uniform_real_distribution<double> noise(-7.0, 7.0);
    double s = score + noise(rng);
    if (s < 15.0) return "sangat rendah";
    if (s < 35.0) return "rendah";
    if (s < 55.0) return "sedang";
    if (s < 75.0) return "tinggi";
    return "sangat tinggi";
}

int main() {
    const int N = 30;
    const int SEED = 42;
    std::mt19937 rng(SEED);

    std::vector<Record> recs;
    recs.reserve(N);

    int cInd = 0, cJalan = 0, cPerm = 0, cTaman = 0;

    std::normal_distribution<double> aInd(320.0, 60.0);
    std::normal_distribution<double> aJalan(260.0, 55.0);
    std::normal_distribution<double> aPerm(150.0, 45.0);
    std::normal_distribution<double> aTaman(70.0, 30.0);

    std::normal_distribution<double> bInd(180.0, 35.0);
    std::normal_distribution<double> bJalan(150.0, 35.0);
    std::normal_distribution<double> bPerm(90.0, 25.0);
    std::normal_distribution<double> bTaman(45.0, 18.0);

    std::normal_distribution<double> dInd(14.0, 4.0);
    std::normal_distribution<double> dJalan(10.0, 3.5);
    std::normal_distribution<double> dPerm(8.0, 3.0);
    std::normal_distribution<double> dTaman(4.0, 2.0);

    std::normal_distribution<double> rInd(180.0, 90.0);
    std::normal_distribution<double> rJalan(260.0, 120.0);
    std::normal_distribution<double> rPerm(420.0, 150.0);
    std::normal_distribution<double> rTaman(120.0, 70.0);

    std::normal_distribution<double> bFromA(0.0, 15.0);
    std::uniform_real_distribution<double> jitter(-5.0, 5.0);

    for (int i = 0; i < N; ++i) {
        Record r;
        r.id = i + 1;
        r.lokasiKategori = lokasiByIndex(i);
        r.dataOrigin = "SYNTHETIC";
        r.seed = SEED;
        r.status = "VALID";

        int urut = 0;
        if (r.lokasiKategori == "industri") urut = ++cInd;
        else if (r.lokasiKategori == "jalan") urut = ++cJalan;
        else if (r.lokasiKategori == "permukiman") urut = ++cPerm;
        else urut = ++cTaman;
        r.namaLokasi = namaFor(r.lokasiKategori, urut);

        double a = 0, b = 0, d = 0, rent = 0;
        if (r.lokasiKategori == "industri") {
            a = aInd(rng); b = bInd(rng) + 0.25 * (a - 320.0) + bFromA(rng); d = dInd(rng); rent = rInd(rng);
        } else if (r.lokasiKategori == "jalan") {
            a = aJalan(rng); b = bJalan(rng) + 0.20 * (a - 260.0) + bFromA(rng); d = dJalan(rng); rent = rJalan(rng);
        } else if (r.lokasiKategori == "permukiman") {
            a = aPerm(rng); b = bPerm(rng) + 0.15 * (a - 150.0) + bFromA(rng); d = dPerm(rng); rent = rPerm(rng);
        } else {
            a = aTaman(rng); b = bTaman(rng) + 0.10 * (a - 70.0) + bFromA(rng); d = dTaman(rng); rent = rTaman(rng);
        }

        r.konsentrasiA = std::round(clamp(a + jitter(rng), 0.0, 500.0) * 100.0) / 100.0;
        r.konsentrasiB = std::round(clamp(b + jitter(rng), 0.0, 300.0) * 100.0) / 100.0;
        r.durasiPaparanJam = std::round(clamp(d + jitter(rng) * 0.2, 0.0, 24.0) * 100.0) / 100.0;
        r.kelompokRentan = static_cast<int>(std::round(clamp(rent, 0.0, 1000.0)));

        recs.push_back(r);
    }

    recs[10].lokasiKategori = "jalan"; recs[10].namaLokasi = "Titik-jalan-9";
    recs[10].konsentrasiA = 250.00; recs[10].konsentrasiB = 140.00; recs[10].durasiPaparanJam = 10.00;
    recs[10].kelompokRentan = 300;
    recs[11].lokasiKategori = "jalan"; recs[11].namaLokasi = "Titik-jalan-10";
    recs[11].konsentrasiA = 250.00; recs[11].konsentrasiB = 140.00; recs[11].durasiPaparanJam = 10.00;
    recs[11].kelompokRentan = 300;
    recs[24].konsentrasiA = 0.00; recs[24].konsentrasiB = 0.00; recs[24].durasiPaparanJam = 0.00; recs[24].kelompokRentan = 0;
    recs[24].lokasiKategori = "taman"; recs[24].namaLokasi = "Titik-taman-5";
    recs[0].konsentrasiA = 500.00; recs[0].konsentrasiB = 300.00; recs[0].durasiPaparanJam = 24.00; recs[0].kelompokRentan = 1000;
    recs[0].lokasiKategori = "industri"; recs[0].namaLokasi = "Titik-industri-1";

    double minA = recs[0].konsentrasiA, maxA = recs[0].konsentrasiA;
    double minB = recs[0].konsentrasiB, maxB = recs[0].konsentrasiB;
    double minD = recs[0].durasiPaparanJam, maxD = recs[0].durasiPaparanJam;
    for (const auto &r : recs) {
        if (r.konsentrasiA < minA) minA = r.konsentrasiA;
        if (r.konsentrasiA > maxA) maxA = r.konsentrasiA;
        if (r.konsentrasiB < minB) minB = r.konsentrasiB;
        if (r.konsentrasiB > maxB) maxB = r.konsentrasiB;
        if (r.durasiPaparanJam < minD) minD = r.durasiPaparanJam;
        if (r.durasiPaparanJam > maxD) maxD = r.durasiPaparanJam;
    }
    auto norm = [](double x, double minv, double maxv) -> double {
        if (std::fabs(maxv - minv) < 1e-12) return 50.0;
        return 100.0 * (x - minv) / (maxv - minv);
    };
    for (auto &r : recs) {
        double skorA = norm(r.konsentrasiA, minA, maxA);
        double skorB = norm(r.konsentrasiB, minB, maxB);
        double skorD = norm(r.durasiPaparanJam, minD, maxD);
        r.indeksPaparanGabungan = 0.5 * ((skorA + skorB) / 2.0) + 0.5 * skorD;
        r.kategoriRisiko = risikoFromScore(r.indeksPaparanGabungan, rng);
    }

    recs[11].kategoriRisiko = recs[10].kategoriRisiko;
    recs[24].kategoriRisiko = "sangat rendah";
    recs[0].kategoriRisiko = "sangat tinggi";

    if (recs.size() != 30) {
        std::cerr << "ERROR: jumlah record bukan 30\n";
        return 1;
    }
    for (size_t i = 0; i < recs.size(); ++i) {
        for (size_t j = i + 1; j < recs.size(); ++j) {
            if (recs[i].id == recs[j].id) {
                std::cerr << "ERROR: duplikasi ID\n";
                return 1;
            }
        }
        const auto &r = recs[i];
        if (r.konsentrasiA < 0 || r.konsentrasiA > 500 || r.konsentrasiB < 0 || r.konsentrasiB > 300 ||
            r.durasiPaparanJam < 0 || r.durasiPaparanJam > 24 || r.kelompokRentan < 0 || r.kelompokRentan > 1000) {
            std::cerr << "ERROR: nilai di luar rentang pada ID " << r.id << "\n";
            return 1;
        }
        if (r.status != "VALID") {
            std::cerr << "ERROR: status bukan VALID pada dataset utama\n";
            return 1;
        }
    }

    std::ofstream out("data/dataset_synthetic.csv");
    if (!out) {
        std::cerr << "ERROR: tidak bisa menulis data/dataset_synthetic.csv\n";
        return 1;
    }
    out << "id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,indeks_paparan_gabungan,kategori_risiko,kelompok_rentan,status,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    for (const auto &r : recs) {
        out << r.id << ','
            << r.namaLokasi << ','
            << r.konsentrasiA << ','
            << r.konsentrasiB << ','
            << r.lokasiKategori << ','
            << r.durasiPaparanJam << ','
            << r.indeksPaparanGabungan << ','
            << r.kategoriRisiko << ','
            << r.kelompokRentan << ','
            << r.status << ','
            << r.dataOrigin << ','
            << r.seed << '\n';
    }
    out.close();

    std::cout << "OK: generated " << recs.size() << " records to data/dataset_synthetic.csv (seed=" << SEED << ")\n";
    return 0;
}
