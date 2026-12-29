#include "lab.hpp"
using namespace std;

struct Book {
    unique_ptr<char[]> title, author;
    int year = 0;
};

unique_ptr<char[]> copyText(const string& s) {
    auto data = make_unique<char[]>(s.size()+1);
    for (size_t i = 0; i < s.size(); ++i) data[i] = s[i];
    data[s.size()] = 0;
    return data;
}

void task5() {
    int capacity = 4, n = 0;
    auto books = make_unique<Book[]>(capacity);
    while (true) {
        cout << "1. Добавить  2. Список  3. Поиск  4. По автору  5. Удалить  6. По году\n";
        int cmd = number("Команда (0 для выхода): ",0,6);
        if (!cmd) return;
        if (cmd == 1) {
            if (n == capacity) {
                auto larger = make_unique<Book[]>(capacity*2);
                for (int i = 0; i < n; ++i) larger[i] = move(books[i]);
                books = move(larger);
                capacity *= 2;
            }
            books[n].title = copyText(readLine("Название: "));
            books[n].author = copyText(readLine("Автор: "));
            books[n].year = number("Год: ",1,9999);
            ++n;
            continue;
        }
        if (cmd == 5 && n) {
            int k = indexOf(n);
            for (int i = k; i+1 < n; ++i) books[i] = move(books[i+1]);
            books[--n] = Book{};
        }
        if (cmd == 6)
            for (int i = 1; i < n; ++i)
                for (int j = i; j > 0 && books[j].year < books[j-1].year; --j)
                    swap(books[j],books[j-1]);
        string query;
        if (cmd == 3 || cmd == 4) query = readLine("Запрос: ");
        int shown = 0;
        for (int i = 0; i < n; ++i) {
            string title = books[i].title.get(), author = books[i].author.get();
            if (cmd == 4 && author != query) continue;
            if (cmd == 3 && title.find(query) == string::npos &&
                author.find(query) == string::npos) continue;
            cout << i+1 << ". " << title << ", " << author << ", " << books[i].year << endl;
            ++shown;
        }
        if (!shown) cout << "Книг нет\n";
    }
}
