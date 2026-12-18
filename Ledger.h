#pragma once
#include <string>
#include <vector>

using Money = long long; // сумма в копейках

struct Expense {
    std::string date, category, note;
    Money cost;
};

int digits(const std::string& text);
Money amount(std::string text);
std::string rub(Money value);
void checkDate(const std::string& date);

class Ledger {
    std::vector<Expense> rows;
public:
    void add(Expense expense);
    void removeAt(int number);
    const std::vector<Expense>& items() const;
    void load();
    void save() const;
};
