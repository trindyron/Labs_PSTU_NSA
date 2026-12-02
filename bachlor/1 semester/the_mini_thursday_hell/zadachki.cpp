#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// Задача по структурам 1
struct Advertising {
    int count;
    double click_percent;
    double avg_income;
};

void zadacha_po_strukturam_1() {
    Advertising ad;
    cout << "Введите количество объявлений: ";
    cin >> ad.count;
    cout << "Введите процент кликов: ";
    cin >> ad.click_percent;
    cout << "Введите средний заработок за клик: ";
    cin >> ad.avg_income;

    double total = ad.count * ad.click_percent * ad.avg_income;
    cout << "Доход: " << total << endl;
}

// Задача по структурам 2
struct Employee {
    string name;
    int days;
    double daily_rate;
    double bonus;
};

void zadacha_po_strukturam_2() {
    Employee emp;
    cout << "Введите ФИО работника: ";
    cin.ignore();
    getline(cin, emp.name);
    cout << "Введите отработанные дни: ";
    cin >> emp.days;
    cout << "Введите оплату за день: ";
    cin >> emp.daily_rate;
    cout << "Введите премию: ";
    cin >> emp.bonus;

    double salary = emp.days * emp.daily_rate + emp.bonus;
    cout << "Заработная плата: " << salary << endl;
}

// Задача по строкам
void zadacha_po_strokam() {
    string word;
    cout << "Введите слово: ";
    cin >> word;

    if (word.size() > 5) {
        word[0] = 'X';
    } else {
        word[word.size() - 1] = 'X';
    }

    cout << "Результат: ";
    for (int i = (int)word.size() - 1; i >= 0; i--) {
        cout << word[i];
    }
    cout << endl;
}

// Задача по массивам 1
void zadacha_po_massivam_1() {
    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    int* arr = new int[n];
    int sum = 0;

    cout << "Создан массив: ";
    for (int i = 0; i < n; i++) {
        *(arr + i) = rand() % 100 + 1;
        cout << *(arr + i) << " ";
        sum += *(arr + i);
    }
    cout << endl;

    cout << "Сумма элементов: " << sum << endl;

    delete[] arr;
}

// Задача по массивам 2
void zadacha_po_massivam_2() {
    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    int* arr = new int[n];
    int* temp = new int[n];

    cout << "Введите элементы массива: ";
    for (int i = 0; i < n; i++) {
        cin >> *(arr + i);
        *(temp + i) = *(arr + i);
    }

    for (int i = 0; i < n; i++) {
        if (*(temp + i) % 2 == 0) {
            if (i == 0 || i == n - 1) {
                *(arr + i) = 0;
            } else {
                *(arr + i) = *(temp + i - 1) + *(temp + i + 1);
            }
        }
    }

    cout << "Массив после замены: ";
    for (int i = 0; i < n; i++) {
        cout << *(arr + i) << " ";
    }
    cout << endl;

    delete[] temp;
    delete[] arr;
}

int main() {
    srand(time(0));

    int choice;
    cout << "Выберите номер задачи:" << endl;
    cout << "1. Задача по структурам 1" << endl;
    cout << "2. Задача по структурам 2" << endl;
    cout << "3. Задача по строкам" << endl;
    cout << "4. Задача по массивам 1" << endl;
    cout << "5. Задача по массивам 2" << endl;
    cout << "Ваш выбор: ";
    cin >> choice;

    switch (choice) {
        case 1:
            zadacha_po_strukturam_1();
            break;
        case 2:
            zadacha_po_strukturam_2();
            break;
        case 3:
            zadacha_po_strokam();
            break;
        case 4:
            zadacha_po_massivam_1();
            break;
        case 5:
            zadacha_po_massivam_2();
            break;
        default:
            cout << "Неверный номер задачи!" << endl;
            break;
    }

    return 0;
}