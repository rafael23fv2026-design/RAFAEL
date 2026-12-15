#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "air_record.h"

struct Node {
    Candidate data;
    Node* next;
    Node(const Candidate& c) : data(c), next(nullptr) {}
};

class LinkedList {
public:
    LinkedList();
    ~LinkedList();
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    Node* getHead() const;
    int count() const;
    bool isEmpty() const;

    bool insertBack(const Candidate& c, std::string& err); // rejects duplicate ID
    bool insertFront(const Candidate& c, std::string& err);
    Node* findById(int id) const;
    bool updateById(int id, const Candidate& updated, std::string& err);
    bool deleteById(int id, Candidate& deletedOut, std::string& err);
    void display() const;
    void clear();

    // debug/demo: show node addresses
    void displayWithAddresses() const;

private:
    Node* head;
    int size;
};

bool saveListToCsv(const LinkedList& list, const std::string& path, std::string& errMsg);
int loadCsvToList(const std::string& path, LinkedList& list, std::string& errMsg);
int loadCsvReplaceList(const std::string& path, LinkedList& list, std::string& errMsg);
#endif
