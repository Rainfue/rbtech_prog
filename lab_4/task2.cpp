#include "lab.hpp"
using namespace std;

void exchangeValues(double* a, double* b) {
    double tmp = *a;
    *a = *b;
    *b = tmp;
}

void bounds(const double* a, const double* b, double* low, double* high) {
    *low = *a < *b ? *a : *b;
    *high = *a > *b ? *a : *b;
}

double calculate(const double* a, const double* b, char op) {
    switch (op) {
        case '+': return *a + *b;
        case '-': return *a - *b;
        case '*': return *a * *b;
        case '/':
            if (*b == 0) throw invalid_argument("Деление на ноль");
            return *a / *b;
        default: throw invalid_argument("Неизвестный знак");
    }
}

void task2() {
    static string history[5];
    static int next = 0, count = 0;
    while (true) {
        int cmd = number("1. Расчёт  2. История  3. Обмен  4. Мин/макс  0. Назад: ",0,4);
        if (!cmd) return;
        if (cmd == 2) {
            if (!count) cout << "История пуста\n";
            // Читаем кольцевой буфер от старой записи к новой.
            for (int i = 0; i < count; ++i)
                cout << *(history + (next + 5 - count + i) % 5) << endl;
            continue;
        }
        double a = number("a: ", -1e12, 1e12);
        double b = number("b: ", -1e12, 1e12);
        if (cmd == 3) {
            exchangeValues(&a, &b);
            cout << "После обмена: " << a << ' ' << b << endl;
        } else if (cmd == 4) {
            double lo, hi;
            bounds(&a, &b, &lo, &hi);
            cout << "Минимум: " << lo << ", максимум: " << hi << endl;
        } else {
            char op = readLine("Знак (+ - * /): ",false,1)[0];
            try {
                double result = calculate(&a,&b,op);
                if (!isfinite(result)) throw overflow_error("Переполнение");
                ostringstream line;
                line << a << ' ' << op << ' ' << b << " = " << result;
                history[next] = line.str();
                cout << history[next] << endl;
                next = (next + 1) % 5;
                if (count < 5) ++count;
            } catch (const exception& e) {
                cout << e.what() << endl;
            }
        }
    }
}
