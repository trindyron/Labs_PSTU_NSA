#include <iostream>
#include <cstring>

using namespace std;

const int MAX_LEN = 256;

char** createArray(int n) {
    char** arr = new char*[n];
    char buf[MAX_LEN];
    cin.ignore();
    for (int i = 0; i < n; i++) {
        cout << "Строка " << i + 1 << ": ";
        cin.getline(buf, MAX_LEN);
        arr[i] = new char[strlen(buf) + 1];
        strcpy(arr[i], buf);
    }
    return arr;
}

void printArray(char** arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << endl;
    }
}

char** removeStrings(char** arr, int n, int& newSize) {
    newSize = 0;
    for (int i = 0; i < n; i++) {
        int len = strlen(arr[i]);
        if (len == 0 || arr[i][0] != arr[i][len - 1]) {
            newSize++;
        }
    }

    char** res = new char*[newSize];
    int j = 0;
    for (int i = 0; i < n; i++) {
        int len = strlen(arr[i]);
        if (len == 0 || arr[i][0] != arr[i][len - 1]) {
            res[j] = new char[len + 1];
            strcpy(res[j], arr[i]);
            j++;
        }
    }
    return res;
}

void deleteArray(char** arr, int n) {
    for (int i = 0; i < n; i++) {
        delete[] arr[i];
    }
    delete[] arr;
}

int main() {
    int n;
    cout << "Введите количество строк: ";
    cin >> n;

    char** arr = createArray(n);

    cout << "\nИсходный массив:\n";
    printArray(arr, n);

    int newSize = 0;
    char** res = removeStrings(arr, n, newSize);

    cout << "\nРезультирующий массив:\n";
    printArray(res, newSize);

    deleteArray(arr, n);
    deleteArray(res, newSize);

    return 0;
}
