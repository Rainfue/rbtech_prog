#include "lab.hpp"
using namespace std;

struct Student {
    string name;
    int age;
    double average;
    vector<string> subjects;
};

Student readStudent() {
    Student s;
    s.name = readLine("Имя: ");
    s.age = number("Возраст: ",1,120);
    s.average = number("Средний балл: ",0.0,5.0);
    int n = number("Предметов: ",1,50);
    for (int i = 0; i < n; ++i) s.subjects.push_back(readLine("Предмет: "));
    return s;
}

void printStudents(ostream& out, const vector<Student>& data) {
    int id = 0;
    out << "№ | Имя | Возраст | Балл | Предметы\n";
    for (const Student& s : data) {
        out << ++id << " | " << s.name << " | " << s.age << " | " << s.average << " | ";
        for (size_t j = 0; j < s.subjects.size(); ++j)
            out << (j ? ", " : "") << s.subjects[j];
        out << '\n';
    }
}

void task3() {
    static vector<Student> data;
    for (;;) {
        cout << "1. Добавить  2. Список  3. Изменить  4. Удалить  5. Топ-5  6. Экспорт\n";
        int cmd = number("Команда (0 для выхода): ",0,6);
        if (!cmd) return;
        if (cmd == 1) data.push_back(readStudent());
        else if (data.empty()) cout << "Список пуст\n";
        else if (cmd == 2) printStudents(cout,data);
        else if (cmd == 3 || cmd == 4) {
            printStudents(cout,data);
            int i = indexOf(data.size());
            if (cmd == 3) data[i] = readStudent();
            else data.erase(data.begin()+i);
        } else if (cmd == 5) {
            auto top = data;
            stable_sort(top.begin(),top.end(),[](const Student& a,const Student& b) {
                return a.average > b.average;
            });
            if (top.size() > 5) top.resize(5);
            printStudents(cout,top);
        } else {
            ofstream file("students.txt");
            if (!file) { cout << "Не удалось открыть файл\n"; continue; }
            printStudents(file,data);
            file.close();
            cout << (file ? "Сохранено в students.txt" : "Ошибка записи") << endl;
        }
    }
}
