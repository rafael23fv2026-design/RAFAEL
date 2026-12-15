#ifndef M2_H
#define M2_H

#include <string>

struct M2Result {
    double skorDurasi = 0.0;
    double skorPaparan = 0.0;
    double skorRisiko = 0.0;
    double skorRentan = 0.0;
    double m2 = 0.0;
    bool valid = false;
    std::string alasan;
};

// Fungsi konversi terpisah untuk M2
double m2_normUrgency(double x, double minv, double maxv);
bool m2_scoreRisiko(const std::string& kategori, double& outScore);

// skorPaparan = 0.5 * rata-rata(skorA, skorB) + 0.5 * skorDurasi
double m2_skorPaparan(double skorA, double skorB, double skorDurasi);

// Hitung M2. skorA/skorB berasal dari M1 (sumber yang tepat), bukan data mentah A/B.
M2Result calculateM2(double skorA, double skorB, double durasiJam,
                     const std::string& kategoriRisiko, double kelompokRentan,
                     double minD, double maxD, double minR, double maxR);
#endif
