#include <iostream>

using namespace std;

struct point1 {
    int key;
    point1* next;
};

struct point2 {
    int key;
    point2* next;
    point2* prev;
};

// --- Однонаправленный список ---

point1* make_list1(int n) {
    point1* first = NULL;
    point1* last = NULL;
    for (int i = 0; i < n; i++) {
        point1* p = new point1;
        cin >> p->key;
        p->next = NULL;
        if (first == NULL) {
            first = p;
            last = p;
        } else {
            last->next = p;
            last = p;
        }
    }
    return first;
}

void print_list1(point1* first) {
    if (first == NULL) {
        cout << "Список пустой" << endl;
        return;
    }
    point1* p = first;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

point1* add_begin1(point1* first, int val) {
    point1* p = new point1;
    p->key = val;
    p->next = first;
    return p;
}

point1* add_end1(point1* first, int val) {
    point1* p = new point1;
    p->key = val;
    p->next = NULL;
    if (first == NULL) return p;
    point1* cur = first;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = p;
    return first;
}

point1* add_index1(point1* first, int idx, int val) {
    if (idx <= 0 || first == NULL) {
        return add_begin1(first, val);
    }
    point1* cur = first;
    for (int i = 0; i < idx - 1 && cur->next != NULL; i++) {
        cur = cur->next;
    }
    point1* p = new point1;
    p->key = val;
    p->next = cur->next;
    cur->next = p;
    return first;
}

point1* add_before1(point1* first, int target, int val) {
    if (first == NULL) return NULL;
    if (first->key == target) {
        return add_begin1(first, val);
    }
    point1* cur = first;
    while (cur->next != NULL && cur->next->key != target) {
        cur = cur->next;
    }
    if (cur->next != NULL) {
        point1* p = new point1;
        p->key = val;
        p->next = cur->next;
        cur->next = p;
    }
    return first;
}

point1* add_after1(point1* first, int target, int val) {
    point1* cur = first;
    while (cur != NULL && cur->key != target) {
        cur = cur->next;
    }
    if (cur != NULL) {
        point1* p = new point1;
        p->key = val;
        p->next = cur->next;
        cur->next = p;
    }
    return first;
}

point1* del_k1(point1* first, int idx, int k) {
    if (first == NULL || k <= 0) return first;
    if (idx <= 0) {
        for (int i = 0; i < k && first != NULL; i++) {
            point1* temp = first;
            first = first->next;
            delete temp;
        }
        return first;
    }
    point1* cur = first;
    for (int i = 0; i < idx - 1 && cur->next != NULL; i++) {
        cur = cur->next;
    }
    for (int i = 0; i < k && cur->next != NULL; i++) {
        point1* temp = cur->next;
        cur->next = temp->next;
        delete temp;
    }
    return first;
}

point1* add_k1(point1* first, int idx, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cin >> val;
        first = add_index1(first, idx + i, val);
    }
    return first;
}

point1* sort_list1(point1* first) {
    point1* sorted = NULL;
    point1* cur = first;
    while (cur != NULL) {
        point1* next = cur->next;
        if (sorted == NULL || cur->key < sorted->key) {
            cur->next = sorted;
            sorted = cur;
        } else {
            point1* s = sorted;
            while (s->next != NULL && s->next->key < cur->key) {
                s = s->next;
            }
            cur->next = s->next;
            s->next = cur;
        }
        cur = next;
    }
    return sorted;
}

point1* clear_list1(point1* first) {
    while (first != NULL) {
        point1* temp = first;
        first = first->next;
        delete temp;
    }
    return NULL;
}

// --- Двунаправленный список ---

point2* make_list2(int n) {
    point2* first = NULL;
    point2* last = NULL;
    for (int i = 0; i < n; i++) {
        point2* p = new point2;
        cin >> p->key;
        p->next = NULL;
        p->prev = last;
        if (first == NULL) {
            first = p;
        } else {
            last->next = p;
        }
        last = p;
    }
    return first;
}

void print_list2(point2* first) {
    if (first == NULL) {
        cout << "Список пустой" << endl;
        return;
    }
    point2* p = first;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

point2* add_begin2(point2* first, int val) {
    point2* p = new point2;
    p->key = val;
    p->prev = NULL;
    p->next = first;
    if (first != NULL) {
        first->prev = p;
    }
    return p;
}

point2* add_end2(point2* first, int val) {
    point2* p = new point2;
    p->key = val;
    p->next = NULL;
    if (first == NULL) {
        p->prev = NULL;
        return p;
    }
    point2* cur = first;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = p;
    p->prev = cur;
    return first;
}

point2* add_index2(point2* first, int idx, int val) {
    if (idx <= 0 || first == NULL) {
        return add_begin2(first, val);
    }
    point2* cur = first;
    for (int i = 0; i < idx - 1 && cur->next != NULL; i++) {
        cur = cur->next;
    }
    point2* p = new point2;
    p->key = val;
    p->next = cur->next;
    p->prev = cur;
    if (cur->next != NULL) {
        cur->next->prev = p;
    }
    cur->next = p;
    return first;
}

point2* add_before2(point2* first, int target, int val) {
    point2* cur = first;
    while (cur != NULL && cur->key != target) {
        cur = cur->next;
    }
    if (cur == NULL) return first;
    if (cur == first) {
        return add_begin2(first, val);
    }
    point2* p = new point2;
    p->key = val;
    p->next = cur;
    p->prev = cur->prev;
    cur->prev->next = p;
    cur->prev = p;
    return first;
}

point2* add_after2(point2* first, int target, int val) {
    point2* cur = first;
    while (cur != NULL && cur->key != target) {
        cur = cur->next;
    }
    if (cur == NULL) return first;
    point2* p = new point2;
    p->key = val;
    p->prev = cur;
    p->next = cur->next;
    if (cur->next != NULL) {
        cur->next->prev = p;
    }
    cur->next = p;
    return first;
}

point2* del_k2(point2* first, int idx, int k) {
    if (first == NULL || k <= 0) return first;
    point2* cur = first;
    for (int i = 0; i < idx && cur != NULL; i++) {
        cur = cur->next;
    }
    for (int i = 0; i < k && cur != NULL; i++) {
        point2* next = cur->next;
        if (cur->prev != NULL) {
            cur->prev->next = cur->next;
        } else {
            first = cur->next;
        }
        if (cur->next != NULL) {
            cur->next->prev = cur->prev;
        }
        delete cur;
        cur = next;
    }
    return first;
}

point2* add_k2(point2* first, int idx, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cin >> val;
        first = add_index2(first, idx + i, val);
    }
    return first;
}

point2* sort_list2(point2* first) {
    point2* sorted = NULL;
    point2* cur = first;
    while (cur != NULL) {
        point2* next = cur->next;
        cur->prev = NULL;
        cur->next = NULL;
        if (sorted == NULL || cur->key < sorted->key) {
            cur->next = sorted;
            if (sorted != NULL) sorted->prev = cur;
            sorted = cur;
        } else {
            point2* s = sorted;
            while (s->next != NULL && s->next->key < cur->key) {
                s = s->next;
            }
            cur->next = s->next;
            if (s->next != NULL) s->next->prev = cur;
            s->next = cur;
            cur->prev = s;
        }
        cur = next;
    }
    return sorted;
}

point2* clear_list2(point2* first) {
    while (first != NULL) {
        point2* temp = first;
        first = first->next;
        delete temp;
    }
    return NULL;
}

int main() {
    int n, val, idx, target, k;

    cout << "=== ОДНОНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    cout << "Введите размер списка: ";
    cin >> n;
    cout << "Введите элементы: ";
    point1* list1 = make_list1(n);
    cout << "Исходный список: ";
    print_list1(list1);

    cout << "Добавить в начало (значение): ";
    cin >> val;
    list1 = add_begin1(list1, val);
    print_list1(list1);

    cout << "Добавить в конец (значение): ";
    cin >> val;
    list1 = add_end1(list1, val);
    print_list1(list1);

    cout << "Добавить по индексу (индекс, значение): ";
    cin >> idx >> val;
    list1 = add_index1(list1, idx, val);
    print_list1(list1);

    cout << "Добавить перед элементом (ключ, значение): ";
    cin >> target >> val;
    list1 = add_before1(list1, target, val);
    print_list1(list1);

    cout << "Добавить после элемента (ключ, значение): ";
    cin >> target >> val;
    list1 = add_after1(list1, target, val);
    print_list1(list1);

    cout << "Удалить k элементов с индекса (индекс, k): ";
    cin >> idx >> k;
    list1 = del_k1(list1, idx, k);
    print_list1(list1);

    cout << "Добавить k элементов с индекса (индекс, k): ";
    cin >> idx >> k;
    cout << "Введите " << k << " элементов: ";
    list1 = add_k1(list1, idx, k);
    print_list1(list1);

    list1 = sort_list1(list1);
    cout << "После сортировки вставками: ";
    print_list1(list1);

    list1 = clear_list1(list1);
    cout << "После удаления: ";
    print_list1(list1);

    cout << "\n=== ДВУНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    cout << "Введите размер списка: ";
    cin >> n;
    cout << "Введите элементы: ";
    point2* list2 = make_list2(n);
    cout << "Исходный список: ";
    print_list2(list2);

    cout << "Добавить в начало (значение): ";
    cin >> val;
    list2 = add_begin2(list2, val);
    print_list2(list2);

    cout << "Добавить в конец (значение): ";
    cin >> val;
    list2 = add_end2(list2, val);
    print_list2(list2);

    cout << "Добавить по индексу (индекс, значение): ";
    cin >> idx >> val;
    list2 = add_index2(list2, idx, val);
    print_list2(list2);

    cout << "Добавить перед элементом (ключ, значение): ";
    cin >> target >> val;
    list2 = add_before2(list2, target, val);
    print_list2(list2);

    cout << "Добавить после элемента (ключ, значение): ";
    cin >> target >> val;
    list2 = add_after2(list2, target, val);
    print_list2(list2);

    cout << "Удалить k элементов с индекса (индекс, k): ";
    cin >> idx >> k;
    list2 = del_k2(list2, idx, k);
    print_list2(list2);

    cout << "Добавить k элементов с индекса (индекс, k): ";
    cin >> idx >> k;
    cout << "Введите " << k << " элементов: ";
    list2 = add_k2(list2, idx, k);
    print_list2(list2);

    list2 = sort_list2(list2);
    cout << "После сортировки вставками: ";
    print_list2(list2);

    list2 = clear_list2(list2);
    cout << "После удаления: ";
    print_list2(list2);

    return 0;
}
