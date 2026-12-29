#include "lab.hpp"
using namespace std;

#include "files.hpp"

struct Entry {
    string date;
    int score;
    string note;
};

static vector<Entry> loadDiary() {
    vector<Entry> entries;
    auto input = openData("mood.csv");
    if (!input.is_open()) return entries;
    string line;
    while (getline(input,line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        checkData(line.size() >= 15 && line[10] == ',' && line[12] == ',' &&
                  line[11] >= '1' && line[11] <= '5' && line[13] == '"' && line.back() == '"');
        Entry e{line.substr(0,10),line[11]-'0',""};
        checkData(validDate(e.date));
        for (size_t i = 14; i+1 < line.size(); ++i) {
            if (line[i] == '"') {
                ++i;
                checkData(i+1 < line.size() && line[i] == '"');
            }
            e.note += line[i];
        }
        entries.push_back(e);
    }
    return entries;
}

void task1() {
    auto entries = loadDiary();
    for (;;) {
        int cmd = number("1. Запись  2. За день  3. Среднее  0. Назад: ",0,3);
        if (!cmd) return;
        if (cmd == 1) {
            Entry e;
            e.date = dateInput("Дата");
            e.score = number("Оценка: ",1,5);
            e.note = readLine("Комментарий (можно пропустить): ",true);
            entries.push_back(e);
            saveFile("mood.csv",[&](ostream& out) {
                for (const Entry& item : entries) {
                    out << item.date << ',' << item.score << ',' << '"';
                    // Кавычки внутри поля CSV записываем дважды.
                    for (char c : item.note) {
                        if (c == '"') out << '"';
                        out << c;
                    }
                    out << '"' << '\n';
                }
            });
            cout << "Запись сохранена\n";
        } else {
            string from = dateInput(cmd == 2 ? "День" : "Начало");
            string to = from;
            if (cmd == 3) {
                do { to = dateInput("Конец, не раньше " + from); } while (to < from);
            }
            double sum = 0;
            size_t count = 0;
            for (const Entry& e : entries) {
                if (e.date < from || e.date > to) continue;
                sum += e.score;
                ++count;
                if (cmd == 2) cout << e.date << " | " << e.score << " | " << e.note << endl;
            }
            if (!count) cout << "Нет записей\n";
            else if (cmd == 3) cout << "Среднее: " << sum / count << endl;
        }
    }
}
