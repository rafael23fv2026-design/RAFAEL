#ifndef M1_H
#define M1_H

#include <string>

struct M1Result {
    double skorA = 0.0;
    double skorB = 0.0;
    double skorLokasi = 0.0;
    double m1 = 0.0;
    bool valid = false;
    std::string alasan;
};

// Konversi indikator M1 (terpisah, mudah diuji)
double m1_normUrgency(double x, double minv, double maxv); // URGENCY = BENEFIT-like
bool m1_scoreLokasi(const std::string& lokasi, double& outScore); // mapping eksplisit

// Hitung M1. Hanya bermakna untuk record VALID (kategori/range sudah divalidasi).
M1Result calculateM1(double konsentrasiA, double konsentrasiB, const std::string& lokasi,
                     double minA, double maxA, double minB, double maxB);
#endif
