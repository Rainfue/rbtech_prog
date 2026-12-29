#include "lab.hpp"
using namespace std;

struct Book {
    string title, author, genre;
    int year;
    bool available = true;
};

void show(const vector<Book>& books, int field = 0, string query = "") {
    map<string,int> freeByGenre;
    int found = 0;
    for (size_t i = 0; i < books.size(); ++i) {
        const Book& b = books[i];
        if (field == 1 && b.title.find(query) == string::npos) continue;
        if (field == 2 && b.author.find(query) == string::npos) continue;
        if (field == 3 && b.genre.find(query) == string::npos) continue;
        cout << i+1 << ". " << b.title << ", " << b.author << ", " << b.genre
             << ", " << b.year << (b.available ? ", доступна" : ", выдана") << endl;
        freeByGenre[b.genre] += b.available;
        ++found;
    }
    if (!found) cout << "Нет совпадений\n";
    for (const auto& p : freeByGenre)
        cout << p.first << ", доступно: " << p.second << endl;
}

void task4() {
    static vector<Book> books;
    while (true) {
        cout << "1. Добавить  2. Каталог  3. Выдача/возврат  4. Поиск  5. По жанру  6. По году\n";
        int cmd = number("Команда (0 для выхода): ",0,6);
        if (!cmd) return;
        if (cmd == 1) {
            Book b;
            b.title = readLine("Название: ");
            b.author = readLine("Автор: ");
            b.genre = readLine("Жанр: ");
            b.year = number("Год: ",1,9999);
            books.push_back(b);
            continue;
        }
        if (books.empty()) { cout << "Каталог пуст\n"; continue; }
        if (cmd == 3) {
            show(books);
            Book& b = books[indexOf(books.size())];
            b.available = !b.available;
        }
        if (cmd == 4) {
            int field = number("1. Название  2. Автор  3. Жанр: ",1,3);
            show(books,field,readLine("Запрос: "));
            continue;
        }
        if (cmd == 5)
            sort(books.begin(),books.end(),[](const Book& a,const Book& b) {
                return a.genre < b.genre;
            });
        if (cmd == 6)
            sort(books.begin(),books.end(),[](const Book& a,const Book& b) {
                return a.year < b.year;
            });
        show(books);
    }
}
