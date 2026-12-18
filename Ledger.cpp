#include <sstream>
#include "Ledger.h"
#include <fstream>
#include <stdexcept>
#include <filesystem>

using namespace std;

void require(bool ok, const string& message){
    if (!ok){
        throw runtime_error(message);
    }
    
}
int digits(const string& text){
    require(!text.empty() && text.size() <= 9, "Проверьте длину числа");
    for (char c : text){
        require(c >= '0' && c <= '9', "Нужно ввести число");
    }
    return stoi(text);
}

Money amount(string text){
    size_t pos = text.find_first_of(",.");
    Money rubles = digits(text.substr(0, pos));
    int kopecks = 0;
    if (pos != string::npos){
        string part = text.substr(pos + 1);
        require(part.size() == 1 || part.size() == 2, "Проверьте число копеек");
        if (part.size() == 1){
            part += '0';
        }
        kopecks = digits(part);
    }
    
    Money sum = rubles * 100 + kopecks;
    require(sum > 0, "Расход должен быть положительным");
    return sum;
}

string rub(Money sum){
    string kopecks = to_string(sum % 100);
    if (kopecks.size() == 1){
        kopecks = "0" + kopecks;
    }
    return to_string(sum / 100) + "." + kopecks;
}

void checkDate(const string& date){
    require(date.size() == 10 && date[4] == '-' && date[7] == '-', "Формат даты ГГГГ-ММ-ДД");
    int year = digits(date.substr(0, 4));
    int month = digits(date.substr(5, 2));
    int day = digits(date.substr(8, 2));

    int days[] ={0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leapYear = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    if (leapYear){
        days[2] = 29;
    }

    require(year > 0 && month >= 1 && month <= 12, "Несуществующая дата");
    require(day >= 1 && day <= days[month], "Несуществующая дата");
}

void Ledger::add(Expense expense){
    checkDate(expense.date);
    require(expense.cost > 0, "Сумма должна быть положительной");
    require(expense.category.find_first_not_of(' ') != string::npos, "Введите категорию");
    require(expense.category.find('\t') == string::npos && expense.note.find('\t') == string::npos, "Табуляция недопустима");
    rows.push_back(expense);
}

void Ledger::removeAt(int number){
    require(number > 0 && number <= int(rows.size()), "Нет такого номера");
    rows.erase(rows.begin() + number - 1);
}

const vector<Expense>& Ledger::items() const{
    return rows;
}

//в каждой строке дата, сумма, категория и примечание разделены табуляцией.
void Ledger::load(){
    ifstream file("expenses.tsv");
    if (!file && !std::filesystem::exists("expenses.tsv")){
        return;
    }

    require(bool(file), "Не удалось открыть журнал");
    rows.clear();
    string line;
    while (getline(file, line)){
        // Журнал из Windows может содержать окончания строк CRLF.
        if (!line.empty() && line.back() == '\r') line.pop_back();
        istringstream input(line);
        string date, price, category, note;
        getline(input, date, '\t');
        getline(input, price, '\t');
        getline(input, category, '\t');
        require(input.good(), "Нарушена структура TSV");
        getline(input, note);
        add({date, category, note, amount(price)});
    }
    require(!file.bad(), "Ошибка чтения");
}

void Ledger::save() const{
    ofstream file("expenses.tsv", ios::binary);
    for (const Expense& e : rows){
        file << e.date << '\t' << rub(e.cost) << '\t' << e.category << '\t' << e.note << '\n';
    }
    file.close();
    require(bool(file), "Ошибка записи журнала");
}
