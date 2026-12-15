#ifndef HISTORY_STACK_H
#define HISTORY_STACK_H

#include "air_record.h"
#include "linked_list.h"
#include <string>

enum ActionType { ACT_ADD, ACT_UPDATE, ACT_DELETE };

struct HistoryAction {
    ActionType type;
    Candidate before;
    Candidate after;
    std::string deskripsi;
};

class HistoryStack {
public:
    static const int KAPASITAS = 50;

    HistoryStack();

    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    bool push(const HistoryAction& action);
    bool pop(HistoryAction& out);
    bool peek(HistoryAction& out) const;
    void display() const;
    void clear();

private:
    HistoryAction data[KAPASITAS];
    int top;
};

bool applyUndo(HistoryStack& stack, LinkedList& list, std::string& err);
#endif
