#include "lab.hpp"
using namespace std;

void task2() {
    map<string,double> means;
    map<string,int> counts, sums;
    int n = number("Голосов: ",1,10000);
    for (int i = 0; i < n; ++i) {
        string film = readLine("Фильм: ");
        sums[film] += number("Оценка: ",1,10);
        ++counts[film];
        means[film] = double(sums[film]) / counts[film];
        cout << "Текущий балл: " << means[film] << endl;
    }
    for (const auto& vote : means)
        cout << vote.first << ", голосов: " << counts[vote.first] << endl;

    vector<pair<string,double>> films(means.begin(),means.end());
    sort(films.begin(),films.end(),[](const auto& a,const auto& b) {
        if (a.second == b.second) return a.first < b.first;
        return a.second > b.second;
    });
    cout << "Рейтинг:\n";
    for (const auto& film : films) cout << film.first << ": " << film.second << endl;
    cout << "Победители: ";
    for (const auto& film : films)
        if (film.second == films.front().second) cout << film.first << "  ";
    int size = int(films.size());
    cout << "\nЛучшие:\n";
    for (int i = 0; i < min(3,size); ++i)
        cout << films[i].first << ": " << films[i].second << endl;
    cout << "Худшие:\n";
    for (int i = size-1; i >= max(0,size-3); --i)
        cout << films[i].first << ": " << films[i].second << endl;
    string name = readLine("Найти фильм: ");
    auto it = find_if(films.begin(),films.end(),[&](const auto& f) {
        return f.first == name;
    });
    if (it == films.end()) cout << "Нет такого фильма\n";
    else cout << "Найден: " << name << ", балл: " << it->second << endl;
}
