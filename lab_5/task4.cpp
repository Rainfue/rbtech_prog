#include "lab.hpp"
using namespace std;

struct Train {
    string id, from, to, departure;
};

string readTime() {
    while (true) {
        string s = readLine("Время (ЧЧ:ММ): ");
        try {
            if (s.size() != 5 || s[2] != ':' ||
                (s.substr(0,2)+s.substr(3)).find_first_not_of("0123456789") != string::npos)
                throw invalid_argument("Нужны две цифры часов и две цифры минут");
            if (stoi(s.substr(0,2)) > 23 || stoi(s.substr(3)) > 59)
                throw out_of_range("Время вне диапазона");
            return s;
        } catch (const logic_error& e) {
            cout << e.what() << endl;
        }
    }
}

void printTrains(const vector<Train>& trains) {
    for (const auto& t : trains)
        cout << t.departure << "  " << t.id << "  " << t.from << " -> " << t.to << endl;
}

void task4() {
    int n = number("Поездов: ",1,1000);
    vector<Train> trains(n);
    map<string,int> counts;
    for (auto& t : trains) {
        t.id = readLine("Номер: ");
        t.from = readLine("Откуда: ");
        t.to = readLine("Куда: ");
        t.departure = readTime();
        ++counts[t.to];
    }
    cout << "Расписание:\n";
    printTrains(trains);
    // В формате ЧЧ:ММ сравнение строк совпадает с порядком времени.
    sort(trains.begin(),trains.end(),[](const Train& a,const Train& b) {
        return a.departure < b.departure;
    });
    cout << "По времени:\n";
    printTrains(trains);
    for (const auto& p : counts) cout << p.first << ": " << p.second << endl;
}
