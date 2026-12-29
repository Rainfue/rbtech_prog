#include "lab.hpp"
using namespace std;

void addTemperature(vector<double>& week, double t) {
    if (!(t >= -60 && t <= 60)) throw out_of_range("Температура вне диапазона");
    week.push_back(t);
}

void table(const vector<vector<double>>& weeks) {
    int id = 1;
    for (const auto& week : weeks) {
        cout << setw(3) << id++ << " |";
        for (double t : week) cout << setw(7) << t;
        cout << endl;
    }
}

void task1() {
    int n = number("Недель: ",1,520);
    vector<vector<double>> weeks(n);
    map<string,double> means;
    for (int i = 0; i < n; ++i) {
        while (weeks[i].size() < 7) {
            try {
                double t = (rand() % 1201 - 600) / 10.0;
                addTemperature(weeks[i],t);
            } catch (const out_of_range& error) {
                cout << error.what() << endl;
            }
        }
        string name = "Неделя " + to_string(i+1);
        means[name] = accumulate(weeks[i].begin(),weeks[i].end(),0.0) / 7;
        cout << name << ", средняя: " << means[name] << endl;
    }
    cout << "  № |     Пн     Вт     Ср     Чт     Пт     Сб     Вс\n";
    table(weeks);
    auto byMean = [](const auto& a, const auto& b) {
        return a.second < b.second;
    };
    auto cold = min_element(means.begin(),means.end(),byMean);
    auto warm = max_element(means.begin(),means.end(),byMean);
    cout << "Холоднее всего: " << cold->first
         << "\nТеплее всего: " << warm->first << endl;
    for (auto& week : weeks) sort(week.begin(),week.end());
    cout << "По возрастанию:\n";
    table(weeks);
}
