#include "m1.h"
#include <cmath>

double m1_normUrgency(double x, double minv, double maxv) {
    if (std::fabs(maxv - minv) < 1e-12) return 50.0;
    return 100.0 * (x - minv) / (maxv - minv);
}

bool m1_scoreLokasi(const std::string& lokasi, double& outScore) {
    if (lokasi == "jalan") { outScore = 75.0; return true; }
    if (lokasi == "industri") { outScore = 100.0; return true; }
    if (lokasi == "permukiman") { outScore = 60.0; return true; }
    if (lokasi == "taman") { outScore = 25.0; return true; }
    return false;
}

M1Result calculateM1(double konsentrasiA, double konsentrasiB, const std::string& lokasi,
                     double minA, double maxA, double minB, double maxB) {
    M1Result r;
    r.skorA = m1_normUrgency(konsentrasiA, minA, maxA);
    r.skorB = m1_normUrgency(konsentrasiB, minB, maxB);
    double sLok = 0.0;
    if (!m1_scoreLokasi(lokasi, sLok)) {
        r.valid = false;
        r.alasan = "kategori lokasi tidak dikenal";
        r.skorLokasi = 0.0;
        r.m1 = 0.0;
        return r;
    }
    r.skorLokasi = sLok;
    // Bobot M1: A=50%, B=30%, Lokasi=20% (total 100%)
    r.m1 = 0.50 * r.skorA + 0.30 * r.skorB + 0.20 * r.skorLokasi;
    r.valid = true;
    r.alasan = "ok";
    return r;
}
