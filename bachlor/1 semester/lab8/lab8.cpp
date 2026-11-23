#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>

using namespace std;

struct State {
    char name[100];
    char language[100];
    char currency[100];
    double rate;
};

void read_line(char* buf, int size) {
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\r\n")] = '\0';
}

void read_state(State &s) {
    char buf[100];
    cout << "  Название: " << flush;
    read_line(s.name, 100);
    cout << "  Гос. язык: " << flush;
    read_line(s.language, 100);
    cout << "  Валюта: " << flush;
    read_line(s.currency, 100);
    cout << "  Курс к $: " << flush;
    read_line(buf, 100);
    s.rate = atof(buf);
}

void print_file(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        cout << "Ошибка открытия файла для чтения\n";
        return;
    }

    State s;
    int i = 1;
    cout << "\n--- Список государств ---\n";
    while (fread(&s, sizeof(State), 1, f) == 1) {
        cout << i++ << ". " << s.name << " | Язык: " << s.language
             << " | Валюта: " << s.currency << " | Курс к $: " << s.rate << "\n";
    }
    if (ferror(f)) {
        cout << "Ошибка чтения файла\n";
    }
    cout << "-------------------------\n";
    fclose(f);
}

void create_file(const char* filename) {
    FILE* f = fopen(filename, "wb");
    if (!f) {
        cout << "Ошибка создания файла\n";
        return;
    }

    char buf[100];
    cout << "Сколько записей ввести (не менее 5): " << flush;
    read_line(buf, 100);
    int n = atoi(buf);

    for (int i = 0; i < n; i++) {
        State s;
        cout << "Запись " << i + 1 << ":\n";
        read_state(s);
        if (fwrite(&s, sizeof(State), 1, f) != 1 || ferror(f)) {
            cout << "Ошибка записи в файл\n";
            fclose(f);
            return;
        }
    }

    fclose(f);
}

int find_by_name(const char* filename, const char* target_name) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        cout << "Ошибка открытия файла для поиска\n";
        return -1;
    }

    State s;
    int idx = 0;
    while (fread(&s, sizeof(State), 1, f) == 1) {
        if (strcmp(s.name, target_name) == 0) {
            fclose(f);
            return idx;
        }
        idx++;
    }

    fclose(f);
    return -1;
}

void delete_by_name(const char* filename, const char* del_name) {
    int pos = find_by_name(filename, del_name);
    if (pos == -1) {
        cout << "Элемент с таким названием не найден.\n";
        return;
    }

    FILE* f = fopen(filename, "rb");
    if (!f) {
        cout << "Ошибка открытия файла\n";
        return;
    }

    FILE* tmp = fopen("temp.dat", "wb");
    if (!tmp) {
        cout << "Ошибка создания временного файла\n";
        fclose(f);
        return;
    }

    State s;
    int idx = 0;
    while (fread(&s, sizeof(State), 1, f) == 1) {
        if (idx != pos) {
            if (fwrite(&s, sizeof(State), 1, tmp) != 1 || ferror(tmp)) {
                cout << "Ошибка записи во временный файл\n";
                fclose(f);
                fclose(tmp);
                return;
            }
        }
        idx++;
    }

    fclose(f);
    fclose(tmp);

    remove(filename);
    rename("temp.dat", filename);
    cout << "Элемент удален.\n";
}

void append_two(const char* filename) {
    FILE* f = fopen(filename, "ab");
    if (!f) {
        cout << "Ошибка открытия файла для добавления\n";
        return;
    }

    cout << "\nДобавление 2 элементов в конец:\n";
    for (int i = 0; i < 2; i++) {
        State s;
        cout << "Новая запись " << i + 1 << ":\n";
        read_state(s);
        if (fwrite(&s, sizeof(State), 1, f) != 1 || ferror(f)) {
            cout << "Ошибка дозаписи в файл\n";
            fclose(f);
            return;
        }
    }

    fclose(f);
}

int main() {
    const char* filename = "states.dat";

    create_file(filename);
    print_file(filename);

    char name_to_del[100];
    cout << "\nВведите название для удаления: " << flush;
    read_line(name_to_del, 100);
    delete_by_name(filename, name_to_del);
    print_file(filename);

    append_two(filename);
    print_file(filename);

    return 0;
}
