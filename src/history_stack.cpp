#include "history_stack.h"

#include <iostream>

HistoryStack::HistoryStack() : top(-1) {}

bool HistoryStack::isEmpty() const {
    return top < 0;
}

bool HistoryStack::isFull() const {
    return top >= KAPASITAS - 1;
}

int HistoryStack::size() const {
    return top + 1;
}

bool HistoryStack::push(const HistoryAction& action) {
    if (isFull()) return false;
    data[++top] = action;
    return true;
}

bool HistoryStack::pop(HistoryAction& out) {
    if (isEmpty()) return false;
    out = data[top--];
    return true;
}

bool HistoryStack::peek(HistoryAction& out) const {
    if (isEmpty()) return false;
    out = data[top];
    return true;
}

void HistoryStack::display() const {
    if (isEmpty()) {
        std::cout << "(riwayat kosong)\n";
        return;
    }
    std::cout << "Riwayat aksi (LIFO, terbaru duluan):\n";
    for (int i = top; i >= 0; --i) {
        std::cout << "  [" << (top - i + 1) << "] " << data[i].deskripsi << "\n";
    }
    std::cout << "Total aksi: " << size() << " / " << KAPASITAS << "\n";
}

void HistoryStack::clear() {
    top = -1;
}

bool applyUndo(HistoryStack& stack, LinkedList& list, std::string& err) {
    HistoryAction action;
    if (!stack.peek(action)) {
        err = "Riwayat kosong, tidak ada aksi untuk di-undo";
        return false;
    }

    bool ok = false;
    if (action.type == ACT_ADD) {
        Candidate removed;
        ok = list.deleteById(action.after.id, removed, err);
    } else if (action.type == ACT_UPDATE) {
        ok = list.updateById(action.before.id, action.before, err);
    } else if (action.type == ACT_DELETE) {
        ok = list.insertBack(action.before, err);
    } else {
        err = "Jenis aksi tidak dikenal";
        return false;
    }

    if (!ok) return false;
    if (!stack.pop(action)) {
        err = "Gagal menghapus aksi dari riwayat";
        return false;
    }
    err = "Undo " + action.deskripsi;
    return true;
}
