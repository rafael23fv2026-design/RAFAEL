#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "linked_list.h"
#include <string>
#include <vector>

struct RankingRow {
    Candidate data;
    double skorA = 0.0;
    double skorB = 0.0;
    double skorLokasi = 0.0;
    double skorDurasi = 0.0;
    double skorPaparan = 0.0;
    double skorRisiko = 0.0;
    double skorRentan = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double s = 0.0;
};

struct RankingSummary {
    int validCount = 0;
    int incompleteCount = 0;
    int invalidCount = 0;
    std::vector<RankingRow> rows;
};

// Linear Search manual
Node* linearSearchById(LinkedList& list, int id, int& visitedCount);
Node* linearSearchByNama(LinkedList& list, const std::string& nama, int& visitedCount);

// Scoring (sederhana, sesuai spesifikasi K14; normalisasi min-max antar VALID)
double skorUrgency(double x, double minv, double maxv);
double skorLokasi(const std::string& lokasi);
double skorRisiko(const std::string& risiko);
void calculateScores(RankingRow& row, double minA, double maxA, double minB, double maxB,
                     double minD, double maxD, double minR, double maxR);

// Ranking: build + Selection Sort manual (swap seluruh record)
RankingSummary buildRankingSummary(LinkedList& list);
std::vector<RankingRow> buildRanking(LinkedList& list);
void selectionSortRanking(std::vector<RankingRow>& arr, int& comparisons, int& swaps);
void showRanking(LinkedList& list); // call stack: showRanking -> buildRankingSummary -> calculateScores

// helper
bool isBetter(const RankingRow& a, const RankingRow& b); // tie-break
#endif
