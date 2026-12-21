#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
using namespace std;
#include <windows.h>

// ОДНОНАПРАВЛЕННЫЙ СПИСОК
struct Node {
    string key;
    Node* next;
    Node(string k) { key = k; next = nullptr; }
};

struct List {
    Node* head;
    List() { head = nullptr; }

    void pushBack(string key);
    void pushFront(string key);
    void insertBefore(string target, string key);
    void insertAfter(string target, string key);
    void insertK(int index, int K);
    void eraseK(int index, int K);
    void deleteByKey(string target);
    void addK(int K);
    void coutt();
    void printSort(Node* sorted, Node* current);
    void sortAscending();
    void sortDescending();
    void save(string filename);
    void load(string filename);
    void destroy();
};

void List::pushBack(string key) {
    Node* temp = new Node(key);
    if (head == nullptr) { head = temp; return; }
    Node* p = head;
    while (p->next != nullptr) p = p->next;
    p->next = temp;
}

void List::pushFront(string key) {
    Node* temp = new Node(key);
    temp->next = head;
    head = temp;
}

void List::insertBefore(string target, string key) {
    if (head == nullptr) { cout << "Список пуст!\n"; return; }
    if (head->key == target) { pushFront(key); return; }
    Node* p = head;
    while (p->next != nullptr && p->next->key != target) p = p->next;
    if (p->next == nullptr) { cout << "Элемент не найден!\n"; return; }
    Node* temp = new Node(key);
    temp->next = p->next;
    p->next = temp;
}

void List::insertAfter(string target, string key) {
    Node* p = head;
    while (p != nullptr && p->key != target) p = p->next;
    if (p == nullptr) { cout << "Элемент не найден!\n"; return; }
    Node* temp = new Node(key);
    temp->next = p->next;
    p->next = temp;
}

void List::insertK(int index, int K) {
    if (index < 1 || K < 0) { cout << "Ошибка!\n"; return; }
    if (K == 0) return;
    Node** position = &head;
    for (int i = 1; i < index; i++) {
        if ( (*position) == nullptr) { cout << "Неверный индекс!\n"; return; }
        position = &(( (*position))->next);
    }
    for (int i = 0; i < K; i++) {
        string key;
        cout << "Элемент " << i + 1 << " из " << K << ": ";
        cin >> key;
        Node* temp = new Node(key);
        temp->next = (*position);
         (*position) = temp;
        position = &(temp->next);
    }
}

void List::eraseK(int index, int K) {
    if (index < 1 || K < 0) { cout << "Ошибка!\n"; return; }
    if (K == 0) return;
    Node** position = &head;
    for (int i = 1; i < index; i++) {
        if ( (*position) == nullptr) { cout << "Неверный индекс!\n"; return; }
        position = &(( (*position))->next);
    }
    for (int i = 0; i < K &&  (*position) != nullptr; i++) {
        Node* temp =  (*position);
         (*position) = temp->next;
        delete temp;
    }
}

void List::deleteByKey(string target) {
    if (head == nullptr) { cout << "Список пуст!\n"; return; }
    int removed = 0;
    while (head != nullptr && head->key == target) {
        Node* temp = head;
        head = head->next;
        delete temp;
        removed++;
    }
    Node* p = head;
    while (p != nullptr && p->next != nullptr) {
        if (p->next->key == target) {
            Node* victim = p->next;
            p->next = victim->next;
            delete victim;
            removed++;
        } else p = p->next;
    }
    if (removed == 0) cout << "Элемент '" << target << "' не найден.\n";
    else cout << "Удалено элементов со значением '" << target << "': " << removed << "\n";
}

void List::addK(int K) {
    for (int i = 0; i < K; i++) {
        string key;
        cout << "Элемент " << i + 1 << " из " << K << ": ";
        cin >> key;
        pushBack(key);
    }
}

void List::coutt() {
    if (head == nullptr) { cout << "Список пустой\n"; return; }
    for (Node* p = head; p != nullptr; p = p->next) cout << p->key << " ";
    cout << endl;
}

void List::printSort(Node* sorted, Node* current) {
    for (Node* p = sorted; p != nullptr; p = p->next) cout << p->key << " ";
    cout << "| ";
    for (Node* p = current; p


!= nullptr; p = p->next) cout << p->key << " ";
    cout << endl;
}

void List::sortAscending() {
    if (head == nullptr || head->next == nullptr) {
        cout << "Мало элементов!\n"; return;
    }
    Node* sorted = head;
    Node* current = head->next;
    sorted->next = nullptr;
    cout << "\nСортировка по возрастанию:\n";
    printSort(sorted, current);
    while (current != nullptr) {
        Node* next = current->next;
        if (current->key < sorted->key) {
            current->next = sorted;
            sorted = current;
        } else {
            Node* p = sorted;
            while (p->next != nullptr && p->next->key <= current->key)
                p = p->next;
            current->next = p->next;
            p->next = current;
        }
        printSort(sorted, next);
        current = next;
    }
    head = sorted;
}

void List::sortDescending() {
    if (head == nullptr || head->next == nullptr) {
        cout << "Мало элементов!\n"; return;
    }
    Node* sorted = head;
    Node* current = head->next;
    sorted->next = nullptr;
    cout << "\nСортировка по убыванию:\n";
    printSort(sorted, current);
    while (current != nullptr) {
        Node* next = current->next;
        if (current->key > sorted->key) {
            current->next = sorted;
            sorted = current;
        } else {
            Node* p = sorted;
            while (p->next != nullptr && p->next->key >= current->key)
                p = p->next;
            current->next = p->next;
            p->next = current;
        }
        printSort(sorted, next);
        current = next;
    }
    head = sorted;
}

void List::save(string filename) {
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Не удалось открыть файл!\n"; return; }
    for (Node* p = head; p != nullptr; p = p->next)
        fout << p->key << "\n";
    fout.close();
    cout << "Список записан в " << filename << endl;
}

void List::load(string filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Не удалось открыть файл!\n"; return; }
    destroy();
    string key;
    while (getline(fin, key)) {
        if (!key.empty()) pushBack(key);
    }
    fin.close();
    cout << "Список восстановлен из " << filename << endl;
}

void List::destroy() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// ДВУНАПРАВЛЕННЫЙ СПИСОК
struct DNode {
    string key;
    DNode* next;
    DNode* prev;
    DNode(string k) { key = k; next = nullptr; prev = nullptr; }
};

struct DoubleList {
    DNode* head;
    DNode* tail;
    DoubleList() { head = nullptr; tail = nullptr; }

    void pushBack(string key);
    void pushFront(string key);
    void insertBefore(string target, string key);
    void insertAfter(string target, string key);
    void insertK(int index, int K);
    void eraseK(int index, int K);
    void deleteByKey(string target);
    void addK(int K);
    void coutt();
    void printSort(DNode* sorted, DNode* current);
    void sortAscending();
    void sortDescending();
    void save(string filename);
    void load(string filename);
    void destroy();
};

void DoubleList::pushBack(string key) {
    DNode* temp = new DNode(key);
    if (head == nullptr) { head = tail = temp; return; }
    tail->next = temp;
    temp->prev = tail;
    tail = temp;
}

void DoubleList::pushFront(string key) {
    DNode* temp = new DNode(key);
    temp->next = head;
    if (head != nullptr) head->prev = temp;
    else tail = temp;
    head = temp;
}

void DoubleList::insertBefore(string target, string key) {
    DNode* p = head;
    while (p != nullptr && p->key != target) p = p->next;
    if (p == nullptr) { cout << "Элемент не найден!\n"; return; }
    DNode* temp = new DNode(key);
    temp->next = p;
    temp->prev = p->prev;
    if (p->prev != nullptr) p->prev->next = temp;
    else head = temp;
    p->prev = temp;
}

void DoubleList::insertAfter(string target, string key) {
    DNode* p = head;
    while (p != nullptr && p->key != target) p = p->next;
    if (p == nullptr) { cout <<


"Элемент не найден!\n"; return; }
    DNode* temp = new DNode(key);
    temp->prev = p;
    temp->next = p->next;
    if (p->next != nullptr) p->next->prev = temp;
    else tail = temp;
    p->next = temp;
}

void DoubleList::insertK(int index, int K) {
    if (index < 1 || K < 0) { cout << "Ошибка!\n"; return; }
    if (K == 0) return;
    DNode* cur = head;
    int i = 1;
    while (cur != nullptr && i < index) { cur = cur->next; i++; }
    for (int k = 0; k < K; k++) {
        string key;
        cout << "Элемент " << k + 1 << " из " << K << ": ";
        cin >> key;
        DNode* temp = new DNode(key);
        if (cur == nullptr) {
            if (tail == nullptr) { head = tail = temp; }
            else { tail->next = temp; temp->prev = tail; tail = temp; }
        } else {
            temp->next = cur;
            temp->prev = cur->prev;
            if (cur->prev != nullptr) cur->prev->next = temp;
            else head = temp;
            cur->prev = temp;
        }
    }
}

void DoubleList::eraseK(int index, int K) {
    if (index < 1 || K < 0) { cout << "Ошибка!\n"; return; }
    DNode* cur = head;
    int i = 1;
    while (cur != nullptr && i < index) { cur = cur->next; i++; }
    if (cur == nullptr) { cout << "Элемент не найден!\n"; return; }
    for (int k = 0; k < K && cur != nullptr; k++) {
        DNode* next = cur->next;
        if (cur->prev != nullptr) cur->prev->next = next;
        else head = next;
        if (next != nullptr) next->prev = cur->prev;
        else tail = cur->prev;
        delete cur;
        cur = next;
    }
}

void DoubleList::deleteByKey(string target) {
    if (head == nullptr) { cout << "Список пуст!\n"; return; }
    int removed = 0;
    DNode* p = head;
    while (p != nullptr) {
        if (p->key == target) {
            DNode* next = p->next;
            if (p->prev != nullptr) p->prev->next = p->next;
            else head = p->next;
            if (p->next != nullptr) p->next->prev = p->prev;
            else tail = p->prev;
            delete p;
            removed++;
            p = next;
        } else p = p->next;
    }
    if (removed == 0) cout << "Элемент '" << target << "' не найден.\n";
    else cout << "Удалено элементов со значением '" << target << "': " << removed << "\n";
}

void DoubleList::addK(int K) {
    for (int i = 0; i < K; i++) {
        string key;
        cout << "Элемент " << i + 1 << " из " << K << ": ";
        cin >> key;
        pushBack(key);
    }
}

void DoubleList::coutt() {
    if (head == nullptr) { cout << "Список пустой\n"; return; }
    for (DNode* p = head; p != nullptr; p = p->next) cout << p->key << " ";
    cout << endl;
}

void DoubleList::printSort(DNode* sorted, DNode* current) {
    for (DNode* p = sorted; p != nullptr; p = p->next) cout << p->key << " ";
    cout << "| ";
    for (DNode* p = current; p != nullptr; p = p->next) cout << p->key << " ";
    cout << endl;
}

void DoubleList::sortAscending() {
    if (head == nullptr || head->next == nullptr) {
        cout << "Мало элементов!\n"; return;
    }
    DNode* sorted = head;
    DNode* current = head->next;
    sorted->next = nullptr;
    cout << "\nСортировка по возрастанию:\n";
    printSort(sorted, current);
    while (current != nullptr) {
        DNode* next = current->next;
        current->next = nullptr;
        current->prev = nullptr;
        if (current->key < sorted->key) {
            current->next = sorted;
            sorted->prev = current;
            sorted = current;
        } else {
            DNode* p = sorted;
            while (p->next != nullptr && p->next->key <= current->key)
                p = p->next;
            current->next = p->next;
            current->prev = p;
            if (p->next != nullptr) p->next->prev = current;
            p->next = current;
        }
        printSort(sorted, next);
        current = next;
    }
    head = sorted;
    head->prev = nullptr;
    tail = head;
    while (tail->next != nullptr) tail = tail->next;
}

void DoubleList::sortDescending() {
    if (head == nullptr || head->next == nullptr) {


cout << "Мало элементов!\n"; return;
    }
    DNode* sorted = head;
    DNode* current = head->next;
    sorted->next = nullptr;
    cout << "\nСортировка по убыванию:\n";
    printSort(sorted, current);
    while (current != nullptr) {
        DNode* next = current->next;
        current->next = nullptr;
        current->prev = nullptr;
        if (current->key > sorted->key) {
            current->next = sorted;
            sorted->prev = current;
            sorted = current;
        } else {
            DNode* p = sorted;
            while (p->next != nullptr && p->next->key >= current->key)
                p = p->next;
            current->next = p->next;
            current->prev = p;
            if (p->next != nullptr) p->next->prev = current;
            p->next = current;
        }
        printSort(sorted, next);
        current = next;
    }
    head = sorted;
    head->prev = nullptr;
    tail = head;
    while (tail->next != nullptr) tail = tail->next;
}

void DoubleList::save(string filename) {
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Не удалось открыть файл!\n"; return; }
    for (DNode* p = head; p != nullptr; p = p->next)
        fout << p->key << "\n";
    fout.close();
    cout << "Список записан в " << filename << endl;
}

void DoubleList::load(string filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Не удалось открыть файл!\n"; return; }
    destroy();
    string key;
    while (getline(fin, key)) {
        if (!key.empty()) pushBack(key);
    }
    fin.close();
    cout << "Список восстановлен из " << filename << endl;
}

void DoubleList::destroy() {
    while (head != nullptr) {
        DNode* temp = head;
        head = head->next;
        delete temp;
    }
    head = tail = nullptr;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    //  ОДНОНАПРАВЛЕННЫЙ СПИСОК 
    
    List list;

    // 1. создание списка
    int n;
    cout << "Сколько элементов в списке? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        string key;
        cout << "Элемент " << i + 1 << ": ";
        cin >> key;
        list.pushBack(key);
    }
    cout << "Исходный: ";
    list.coutt();

    // 2. добавление: в начало / в конец
    string key, target;
    cout << "\npushFront, значение: ";
    cin >> key;
    list.pushFront(key);
    cout << "pushFront(" << key << "): ";
    list.coutt();

    cout << "pushBack, значение: ";
    cin >> key;
    list.pushBack(key);
    cout << "pushBack(" << key << "): ";
    list.coutt();

    // 3. вставка перед / после
    cout << "insertBefore, заданный элемент и новый: ";
    cin >> target >> key;
    list.insertBefore(target, key);
    cout << "insertBefore(" << target << ", " << key << "): ";
    list.coutt();

    cout << "insertAfter, заданный элемент и новый: ";
    cin >> target >> key;
    list.insertAfter(target, key);
    cout << "insertAfter(" << target << ", " << key << "): ";
    list.coutt();

    // 4. insertK / eraseK
    int idx, k;
    cout << "insertK, индекс и K: ";
    cin >> idx >> k;
    list.insertK(idx, k);
    cout << "insertK(" << idx << ", " << k << "): ";
    list.coutt();

    cout << "eraseK, индекс и K: ";
    cin >> idx >> k;
    list.eraseK(idx, k);
    cout << "eraseK(" << idx << ", " << k << "): ";
    list.coutt();

    // 5. вариант 16: удалить все с заданным значением
    cout << "\nВариант 16: значение для удаления: ";
    cin >> target;
    list.deleteByKey(target);
    cout << "После удаления значения '" << target << "': ";
    list.coutt();

    // 6. вариант 16: добавить K в конец
    cout << "Сколько элементов добавить в конец? ";
    cin >> k;
    list.addK(k);
    cout << "После addK(" << k << "): ";
    list.coutt();

    // 7. сортировка с визуализацией
    list.sortAscending();
    cout << "По возрастанию: ";
    list.coutt();

    list.sortDescending();
    cout << "По убыванию: ";
    list.coutt();

    // 8. запись в файл
    list.save("slist.txt");

    // 9. уничтожение + печать
    list.destroy();
    cout << "После уничтожения: ";
    list.coutt();

    // 10.


//восстановление из файла
    list.load("slist.txt");
    cout << "После восстановления: ";
    list.coutt();

    // 11.  уничтожение
    list.destroy();
    cout << "Однонаправленный список завершён.\n";

    //  ДВУНАПРАВЛЕННЫЙ СПИСОК 
    DoubleList dlist;

    // 1. создание списка
    cout << "Сколько элементов в списке? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        string key;
        cout << "Элемент " << i + 1 << ": ";
        cin >> key;
        dlist.pushBack(key);
    }
    cout << "Исходный: ";
    dlist.coutt();

    // 2. добавление: в начало / в конец
    cout << "\npushFront, значение: ";
    cin >> key;
    dlist.pushFront(key);
    cout << "pushFront(" << key << "): ";
    dlist.coutt();

    cout << "pushBack, значение: ";
    cin >> key;
    dlist.pushBack(key);
    cout << "pushBack(" << key << "): ";
    dlist.coutt();

    // 3. вставка перед / после
    cout << "insertBefore, заданный элемент и новый: ";
    cin >> target >> key;
    dlist.insertBefore(target, key);
    cout << "insertBefore(" << target << ", " << key << "): ";
    dlist.coutt();

    cout << "insertAfter, заданный элемент и новый: ";
    cin >> target >> key;
    dlist.insertAfter(target, key);
    cout << "insertAfter(" << target << ", " << key << "): ";
    dlist.coutt();

    // 4. insertK / eraseK
    cout << "insertK, индекс и K: ";
    cin >> idx >> k;
    dlist.insertK(idx, k);
    cout << "insertK(" << idx << ", " << k << "): ";
    dlist.coutt();

    cout << "eraseK, индекс и K: ";
    cin >> idx >> k;
    dlist.eraseK(idx, k);
    cout << "eraseK(" << idx << ", " << k << "): ";
    dlist.coutt();

    // 5. вариант 16: удалить все с заданным значением
    cout << "\nВариант 16: значение для удаления: ";
    cin >> target;
    dlist.deleteByKey(target);
    cout << "После удаления значения '" << target << "': ";
    dlist.coutt();

    // 6. вариант 16: добавить K в конец
    cout << "Сколько элементов добавить в конец? ";
    cin >> k;
    dlist.addK(k);
    cout << "После addK(" << k << "): ";
    dlist.coutt();

    // 7. сортировка с визуализацией
    dlist.sortAscending();
    cout << "По возрастанию: ";
    dlist.coutt();

    dlist.sortDescending();
    cout << "По убыванию: ";
    dlist.coutt();

    // 8. запись в файл
    dlist.save("dlist.txt");

    // 9. уничтожение + печать
    dlist.destroy();
    cout << "После уничтожения: ";
    dlist.coutt();

    // 10. восстановление из файла
    dlist.load("dlist.txt");
    cout << "После восстановления: ";
    dlist.coutt();

    // 11.  уничтожение
    dlist.destroy();
    cout << "Двунаправленный список завершён.\n";

    cout << "\nПрограмма завершена.\n";
    return 0;
}

