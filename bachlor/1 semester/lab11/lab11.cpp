#include <iostream>

using namespace std;

// --- Структуры данных ---

struct point1 {
    int key;
    point1* next;
};

struct point2 {
    int key;
    point2* next;
    point2* prev;
};

struct Queue {
    point1* head = NULL;
    point1* tail = NULL;
};

// ==========================================
// --- 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК (point1) ---
// ==========================================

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

// ==========================================
// --- 2. ДВУНАПРАВЛЕННЫЙ СПИСОК (point2) ---
// ==========================================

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

// ==========================================
// --- 3. СТЕК (строго LIFO) ---
// ==========================================

point1* push_stack(point1* top, int val) {
    point1* p = new point1;
    p->key = val;
    p->next = top;
    return p;
}

point1* pop_stack(point1* top, int& val) {
    if (top == NULL) {
        cout << "Стек пуст!" << endl;
        return NULL;
    }
    val = top->key;
    point1* temp = top;
    top = top->next;
    delete temp;
    return top;
}

point1* make_stack(int n) {
    point1* top = NULL;
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        top = push_stack(top, val);
    }
    return top;
}

void print_stack(point1* top) {
    if (top == NULL) {
        cout << "Список пустой" << endl;
        return;
    }
    point1* temp = NULL;
    int val;
    // Извлекаем элементы для печати и сохраняем во временный стек
    while (top != NULL) {
        top = pop_stack(top, val);
        cout << val << " ";
        temp = push_stack(temp, val);
    }
    cout << endl;
    // Возвращаем элементы обратно в исходный стек
    while (temp != NULL) {
        temp = pop_stack(temp, val);
        top = push_stack(top, val);
    }
}

point1* add_begin_stack(point1* top, int val) {
    return push_stack(top, val);
}

point1* add_end_stack(point1* top, int val) {
    point1* temp = NULL;
    int cur_val;
    while (top != NULL) {
        top = pop_stack(top, cur_val);
        temp = push_stack(temp, cur_val);
    }
    top = push_stack(top, val);
    while (temp != NULL) {
        temp = pop_stack(temp, cur_val);
        top = push_stack(top, cur_val);
    }
    return top;
}

point1* add_index_stack(point1* top, int idx, int val) {
    if (idx <= 0) return push_stack(top, val);
    point1* temp = NULL;
    int cur_val;
    int count = 0;
    while (top != NULL && count < idx) {
        top = pop_stack(top, cur_val);
        temp = push_stack(temp, cur_val);
        count++;
    }
    top = push_stack(top, val);
    while (temp != NULL) {
        temp = pop_stack(temp, cur_val);
        top = push_stack(top, cur_val);
    }
    return top;
}

point1* add_before_stack(point1* top, int target, int val) {
    point1* temp = NULL;
    int cur_val;
    bool found = false;
    while (top != NULL) {
        if (top->key == target) {
            found = true;
            break;
        }
        top = pop_stack(top, cur_val);
        temp = push_stack(temp, cur_val);
    }
    if (found) {
        top = push_stack(top, val);
    }
    while (temp != NULL) {
        temp = pop_stack(temp, cur_val);
        top = push_stack(top, cur_val);
    }
    return top;
}

point1* add_after_stack(point1* top, int target, int val) {
    point1* temp = NULL;
    int cur_val;
    bool found = false;
    while (top != NULL) {
        top = pop_stack(top, cur_val);
        temp = push_stack(temp, cur_val);
        if (cur_val == target) {
            found = true;
            break;
        }
    }
    if (found) {
        temp = push_stack(temp, val);
    }
    while (temp != NULL) {
        temp = pop_stack(temp, cur_val);
        top = push_stack(top, cur_val);
    }
    return top;
}

point1* del_k_stack(point1* top, int idx, int k) {
    if (top == NULL || k <= 0) return top;
    point1* temp = NULL;
    int cur_val;
    int count = 0;
    while (top != NULL && count < idx) {
        top = pop_stack(top, cur_val);
        temp = push_stack(temp, cur_val);
        count++;
    }
    for (int i = 0; i < k && top != NULL; i++) {
        top = pop_stack(top, cur_val);
    }
    while (temp != NULL) {
        temp = pop_stack(temp, cur_val);
        top = push_stack(top, cur_val);
    }
    return top;
}

point1* add_k_stack(point1* top, int idx, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cin >> val;
        top = add_index_stack(top, idx + i, val);
    }
    return top;
}

point1* sort_stack(point1* top) {
    point1* temp = NULL;
    int val;
    while (top != NULL) {
        top = pop_stack(top, val);
        while (temp != NULL && temp->key > val) {
            int temp_val;
            temp = pop_stack(temp, temp_val);
            top = push_stack(top, temp_val);
        }
        temp = push_stack(temp, val);
    }
    return temp;
}

point1* clear_stack(point1* top) {
    int val;
    while (top != NULL) {
        top = pop_stack(top, val);
    }
    return NULL;
}

// ==========================================
// --- 4. ОЧЕРЕДЬ (строго FIFO с O(1) ops) ---
// ==========================================

void enqueue(Queue& q, int val) {
    point1* p = new point1;
    p->key = val;
    p->next = NULL;
    if (q.head == NULL) {
        q.head = p;
        q.tail = p;
    } else {
        q.tail->next = p;
        q.tail = p;
    }
}

int dequeue(Queue& q) {
    if (q.head == NULL) {
        cout << "Очередь пуста!" << endl;
        return -1;
    }
    point1* temp = q.head;
    int val = temp->key;
    q.head = q.head->next;
    delete temp;
    if (q.head == NULL) q.tail = NULL;
    return val;
}

Queue make_queue(int n) {
    Queue q;
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        enqueue(q, val);
    }
    return q;
}

int get_queue_size(Queue& q) {
    int size = 0;
    int first_val = -1;
    if (q.head == NULL) return 0;
    
    // Подсчет размера с полным циклом проворачивания
    int temp_size = 0;
    Queue temp;
    while (q.head != NULL) {
        enqueue(temp, dequeue(q));
        temp_size++;
    }
    while (temp.head != NULL) {
        enqueue(q, dequeue(temp));
    }
    return temp_size;
}

void print_queue(Queue q) {
    if (q.head == NULL) {
        cout << "Список пустой" << endl;
        return;
    }
    int size = get_queue_size(q);
    for (int i = 0; i < size; i++) {
        int val = dequeue(q);
        cout << val << " ";
        enqueue(q, val);
    }
    cout << endl;
}

void add_begin_queue(Queue& q, int val) {
    int size = get_queue_size(q);
    enqueue(q, val);
    for (int i = 0; i < size; i++) {
        enqueue(q, dequeue(q));
    }
}

void add_end_queue(Queue& q, int val) {
    enqueue(q, val);
}

void add_index_queue(Queue& q, int idx, int val) {
    int size = get_queue_size(q);
    if (idx <= 0) {
        add_begin_queue(q, val);
        return;
    }
    if (idx >= size) {
        enqueue(q, val);
        return;
    }
    for (int i = 0; i < idx; i++) {
        enqueue(q, dequeue(q));
    }
    enqueue(q, val);
    for (int i = 0; i < size - idx; i++) {
        enqueue(q, dequeue(q));
    }
}

void add_before_queue(Queue& q, int target, int val) {
    int size = get_queue_size(q);
    bool inserted = false;
    for (int i = 0; i < size; i++) {
        int cur = dequeue(q);
        if (!inserted && cur == target) {
            enqueue(q, val);
            inserted = true;
        }
        enqueue(q, cur);
    }
}

void add_after_queue(Queue& q, int target, int val) {
    int size = get_queue_size(q);
    bool inserted = false;
    for (int i = 0; i < size; i++) {
        int cur = dequeue(q);
        enqueue(q, cur);
        if (!inserted && cur == target) {
            enqueue(q, val);
            inserted = true;
        }
    }
}

void del_k_queue(Queue& q, int idx, int k) {
    int size = get_queue_size(q);
    if (idx < 0) idx = 0;
    if (idx >= size || k <= 0) return;
    
    int items_to_delete = k;
    if (idx + k > size) items_to_delete = size - idx;

    for (int i = 0; i < idx; i++) {
        enqueue(q, dequeue(q));
    }
    for (int i = 0; i < items_to_delete; i++) {
        dequeue(q);
    }
    for (int i = 0; i < size - idx - items_to_delete; i++) {
        enqueue(q, dequeue(q));
    }
}

void add_k_queue(Queue& q, int idx, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cin >> val;
        add_index_queue(q, idx + i, val);
    }
}

void sort_queue(Queue& q) {
    int size = get_queue_size(q);
    if (size <= 1) return;

    for (int i = 0; i < size - 1; i++) {
        int min_val = dequeue(q);
        // За один проход находим минимальный среди не отсортированных
        for (int j = 1; j < size - i; j++) {
            int cur = dequeue(q);
            if (cur < min_val) {
                enqueue(q, min_val);
                min_val = cur;
            } else {
                enqueue(q, cur);
            }
        }
        enqueue(q, min_val);
    }
}

void clear_queue(Queue& q) {
    while (q.head != NULL) {
        dequeue(q);
    }
}

// ==========================================
// --- ДЕМОНСТРАЦИОННЫЕ ФУНКЦИИ ---
// ==========================================

void test_singly_linked_list() {
    int n, val, idx, target, k;
    cout << "\n=== ОДНОНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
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
}

void test_doubly_linked_list() {
    int n, val, idx, target, k;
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
}

void test_stack() {
    int n, val, idx, target, k;
    cout << "\n=== СТЕК (LIFO) ===" << endl;
    cout << "Введите размер стека: ";
    cin >> n;
    cout << "Введите элементы: ";
    point1* stack = make_stack(n);
    cout << "Исходный стек (вершина слева): ";
    print_stack(stack);

    cout << "Push в стек (значение): ";
    cin >> val;
    stack = push_stack(stack, val);
    print_stack(stack);

    int popped;
    stack = pop_stack(stack, popped);
    cout << "Pop из стека (извлечено: " << popped << "): ";
    print_stack(stack);

    cout << "Добавить в начало (значение): ";
    cin >> val;
    stack = add_begin_stack(stack, val);
    print_stack(stack);

    cout << "Добавить в конец (значение): ";
    cin >> val;
    stack = add_end_stack(stack, val);
    print_stack(stack);

    cout << "Добавить по индексу (индекс, значение): ";
    cin >> idx >> val;
    stack = add_index_stack(stack, idx, val);
    print_stack(stack);

    cout << "Добавить перед элементом (ключ, значение): ";
    cin >> target >> val;
    stack = add_before_stack(stack, target, val);
    print_stack(stack);

    cout << "Добавить после элемента (ключ, значение): ";
    cin >> target >> val;
    stack = add_after_stack(stack, target, val);
    print_stack(stack);

    cout << "Удалить k элементов с индекса (индекс, k): ";
    cin >> idx >> k;
    stack = del_k_stack(stack, idx, k);
    print_stack(stack);

    cout << "Добавить k элементов с индекса (индекс, k): ";
    cin >> idx >> k;
    cout << "Введите " << k << " элементов: ";
    stack = add_k_stack(stack, idx, k);
    print_stack(stack);

    stack = sort_stack(stack);
    cout << "После сортировки вставками: ";
    print_stack(stack);

    stack = clear_stack(stack);
    cout << "После удаления: ";
    print_stack(stack);
}

void test_queue() {
    int n, val, idx, target, k;
    cout << "\n=== ОЧЕРЕДЬ (FIFO) ===" << endl;
    cout << "Введите размер очереди: ";
    cin >> n;
    cout << "Введите элементы: ";
    Queue q = make_queue(n);
    cout << "Исходная очередь: ";
    print_queue(q);

    cout << "Enqueue в очередь (значение): ";
    cin >> val;
    enqueue(q, val);
    print_queue(q);

    int removed = dequeue(q);
    cout << "Dequeue из очереди (извлечено: " << removed << "): ";
    print_queue(q);

    cout << "Добавить в начало (значение): ";
    cin >> val;
    add_begin_queue(q, val);
    print_queue(q);

    cout << "Добавить в конец (значение): ";
    cin >> val;
    add_end_queue(q, val);
    print_queue(q);

    cout << "Добавить по индексу (индекс, значение): ";
    cin >> idx >> val;
    add_index_queue(q, idx, val);
    print_queue(q);

    cout << "Добавить перед элементом (ключ, значение): ";
    cin >> target >> val;
    add_before_queue(q, target, val);
    print_queue(q);

    cout << "Добавить после элемента (ключ, значение): ";
    cin >> target >> val;
    add_after_queue(q, target, val);
    print_queue(q);

    cout << "Удалить k элементов с индекса (индекс, k): ";
    cin >> idx >> k;
    del_k_queue(q, idx, k);
    print_queue(q);

    cout << "Добавить k элементов с индекса (индекс, k): ";
    cin >> idx >> k;
    cout << "Введите " << k << " элементов: ";
    add_k_queue(q, idx, k);
    print_queue(q);

    sort_queue(q);
    cout << "После сортировки вставками: ";
    print_queue(q);

    clear_queue(q);
    cout << "После удаления: ";
    print_queue(q);
}

// ==========================================
// --- ТОЧКА ВХОДА ---
// ==========================================

int main() {
    cout << "Что хотите посмотреть?" << endl;
    cout << "1. Однонаправленный список" << endl;
    cout << "2. Двунаправленный список" << endl;
    cout << "3. Стек" << endl;
    cout << "4. Очередь" << endl;
    cout << "5. Посмотреть все структуры по очереди" << endl;
    cout << "Выберите вариант (1-5): ";

    int choice;
    cin >> choice;

    switch (choice) {
        case 1:
            test_singly_linked_list();
            break;
        case 2:
            test_doubly_linked_list();
            break;
        case 3:
            test_stack();
            break;
        case 4:
            test_queue();
            break;
        case 5:
            test_singly_linked_list();
            test_doubly_linked_list();
            test_stack();
            test_queue();
            break;
        default:
            cout << "Неверный вариант." << endl;
            break;
    }

    return 0;
}