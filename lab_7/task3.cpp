#include "lab.hpp"
using namespace std;

#include "files.hpp"
#include <cstdint>

struct Item {
    string name;
    int count, type;
};

const string types[] = {"Все","Оружие","Зелье","Броня"};

// Целые поля записываются младшим байтом вперёд.
void writeInt(ostream& out, uint32_t x) {
    for (int i = 0; i < 4; ++i) {
        out.put(static_cast<char>(x & 255));
        x >>= 8;
    }
}

uint32_t readInt(istream& input) {
    uint32_t x = 0;
    for (int i = 0; i < 4; ++i) {
        int byte = input.get();
        checkData(byte != EOF);
        x |= uint32_t(byte) << (8*i);
    }
    return x;
}

vector<Item> loadItems() {
    vector<Item> items;
    auto in = openData("inventory.bin");
    if (!in.is_open()) return items;
    uint32_t size = readInt(in);
    checkData(size <= 100000);
    for (uint32_t i = 0; i < size; ++i) {
        uint32_t len = readInt(in);
        checkData(len >= 1 && len <= 200);
        string name(len,' ');
        checkData(bool(in.read(name.data(),len)));
        uint32_t count = readInt(in), type = readInt(in);
        checkData(count > 0 && count <= 1000000 && type >= 1 && type <= 3);
        items.push_back({name,int(count),int(type)});
    }
    checkData(in.peek() == EOF);
    return items;
}

void saveItems(const vector<Item>& items) {
    saveFile("inventory.bin",[&](ostream& out) {
        writeInt(out,items.size());
        for (const Item& item : items) {
            writeInt(out,item.name.size());
            out.write(item.name.data(),item.name.size());
            writeInt(out,item.count);
            writeInt(out,item.type);
        }
    });
}

void task3() {
    auto items = loadItems();
    for (;;) {
        int cmd = number("1. Добавить  2. Список  3. По типу  4. Сортировать  0. Назад: ",0,4);
        if (!cmd) return;
        string prompt = "1. Оружие  2. Зелье  3. Броня: ";
        if (cmd == 1) {
            if (items.size() >= 100000) throw runtime_error("Инвентарь заполнен");
            Item item;
            item.name = readLine("Название: ");
            item.count = number("Количество: ",1,1000000);
            item.type = number(prompt,1,3);
            items.push_back(item);
            saveItems(items);
            cout << "Предмет сохранён\n";
            continue;
        }
        if (cmd == 4) {
            sort(items.begin(),items.end(),[](const Item& a,const Item& b) {
                return a.count > b.count;
            });
            saveItems(items);
        }
        int type = cmd == 3 ? number(prompt,1,3) : 0;
        long long total = 0;
        for (const auto& item : items) {
            if (type && item.type != type) continue;
            cout << item.name << " | " << types[item.type] << " | " << item.count << endl;
            total += item.count;
        }
        cout << "Всего: " << total << endl;
    }
}
