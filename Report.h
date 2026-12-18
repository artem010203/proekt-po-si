#pragma once
#include "Ledger.h"

void checkPeriod(const std::string& from, const std::string& to);

class Report {
public:
    virtual ~Report() = default;
    virtual std::string key(const Expense& e)const = 0;
    void print(const Ledger& book, std::string from, std::string to) const;
};

class ByCategory : public Report {
public:
    std::string key(const Expense& e) const override;
};

class ByMonth : public Report {
public:
    std::string key(const Expense& e) const override;
};
