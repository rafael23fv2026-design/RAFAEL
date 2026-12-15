#include "air_record.h"

#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

std::string trimCopy(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) start++;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) end--;
    return s.substr(start, end - start);
}

bool parseIntField(const std::string& s, int& out) {
    std::string t = trimCopy(s);
    if (t.empty()) return false;
    char* endPtr = nullptr;
    long val = std::strtol(t.c_str(), &endPtr, 10);
    if (endPtr == t.c_str() || *endPtr != '\0') return false;
    out = static_cast<int>(val);
    return true;
}

bool parseDoubleField(const std::string& s, double& out) {
    std::string t = trimCopy(s);
    if (t.empty()) return false;
    char* endPtr = nullptr;
    double val = std::strtod(t.c_str(), &endPtr);
    if (endPtr == t.c_str() || *endPtr != '\0') return false;
    out = val;
    return true;
}

bool isValidLokasi(const std::string& s) {
    return s == "jalan" || s == "industri" || s == "permukiman" || s == "taman";
}

bool isValidRisiko(const std::string& s) {
    return s == "sangat rendah" || s == "rendah" || s == "sedang" || s == "tinggi" || s == "sangat tinggi";
}

std::string evaluateStatus(const Candidate& c, bool missingField, bool parseError, bool rangeError, bool categoryError) {
    (void)c;
    if (missingField) return "DATA_INCOMPLETE";
    if (parseError || rangeError || categoryError) return "INVALID";
    return "VALID";
}

std::string csvEscapeField(const std::string& s) {
    bool needQuote = false;
    for (size_t i = 0; i < s.size(); ++i) {
        char ch = s[i];
        if (ch == ',' || ch == '"' || ch == '\n' || ch == '\r') {
            needQuote = true;
            break;
        }
    }
    if (!needQuote) return s;
    std::string out;
    out.reserve(s.size() + 2);
    out += '"';
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '"') out += '"';
        out += s[i];
    }
    out += '"';
    return out;
}

static bool splitCsv(const std::string& line, std::vector<std::string>& cols, std::vector<bool>& quoted) {
    cols.clear();
    quoted.clear();
    std::string cur;
    bool inQuotes = false;
    bool fieldQuoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                cur += '"';
                ++i;
            } else {
                inQuotes = !inQuotes;
                fieldQuoted = true;
            }
        } else if (ch == ',' && !inQuotes) {
            cols.push_back(cur);
            quoted.push_back(fieldQuoted);
            cur.clear();
            fieldQuoted = false;
        } else {
            cur += ch;
        }
    }
    if (inQuotes) return false;
    cols.push_back(cur);
    quoted.push_back(fieldQuoted);
    return true;
}

bool parseCsvRecordLine(const std::string& line, int lineNo, Candidate& out, std::string& err) {
    std::vector<std::string> cols;
    std::vector<bool> quoted;
    if (!splitCsv(line, cols, quoted)) {
        std::ostringstream oss;
        oss << "Baris " << lineNo << ": tanda kutip CSV tidak seimbang";
        err = oss.str();
        return false;
    }
    // Expected 12 columns:
    // id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,
    // indeks_paparan_gabungan,kategori_risiko,kelompok_rentan,status,data_origin,seed
    if (cols.size() != 12) {
        std::ostringstream oss;
        oss << "Baris " << lineNo << ": jumlah kolom tidak valid (" << cols.size() << ")";
        err = oss.str();
        return false;
    }
    for (size_t i = 0; i < cols.size(); ++i) {
        if (!quoted[i]) cols[i] = trimCopy(cols[i]);
    }

    Candidate c;
    bool missingField = false;
    bool parseError = false;
    bool rangeError = false;
    bool categoryError = false;

    // detect missing required fields (empty)
    // required: id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,kategori_risiko,kelompok_rentan
    const int requiredIdx[] = {0,1,2,3,4,5,7,8};
    for (int idx : requiredIdx) {
        if (cols[static_cast<size_t>(idx)].empty()) missingField = true;
    }

    if (!parseIntField(cols[0], c.id)) {
        if (cols[0].empty()) missingField = true; else parseError = true;
    }
    c.namaLokasi = cols[1];
    if (!parseDoubleField(cols[2], c.konsentrasiA)) {
        if (cols[2].empty()) missingField = true; else parseError = true;
    }
    if (!parseDoubleField(cols[3], c.konsentrasiB)) {
        if (cols[3].empty()) missingField = true; else parseError = true;
    }
    c.lokasiKategori = cols[4];
    if (!parseDoubleField(cols[5], c.durasiPaparanJam)) {
        if (cols[5].empty()) missingField = true; else parseError = true;
    }
    if (!cols[6].empty()) {
        if (!parseDoubleField(cols[6], c.indeksPaparanGabungan)) parseError = true;
    } else {
        // indeksPaparanGabungan is derived; empty treated as missing for strictness
        missingField = true;
    }
    c.kategoriRisiko = cols[7];
    if (!parseIntField(cols[8], c.kelompokRentan)) {
        if (cols[8].empty()) missingField = true; else parseError = true;
    }
    c.status = cols[9].empty() ? "" : cols[9];
    c.dataOrigin = cols[10];
    if (!cols[11].empty()) {
        if (!parseIntField(cols[11], c.seed)) parseError = true;
    } else {
        missingField = true;
    }

    // range validation
    if (!parseError) {
        if (c.id <= 0) rangeError = true;
        if (c.konsentrasiA < 0.0 || c.konsentrasiA > 500.0) rangeError = true;
        if (c.konsentrasiB < 0.0 || c.konsentrasiB > 300.0) rangeError = true;
        if (c.durasiPaparanJam < 0.0 || c.durasiPaparanJam > 24.0) rangeError = true;
        if (c.indeksPaparanGabungan < 0.0 || c.indeksPaparanGabungan > 100.0) rangeError = true;
        if (c.kelompokRentan < 0 || c.kelompokRentan > 1000) rangeError = true;
    }
    // category validation
    if (!c.lokasiKategori.empty() && !isValidLokasi(c.lokasiKategori)) categoryError = true;
    if (!c.kategoriRisiko.empty() && !isValidRisiko(c.kategoriRisiko)) categoryError = true;
    if (c.dataOrigin.empty()) missingField = true;

    // parse failure for numeric fields means the line is not trustworthy as a record
    if (parseError) {
        std::ostringstream oss;
        oss << "Baris " << lineNo << ": gagal parse field numerik/format";
        err = oss.str();
        return false;
    }
    // ID must be parsed successfully (critical key)
    if (cols[0].empty() || c.id <= 0) {
        std::ostringstream oss;
        oss << "Baris " << lineNo << ": ID tidak valid";
        err = oss.str();
        return false;
    }

    c.status = evaluateStatus(c, missingField, parseError, rangeError, categoryError);
    if (c.status == "DATA_INCOMPLETE") c.alasanStatus = "field wajib kosong/tidak diketahui";
    else if (c.status == "INVALID") c.alasanStatus = "nilai di luar rentang/kategori tidak dikenal";
    else c.alasanStatus = "ok";

    out = c;
    return true;
}

void printCandidateHeader() {
    std::cout << std::left << std::setw(5) << "ID"
              << std::setw(20) << "NamaLokasi"
              << std::setw(10) << "A"
              << std::setw(10) << "B"
              << std::setw(13) << "Lokasi"
              << std::setw(8) << "Durasi"
              << std::setw(8) << "Rentan"
              << std::setw(15) << "Risiko"
              << std::setw(16) << "Status" << "\n";
}

void printCandidateRow(const Candidate& c) {
    std::cout << std::left << std::setw(5) << c.id
              << std::setw(20) << c.namaLokasi
              << std::setw(10) << std::fixed << std::setprecision(2) << c.konsentrasiA
              << std::setw(10) << c.konsentrasiB
              << std::setw(13) << c.lokasiKategori
              << std::setw(8) << c.durasiPaparanJam
              << std::setw(8) << c.kelompokRentan
              << std::setw(15) << c.kategoriRisiko
              << std::setw(16) << c.status << "\n";
}
