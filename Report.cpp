#include "Report.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <stdexcept>

using namespace std;

string ByCategory::key(const Expense& e) const{//объединяем категории, отличающиеся регистром первой буквы.
    string name = e.category;
    if (name.empty()) return name;

    //первая буква всегда заглавная
    if (name[0] >= 'a' && name[0] <= 'z'){
        name[0] = name[0] - 'a' + 'A';
    }
    else if (name.size() >= 2){
        //в UTF-8 русская буква занимает два байта.
        static const string lower = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
        static const string upper = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
        size_t pos = lower.find(name.substr(0, 2));
        if (pos != string::npos) name.replace(0, 2, upper.substr(pos, 2));
    }
    return name;
}

string ByMonth::key(const Expense& e) const{
    return e.date.substr(0, 7); //ГГГГ-ММ
}

void checkPeriod(const string& from, const string& to){
    checkDate(from);
    checkDate(to);
    if (from > to){
        throw runtime_error("Начало периода позже конца");
    }
}

void Report::print(const Ledger& book, string from, string to) const{
    checkPeriod(from, to);
    map<string, Money> groups;
    Money total = 0;
    int count = 0;
    for (const Expense& e : book.items()){
        if (e.date >= from && e.date <= to){
            groups[key(e)] += e.cost;
            total += e.cost;
            count++;
        }
    }

    cout << from << " — " << to << " | операций: " << count<< " | всего: " << rub(total) << " руб.\n";
    if (count == 0){
        return;
    }
    Money average = (total + count / 2) / count; //округление до копейки
    cout << "Средний чек: " << rub(average) << " руб.\n";
    for (const auto& [name, sum] : groups){
        double percent = 100.0 * sum / total;
        cout << name << "  " << rub(sum) << " руб.  "<< fixed << setprecision(2) << percent << "%\n";
    }
}
