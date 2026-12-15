#include "algorithms.h"
#include "m1.h"
#include "m2.h"

#include <cmath>
#include <iomanip>
#include <iostream>

Node* linearSearchById(LinkedList& list, int id, int& visitedCount) {
    visitedCount = 0;
    Node* cur = list.getHead();
    while (cur != nullptr) {
        visitedCount++;
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

Node* linearSearchByNama(LinkedList& list, const std::string& nama, int& visitedCount) {
    visitedCount = 0;
    Node* cur = list.getHead();
    while (cur != nullptr) {
        visitedCount++;
        if (cur->data.namaLokasi == nama) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

double skorUrgency(double x, double minv, double maxv) {
    if (std::fabs(maxv - minv) < 1e-12) return 50.0;
    return 100.0 * (x - minv) / (maxv - minv);
}

double skorLokasi(const std::string& lokasi) {
    if (lokasi == "industri") return 100.0;
    if (lokasi == "jalan") return 75.0;
    if (lokasi == "permukiman") return 60.0;
    if (lokasi == "taman") return 25.0;
    return 0.0;
}

double skorRisiko(const std::string& risiko) {
    if (risiko == "sangat rendah") return 0.0;
    if (risiko == "rendah") return 25.0;
    if (risiko == "sedang") return 50.0;
    if (risiko == "tinggi") return 75.0;
    if (risiko == "sangat tinggi") return 100.0;
    return 0.0;
}

void calculateScores(RankingRow& row, double minA, double maxA, double minB, double maxB,
                     double minD, double maxD, double minR, double maxR) {
    M1Result m1r = calculateM1(row.data.konsentrasiA, row.data.konsentrasiB, row.data.lokasiKategori,
                               minA, maxA, minB, maxB);
    M2Result m2r = calculateM2(m1r.skorA, m1r.skorB, row.data.durasiPaparanJam,
                               row.data.kategoriRisiko, static_cast<double>(row.data.kelompokRentan),
                               minD, maxD, minR, maxR);

    row.skorA = m1r.skorA;
    row.skorB = m1r.skorB;
    row.skorLokasi = m1r.skorLokasi;
    row.skorDurasi = m2r.skorDurasi;
    row.skorPaparan = m2r.skorPaparan;
    row.skorRisiko = m2r.skorRisiko;
    row.skorRentan = m2r.skorRentan;
    row.m1 = m1r.m1;
    row.m2 = m2r.m2;
    row.s  = 0.50 * row.m1 + 0.50 * row.m2; // formula final K14
}

bool isBetter(const RankingRow& a, const RankingRow& b) {
    // tie-break: S desc, M1 desc, ID asc (sesuai spesifikasi tahap 5)
    if (a.s > b.s) return true;
    if (a.s < b.s) return false;
    if (a.m1 > b.m1) return true;
    if (a.m1 < b.m1) return false;
    return a.data.id < b.data.id;
}

RankingSummary buildRankingSummary(LinkedList& list) {
    std::cout << "[CALL] buildRankingSummary() masuk\n";
    RankingSummary summary;
    std::vector<RankingRow>& rows = summary.rows;
    Node* cur = list.getHead();
    while (cur != nullptr) {
        if (cur->data.status == "VALID") {
            RankingRow r;
            r.data = cur->data;
            rows.push_back(r);
            summary.validCount++;
        } else if (cur->data.status == "DATA_INCOMPLETE") {
            summary.incompleteCount++;
        } else if (cur->data.status == "INVALID") {
            summary.invalidCount++;
        }
        cur = cur->next;
    }
    if (rows.empty()) {
        std::cout << "[CALL] buildRankingSummary() keluar (tidak ada VALID)\n";
        return summary;
    }
    // min/max from VALID
    double minA = rows[0].data.konsentrasiA, maxA = rows[0].data.konsentrasiA;
    double minB = rows[0].data.konsentrasiB, maxB = rows[0].data.konsentrasiB;
    double minD = rows[0].data.durasiPaparanJam, maxD = rows[0].data.durasiPaparanJam;
    double minR = rows[0].data.kelompokRentan, maxR = rows[0].data.kelompokRentan;
    for (size_t i = 1; i < rows.size(); ++i) {
        const Candidate& c = rows[i].data;
        if (c.konsentrasiA < minA) minA = c.konsentrasiA;
        if (c.konsentrasiA > maxA) maxA = c.konsentrasiA;
        if (c.konsentrasiB < minB) minB = c.konsentrasiB;
        if (c.konsentrasiB > maxB) maxB = c.konsentrasiB;
        if (c.durasiPaparanJam < minD) minD = c.durasiPaparanJam;
        if (c.durasiPaparanJam > maxD) maxD = c.durasiPaparanJam;
        if (c.kelompokRentan < minR) minR = c.kelompokRentan;
        if (c.kelompokRentan > maxR) maxR = c.kelompokRentan;
    }
    for (size_t i = 0; i < rows.size(); ++i) {
        std::cout << "[CALL] calculateScores() untuk ID " << rows[i].data.id << "\n";
        calculateScores(rows[i], minA, maxA, minB, maxB, minD, maxD, minR, maxR);
        std::cout << "[RET ] calculateScores() ID " << rows[i].data.id << "\n";
    }
    std::cout << "[CALL] buildRankingSummary() keluar\n";
    return summary;
}

std::vector<RankingRow> buildRanking(LinkedList& list) {
    return buildRankingSummary(list).rows;
}

void selectionSortRanking(std::vector<RankingRow>& arr, int& comparisons, int& swaps) {
    std::cout << "[CALL] selectionSortRanking() masuk, n=" << arr.size() << "\n";
    comparisons = 0;
    swaps = 0;
    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j) {
            comparisons++;
            if (isBetter(arr[static_cast<size_t>(j)], arr[static_cast<size_t>(best)])) {
                best = j;
            }
        }
        if (best != i) {
            RankingRow tmp = arr[static_cast<size_t>(i)]; // swap seluruh record
            arr[static_cast<size_t>(i)] = arr[static_cast<size_t>(best)];
            arr[static_cast<size_t>(best)] = tmp;
            swaps++;
        }
    }
    std::cout << "[RET ] selectionSortRanking() comparisons=" << comparisons << " swaps=" << swaps << "\n";
}

void showRanking(LinkedList& list) {
    std::cout << "[CALL] showRanking() masuk\n";
    RankingSummary summary = buildRankingSummary(list);
    std::vector<RankingRow>& rows = summary.rows;
    std::cout << "Ringkasan: VALID=" << summary.validCount
              << ", DATA_INCOMPLETE=" << summary.incompleteCount
              << ", INVALID=" << summary.invalidCount << "\n";
    if (summary.incompleteCount > 0 || summary.invalidCount > 0) {
        std::cout << "Catatan: record DATA_INCOMPLETE/INVALID tidak dihitung/diranking (bukan skor 0).\n";
        Node* cur = list.getHead();
        while (cur != nullptr) {
            if (cur->data.status != "VALID") {
                std::cout << "  Dikeluarkan ID " << cur->data.id << " (" << cur->data.status
                          << "): " << cur->data.alasanStatus << "\n";
            }
            cur = cur->next;
        }
    }
    if (rows.empty()) {
        std::cout << "Tidak ada record VALID untuk diranking.\n";
        std::cout << "[RET ] showRanking() keluar\n";
        return;
    }
    int comparisons = 0, swaps = 0;
    selectionSortRanking(rows, comparisons, swaps);

    std::cout << "\n=== RANKING K14 (S = 0.50*M1 + 0.50*M2) ===\n";
    std::cout << std::left << std::setw(5) << "Rank" << std::setw(6) << "ID"
              << std::setw(20) << "NamaLokasi" << std::setw(9) << "skorA"
              << std::setw(9) << "skorB" << std::setw(9) << "Lokasi"
              << std::setw(9) << "Durasi" << std::setw(9) << "Paparan"
              << std::setw(9) << "Risiko" << std::setw(9) << "Rentan"
              << std::setw(9) << "M1" << std::setw(9) << "M2" << std::setw(9) << "S" << "\n";
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < rows.size(); ++i) {
        const RankingRow& r = rows[i];
        std::cout << std::left << std::setw(5) << (i + 1)
                  << std::setw(6) << r.data.id
                  << std::setw(20) << r.data.namaLokasi
                  << std::setw(9) << r.skorA
                  << std::setw(9) << r.skorB
                  << std::setw(9) << r.skorLokasi
                  << std::setw(9) << r.skorDurasi
                  << std::setw(9) << r.skorPaparan
                  << std::setw(9) << r.skorRisiko
                  << std::setw(9) << r.skorRentan
                  << std::setw(9) << r.m1
                  << std::setw(9) << r.m2
                  << std::setw(9) << r.s << "\n";
    }
    std::cout << "Comparisons: " << comparisons << ", Swaps: " << swaps << "\n";
    std::cout << "[RET ] showRanking() keluar\n";
}
