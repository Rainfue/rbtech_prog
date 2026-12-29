#include "lab.hpp"
using namespace std;

#include "files.hpp"

struct Todo {
    string title, due;
    int priority;
    bool done;
};

string today() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    if (!local) throw runtime_error("Не удалось получить дату");
    ostringstream s;
    s << put_time(local,"%Y-%m-%d");
    return s.str();
}

void showTodos(const vector<Todo>& list, bool urgent) {
    string date = today();
    int shown = 0;
    for (size_t i = 0; i < list.size(); ++i) {
        const Todo& t = list[i];
        if (urgent && (t.done || t.due > date)) continue;
        cout << i+1 << ". " << t.title << " | " << t.due << " | приоритет " << t.priority;
        if (t.done) cout << " | выполнено";
        else if (t.due < date) cout << " | просрочено";
        else if (t.due == date) cout << " | сегодня";
        else cout << " | запланировано";
        cout << endl;
        ++shown;
    }
    if (!shown) cout << "Нет задач\n";
}

vector<Todo> loadTasks() {
    vector<Todo> list;
    auto input = openData("tasks.txt");
    if (!input.is_open()) return list;
    string line;
    while (getline(input,line)) {
        istringstream row(line);
        Todo t;
        char extra;
        checkData(bool(row >> t.due >> t.priority >> t.done >> quoted(t.title)));
        checkData(!(row >> extra) && validDate(t.due) && !t.title.empty()
                  && t.priority >= 1 && t.priority <= 3);
        list.push_back(t);
    }
    return list;
}

void task2() {
    auto list = loadTasks();
    while (true) {
        cout << "1. Добавить  2. Список  3. Изменить статус  4. Удалить  5. Сегодня и долги\n";
        int cmd = number("Команда (0 для выхода): ",0,5);
        if (!cmd) return;
        if (cmd == 1) {
            Todo t;
            t.title = readLine("Задача: ");
            t.priority = number("Приоритет (3 высший): ",1,3);
            t.due = dateInput("Срок");
            t.done = number("Выполнено (1 да, 0 нет): ",0,1);
            list.push_back(t);
        } else {
            showTodos(list,cmd == 5);
            if (cmd == 2 || cmd == 5 || list.empty()) continue;
            int k = indexOf(list.size());
            if (cmd == 3) list[k].done = !list[k].done;
            else list.erase(list.begin()+k);
        }
        saveFile("tasks.txt",[&](ostream& out) {
            for (const Todo& t : list)
                out << t.due << ' ' << t.priority << ' ' << t.done
                    << ' ' << quoted(t.title) << '\n';
        });
        cout << "Список сохранён\n";
    }
}
