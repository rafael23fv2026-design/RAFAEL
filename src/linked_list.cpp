#include "linked_list.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

LinkedList::LinkedList() : head(nullptr), size(0) {}

LinkedList::~LinkedList() {
    clear();
}

Node* LinkedList::getHead() const {
    return head;
}

int LinkedList::count() const {
    return size;
}

bool LinkedList::isEmpty() const {
    return head == nullptr;
}

bool LinkedList::insertBack(const Candidate& c, std::string& err) {
    if (findById(c.id) != nullptr) {
        std::ostringstream oss;
        oss << "ID duplikat: " << c.id;
        err = oss.str();
        return false;
    }
    Node* node = new Node(c);
    if (head == nullptr) {
        head = node;
        size++;
        return true;
    }
    Node* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = node;
    size++;
    return true;
}

bool LinkedList::insertFront(const Candidate& c, std::string& err) {
    if (findById(c.id) != nullptr) {
        std::ostringstream oss;
        oss << "ID duplikat: " << c.id;
        err = oss.str();
        return false;
    }
    Node* node = new Node(c);
    node->next = head;
    head = node;
    size++;
    return true;
}

Node* LinkedList::findById(int id) const {
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}

bool LinkedList::updateById(int id, const Candidate& updated, std::string& err) {
    Node* node = findById(id);
    if (node == nullptr) {
        std::ostringstream oss;
        oss << "ID tidak ditemukan: " << id;
        err = oss.str();
        return false;
    }
    // keep ID consistent
    Candidate c = updated;
    c.id = id;
    node->data = c;
    return true;
}

bool LinkedList::deleteById(int id, Candidate& deletedOut, std::string& err) {
    if (head == nullptr) {
        err = "List kosong";
        return false;
    }
    Node* cur = head;
    Node* prev = nullptr;
    while (cur != nullptr && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) {
        std::ostringstream oss;
        oss << "ID tidak ditemukan: " << id;
        err = oss.str();
        return false;
    }
    deletedOut = cur->data;
    if (prev == nullptr) {
        // delete head
        head = cur->next;
    } else {
        prev->next = cur->next;
    }
    cur->next = nullptr;
    delete cur;
    size--;
    return true;
}

void LinkedList::display() const {
    if (head == nullptr) {
        std::cout << "(list kosong)\n";
        return;
    }
    printCandidateHeader();
    Node* cur = head;
    while (cur != nullptr) {
        printCandidateRow(cur->data);
        cur = cur->next;
    }
    std::cout << "Total node: " << size << "\n";
}

void LinkedList::displayWithAddresses() const {
    if (head == nullptr) {
        std::cout << "(list kosong)\n";
        return;
    }
    Node* cur = head;
    while (cur != nullptr) {
        std::cout << "node@" << cur << " id=" << cur->data.id
                  << " next=" << cur->next << "\n";
        cur = cur->next;
    }
}

void LinkedList::clear() {
    Node* cur = head;
    while (cur != nullptr) {
        Node* nextNode = cur->next;
        cur->next = nullptr;
        delete cur;
        cur = nextNode;
    }
    head = nullptr;
    size = 0;
}

static int readCsvToTemp(const std::string& path, LinkedList& temp, std::string& errMsg) {
    std::ifstream in(path);
    if (!in) {
        errMsg = "Gagal membuka file: " + path;
        return -1;
    }
    std::string line;
    int lineNo = 0;
    int loaded = 0;
    bool headerChecked = false;
    while (std::getline(in, line)) {
        lineNo++;
        if (line.empty() || line == "\r") continue;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!headerChecked) {
            headerChecked = true;
            if (line.find("id,") == 0) continue;
        }
        Candidate c;
        std::string parseErr;
        if (!parseCsvRecordLine(line, lineNo, c, parseErr)) {
            errMsg = parseErr;
            return -1;
        }
        std::string insertErr;
        if (!temp.insertBack(c, insertErr)) {
            std::ostringstream oss;
            oss << "Baris " << lineNo << ": " << insertErr;
            errMsg = oss.str();
            return -1;
        }
        loaded++;
    }
    if (in.bad()) {
        errMsg = "Gagal membaca file: " + path;
        return -1;
    }
    if (!headerChecked) {
        errMsg = "File kosong: " + path;
        return -1;
    }
    if (loaded == 0) {
        errMsg = "File tidak memiliki record data: " + path;
        return -1;
    }
    return loaded;
}

bool saveListToCsv(const LinkedList& list, const std::string& path, std::string& errMsg) {
    std::ofstream out(path.c_str());
    if (!out) {
        errMsg = "Gagal membuka file untuk menulis: " + path;
        return false;
    }
    out << "id,nama_lokasi,konsentrasi_a,konsentrasi_b,lokasi_kategori,durasi_paparan_jam,indeks_paparan_gabungan,kategori_risiko,kelompok_rentan,status,data_origin,seed\n";
    out << std::setprecision(std::numeric_limits<double>::max_digits10);
    Node* cur = list.getHead();
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        out << c.id << ','
            << csvEscapeField(c.namaLokasi) << ','
            << c.konsentrasiA << ','
            << c.konsentrasiB << ','
            << csvEscapeField(c.lokasiKategori) << ','
            << c.durasiPaparanJam << ','
            << c.indeksPaparanGabungan << ','
            << csvEscapeField(c.kategoriRisiko) << ','
            << c.kelompokRentan << ','
            << csvEscapeField(c.status) << ','
            << csvEscapeField(c.dataOrigin) << ','
            << c.seed << '\n';
        cur = cur->next;
        if (!out) {
            errMsg = "Gagal menulis file: " + path;
            return false;
        }
    }
    out.close();
    if (!out) {
        errMsg = "Gagal menutup file: " + path;
        return false;
    }
    errMsg.clear();
    return true;
}

int loadCsvToList(const std::string& path, LinkedList& list, std::string& errMsg) {
    LinkedList temp;
    int loaded = readCsvToTemp(path, temp, errMsg);
    if (loaded < 0) return -1;
    Node* cur = temp.getHead();
    while (cur != nullptr) {
        if (list.findById(cur->data.id) != nullptr) {
            errMsg = "ID duplikat dengan data aktif: " + std::to_string(cur->data.id);
            return -1;
        }
        cur = cur->next;
    }
    cur = temp.getHead();
    while (cur != nullptr) {
        std::string insertErr;
        if (!list.insertBack(cur->data, insertErr)) {
            errMsg = "Gagal commit data: " + insertErr;
            return -1;
        }
        cur = cur->next;
    }
    return loaded;
}

int loadCsvReplaceList(const std::string& path, LinkedList& list, std::string& errMsg) {
    LinkedList temp;
    int loaded = readCsvToTemp(path, temp, errMsg);
    if (loaded < 0) return -1;
    list.clear();
    Node* cur = temp.getHead();
    while (cur != nullptr) {
        std::string insertErr;
        if (!list.insertBack(cur->data, insertErr)) {
            list.clear();
            errMsg = "Gagal commit data: " + insertErr;
            return -1;
        }
        cur = cur->next;
    }
    return loaded;
}
