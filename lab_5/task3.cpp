#include "lab.hpp"
using namespace std;

struct Track {
    string title, artist;
    int seconds;
    string genre;
};

void printTrack(const Track& t) {
    cout << t.title << ", " << t.artist << ", " << t.seconds << " с, " << t.genre << endl;
}

void task3() {
    vector<Track> tracks;
    int n = number("Треков: ",1,1000);
    int total = 0;
    for (int i = 0; i < n; ++i) {
        Track t;
        t.title = readLine("Название: ");
        t.artist = readLine("Исполнитель: ");
        t.seconds = number("Секунд: ",1,86400);
        t.genre = readLine("Жанр: ");
        tracks.push_back(t);
        total += t.seconds;
    }
    cout << "Плейлист:\n";
    for (const auto& t : tracks) printTrack(t);
    sort(tracks.begin(),tracks.end(),[](const Track& a,const Track& b) {
        return a.seconds < b.seconds;
    });
    cout << "По длительности:\n";
    for (const auto& t : tracks) printTrack(t);
    sort(tracks.begin(),tracks.end(),[](const Track& a,const Track& b) {
        return a.artist < b.artist;
    });
    cout << "По исполнителю:\n";
    for (const auto& t : tracks) printTrack(t);
    string name = readLine("Найти трек: ");
    auto it = find_if(tracks.begin(),tracks.end(),[&](const Track& t) {
        return t.title == name;
    });
    if (it != tracks.end()) printTrack(*it);
    else cout << "Трек не найден\n";
    auto count = count_if(tracks.begin(),tracks.end(),[](const Track& t) {
        return t.seconds > 300;
    });
    cout << "Длиннее 5 минут: " << count << endl;
    for (const auto& t : tracks) if (t.seconds > 300) printTrack(t);
    cout << "Всего: " << setfill('0') << setw(2) << total / 3600 << ':'
         << setw(2) << total / 60 % 60 << ':' << setw(2) << total % 60
         << setfill(' ') << endl;
}
