#include "m2.h"
#include <cmath>

double m2_normUrgency(double x, double minv, double maxv) {
    if (std::fabs(maxv - minv) < 1e-12) return 50.0;
    return 100.0 * (x - minv) / (maxv - minv);
}

bool m2_scoreRisiko(const std::string& kategori, double& outScore) {
    if (kategori == "sangat rendah") { outScore = 0.0; return true; }
    if (kategori == "rendah") { outScore = 25.0; return true; }
    if (kategori == "sedang") { outScore = 50.0; return true; }
    if (kategori == "tinggi") { outScore = 75.0; return true; }
    if (kategori == "sangat tinggi") { outScore = 100.0; return true; }
    return false;
}

double m2_skorPaparan(double skorA, double skorB, double skorDurasi) {
    return 0.5 * ((skorA + skorB) / 2.0) + 0.5 * skorDurasi;
}

M2Result calculateM2(double skorA, double skorB, double durasiJam,
                     const std::string& kategoriRisiko, double kelompokRentan,
                     double minD, double maxD, double minR, double maxR) {
    M2Result r;
    double sRis = 0.0;
    if (!m2_scoreRisiko(kategoriRisiko, sRis)) {
        r.valid = false;
        r.alasan = "kategori risiko kosong/tidak dikenal";
        return r;
    }
    if (std::isnan(durasiJam) || std::isnan(kelompokRentan)) {
        r.valid = false;
        r.alasan = "indikator wajib kosong/tidak valid";
        return r;
    }
    r.skorDurasi = m2_normUrgency(durasiJam, minD, maxD);
    r.skorPaparan = m2_skorPaparan(skorA, skorB, r.skorDurasi);
    r.skorRisiko = sRis;
    r.skorRentan = m2_normUrgency(kelompokRentan, minR, maxR);
    // M2: paparan=40%, risiko=35%, rentan=25% (total 100%)
    r.m2 = 0.40 * r.skorPaparan + 0.35 * r.skorRisiko + 0.25 * r.skorRentan;
    r.valid = true;
    r.alasan = "ok";
    return r;
}
