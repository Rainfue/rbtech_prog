#include "lab.hpp"
using namespace std;

void task1() {
    int rows = number("Студентов: ",1,100);
    int cols = number("Предметов: ",1,20);
    vector<string> subjects;
    map<string,double> means;
    for (int j = 0; j < cols; ++j) {
        string name = readLine("Предмет: ");
        while (find(subjects.begin(),subjects.end(),name) != subjects.end())
            name = readLine("Предмет уже есть. Другой: ");
        subjects.push_back(name);
    }
    vector<vector<int>> grades(rows,vector<int>(cols));
    for (int i = 0; i < rows; ++i) {
        cout << "Студент " << i+1 << endl;
        for (int j = 0; j < cols; ++j) {
            grades[i][j] = number(subjects[j]+": ",2,5);
            means[subjects[j]] += grades[i][j];
        }
    }
    cout << "Студент";
    for (int j = 0; j < cols; ++j) cout << setw(5) << j+1;
    cout << endl;
    for (int i = 0; i < rows; ++i) {
        cout << setw(7) << i+1;
        for (int grade : grades[i]) cout << setw(5) << grade;
        cout << endl;
    }
    for (int j = 0; j < cols; ++j) {
        double& avg = means[subjects[j]];
        avg /= rows;
        cout << j+1 << ". " << subjects[j] << ": " << avg;
        if (avg < 3.5) cout << " (проблемный предмет)";
        cout << endl;
    }
}
