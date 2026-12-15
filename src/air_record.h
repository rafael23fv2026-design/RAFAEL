#ifndef AIR_RECORD_H
#define AIR_RECORD_H

#include <string>

struct Candidate {
    int id = 0;
    std::string namaLokasi;
    double konsentrasiA = 0.0;
    double konsentrasiB = 0.0;
    std::string lokasiKategori;
    double durasiPaparanJam = 0.0;
    double indeksPaparanGabungan = 0.0;
    std::string kategoriRisiko;
    int kelompokRentan = 0;
    std::string status;
    std::string dataOrigin;
    int seed = 0;
    std::string alasanStatus;
};

std::string trimCopy(const std::string& s);
std::string csvEscapeField(const std::string& s);
bool parseIntField(const std::string& s, int& out);
bool parseDoubleField(const std::string& s, double& out);
bool isValidLokasi(const std::string& s);
bool isValidRisiko(const std::string& s);
std::string evaluateStatus(const Candidate& c, bool missingField, bool parseError, bool rangeError, bool categoryError);
bool parseCsvRecordLine(const std::string& line, int lineNo, Candidate& out, std::string& err);
void printCandidateHeader();
void printCandidateRow(const Candidate& c);
#endif
