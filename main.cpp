#include "Report.h"
#include <iostream>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

string ask(string question){
    cout << question;
    string answer;
    if (!getline(cin, answer)) throw runtime_error("Ввод завершён");
    return answer;
}

void listRows(const Ledger& book, string from = "", string to = ""){
    bool filtered = !from.empty() || !to.empty();
    int number = 0;
    int count = 0;
    Money total = 0;
    for (const Expense& e : book.items()){
        ++number;
        if (filtered && (e.date < from || e.date > to)){
            continue;
        }
        cout << number << ". " << e.date << "  " << rub(e.cost)<< "  " << e.category << "  " << e.note << '\n';
        ++count;
        total += e.cost;
    }
    if (filtered){
        if (count == 0) cout << "За этот период операций нет.\n";
        cout << "Операций: " << count << " | Всего: " << rub(total) << " руб.\n";
    } 
    else if (book.items().empty()){
        cout << "Журнал пуст.\n";
    }
}

// Пример хранится в памяти и не меняет расходы пользователя.
Ledger example(){
    Ledger demo;
    demo.add({"2026-11-30", "Транспорт", "Метро", 4500});
    demo.add({"2026-12-01", "Еда", "Обед", 32050});
    demo.add({"2026-12-01", "Транспорт", "Автобус", 4500});
    demo.add({"2026-12-03", "Еда", "Магазин", 63450});
    demo.add({"2026-12-05", "Книги", "Учебник", 50000});
    return demo;
}

int main(){
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    Ledger book;
    ByCategory categories;
    ByMonth months;
    try{
        book.load();
    } catch (const exception& error){
        cerr << error.what() << '\n';
        return 1;
    }

    while (cin){
        try{
            cout << "\n1 Добавить   2 Журнал   3 Удалить\n"
                 << "4 Операции за период   5 По категориям   6 По месяцам\n"
                 << "7 Пример   0 Выход\n";
            string cmd = ask("> ");
            if (cmd == "0") break;

            if (cmd == "1"){
                Expense e;
                e.date = ask("Дата ГГГГ-ММ-ДД: ");
                checkDate(e.date);
                e.cost = amount(ask("Сумма в рублях: "));
                e.category = ask("Категория: ");
                e.note = ask("Примечание: ");
                book.add(e);
                book.save();
                cout << "Сохранено.\n";
            } else if (cmd == "2"){
                listRows(book);
            } else if (cmd == "3"){
                listRows(book);
                int number = digits(ask("Номер строки: "));
                if (ask("Удалить? 1 — да: ") == "1"){
                    book.removeAt(number);
                    book.save();
                    cout << "Сохранено.\n";
                }
            } else if (cmd == "4" || cmd == "5" || cmd == "6"){
                string from = ask("С даты ГГГГ-ММ-ДД: ");
                string to = ask("По дату ГГГГ-ММ-ДД: ");
                if (cmd == "5") categories.print(book, from, to);
                else if (cmd == "6") months.print(book, from, to);
                else{
                    checkPeriod(from, to);
                    listRows(book, from, to);
                }
            } else if (cmd == "7"){
                Ledger demo = example();
                cout << "\nПолный тестовый журнал\n";
                listRows(demo);
                cout << "\nОперации за период с 01.12.2026 по 05.12.2026\n";
                listRows(demo, "2026-12-01", "2026-12-05");
                cout << "\nРасходы по категориям\n";
                categories.print(demo, "2026-12-01", "2026-12-05");
                cout << "\nРасходы по месяцам\n";
                months.print(demo, "2026-11-01", "2026-12-31");
            }
        } catch (const exception& error){
            cout << error.what() << '\n';
        }
    }
}
