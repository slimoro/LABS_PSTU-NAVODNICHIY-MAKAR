#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <clocale>
using namespace std;
#include <windows.h>



// ОЧЕРЕДЬ (связная, динамическая, ключ — строка)
struct Node {
    string key;
    Node* next;
    Node(string k) { key = k; next = nullptr; }
};

struct Queue {
    Node* front;   // начало 
    Node* rear;    // конец 
    int size;
    Queue() { front = nullptr; rear = nullptr; size = 0; }

    // ----- базовые операции -----
    void enqueue(string key);
    string dequeue();
    string head();
    bool isEmpty();

    // ----- 7 пунктов -----
    void pushBack(string key);                       // добавить в конец
    void pushFront(string key);                      // добавить в начало
    void insertBefore(string target, string key);    // вставить перед
    void insertAfter(string target, string key);     // вставить после
    void insertKAt(int index, int K);                // вставить K с индекса
    void removeKAt(int index, int K);                // удалить K с индекса
    void coutt();                                    // печать
    void printSort(vector<string>& sorted, vector<string>& current);
    void sortAscending();                            // сортировка по возрастанию
    void sortDescending();                           // сортировка по убыванию
    void destroy();                                  // уничтожение

    // ----- вариант 16 -----
    void deleteByKey(string target);                 // удалить все с ключом
    void addK(int K);                                // добавить K в конец

    // ----- лаба 11: файловые операции -----
    void save(string filename);                      // запись в файл
    void load(string filename);                      // восстановление из файла
};

void Queue::enqueue(string key) {
    Node* temp = new Node(key);
    if (rear == nullptr) {
        front = rear = temp;
    } else {
        rear->next = temp;
        rear = temp;
    }
    size++;
}

string Queue::dequeue() {
    if (front == nullptr) return "";
    Node* temp = front;
    string key = temp->key;
    front = front->next;
    if (front == nullptr) rear = nullptr;
    delete temp;
    size--;
    return key;
}

string Queue::head() {
    if (front == nullptr) return "";
    return front->key;
}

bool Queue::isEmpty() {
    return front == nullptr;
}

// ДОБАВЛЕНИЕ В КОНЕЦ (это и есть enqueue)
void Queue::pushBack(string key) {
    enqueue(key);
}
// ДОБАВЛЕНИЕ В НАЧАЛО (в голову очереди)
void Queue::pushFront(string key) {
    Node* temp = new Node(key);
    temp->next = front;
    if (front == nullptr) rear = temp;
    front = temp;
    size++;
}

// ВСТАВКА ПЕРЕД ЗАДАННЫМ ЭЛЕМЕНТОМ
void Queue::insertBefore(string target, string key) {
    if (front == nullptr) { cout << "Очередь пуста!\n"; return; }

    // если цель — первый элемент, вставляем в голову
    if (front->key == target) {
        pushFront(key);
        return;
    }

    Node* p = front;
    while (p->next != nullptr && p->next->key != target) p = p->next;

    if (p->next == nullptr) { cout << "Элемент не найден!\n"; return; }

    Node* temp = new Node(key);
    temp->next = p->next;
    p->next = temp;
    size++;
}

// ВСТАВКА ПОСЛЕ ЗАДАННОГО ЭЛЕМЕНТА
void Queue::insertAfter(string target, string key) {
    Node* p = front;
    while (p != nullptr && p->key != target) p = p->next;

    if (p == nullptr) { cout << "Элемент не найден!\n"; return; }

    Node* temp = new Node(key);
    temp->next = p->next;
    p->next = temp;

    if (p == rear) rear = temp;  // если вставили после хвоста — обновляем rear

    size++;
}

// ВСТАВКА K ЭЛЕМЕНТОВ С ИНДЕКСА
void Queue::insertKAt(int index, int K) {
    if (index < 0 || index > size || K < 0) {
        cout << "Ошибка!\n"; return;
    }
    if (K == 0) return;

    // Собираем очередь в вектор
    vector<string> v;
    while (!isEmpty()) v.push_back(dequeue());

    vector<string> newVals;
    for (int i = 0; i < K; i++) {
        string key;
        cout << "Элемент " << i + 1 << " из " << K << ": ";
        cin >> key;
        newVals.push_back(key);
    }


v.insert(v.begin() + index, newVals.begin(), newVals.end());

    for (string& s : v) enqueue(s);
}

// УДАЛЕНИЕ K ЭЛЕМЕНТОВ С ИНДЕКСА
void Queue::removeKAt(int index, int K) {
    if (index < 0 || index >= size || K < 0) {
        cout << "Ошибка!\n"; return;
    }
    if (K == 0) return;

    vector<string> v;
    while (!isEmpty()) v.push_back(dequeue());

    for (int i = 0; i < K && index < (int)v.size(); i++) {
        v.erase(v.begin() + index);
    }

    for (string& s : v) enqueue(s);
}

// ВАРИАНТ 16: УДАЛИТЬ ВСЕ С ЗАДАННЫМ ЗНАЧЕНИЕМ
void Queue::deleteByKey(string target) {
    if (isEmpty()) { cout << "Очередь пуста!\n"; return; }

    vector<string> v;
    while (!isEmpty()) v.push_back(dequeue());

    int removed = 0;
    vector<string> result;
    for (string& s : v) {
        if (s == target) removed++;
        else result.push_back(s);
    }

    for (string& s : result) enqueue(s);

    if (removed == 0) cout << "Элемент '" << target << "' не найден.\n";
    else cout << "Удалено элементов со значением '" << target << "': " << removed << "\n";
}

// ВАРИАНТ 16: ДОБАВИТЬ K ЭЛЕМЕНТОВ В КОНЕЦ
void Queue::addK(int K) {
    for (int i = 0; i < K; i++) {
        string key;
        cout << "Элемент " << i + 1 << " из " << K << ": ";
        cin >> key;
        enqueue(key);
    }
}

// ПЕЧАТЬ
void Queue::coutt() {
    if (front == nullptr) { cout << "Очередь пустая\n"; return; }
    for (Node* p = front; p != nullptr; p = p->next) cout << p->key << " ";
    cout << endl;
}

// СОРТИРОВКА ВСТАВКОЙ С ВИЗУАЛИЗАЦИЕЙ
void Queue::printSort(vector<string>& sorted, vector<string>& current) {
    cout << "Отсортировано: ";
    for (string& s : sorted) cout << s << " ";
    cout << "| Осталось: ";
    for (string& s : current) cout << s << " ";
    cout << endl;
}

void Queue::sortAscending() {
    if (size < 2) { cout << "Мало элементов!\n"; return; }

    vector<string> v;
    while (!isEmpty()) v.push_back(dequeue());

    cout << "\nСортировка по возрастанию:\n";

    vector<string> sorted;
    vector<string> remaining = v;

    while (!remaining.empty()) {
        string key = remaining.front();
        remaining.erase(remaining.begin());

        auto it = sorted.begin();
        while (it != sorted.end() && *it <= key) it++;
        sorted.insert(it, key);

        printSort(sorted, remaining);
    }

    for (string& s : sorted) enqueue(s);
}

void Queue::sortDescending() {
    if (size < 2) { cout << "Мало элементов!\n"; return; }

    vector<string> v;
    while (!isEmpty()) v.push_back(dequeue());

    cout << "\nСортировка по убыванию:\n";

    vector<string> sorted;
    vector<string> remaining = v;

    while (!remaining.empty()) {
        string key = remaining.front();
        remaining.erase(remaining.begin());

        auto it = sorted.begin();
        while (it != sorted.end() && *it >= key) it++;
        sorted.insert(it, key);

        printSort(sorted, remaining);
    }

    for (string& s : sorted) enqueue(s);
}

// УНИЧТОЖЕНИЕ
void Queue::destroy() {
    while (front != nullptr) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
    size = 0;
}

// ЗАПИСЬ В ФАЙЛ
void Queue::save(string filename) {
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Не удалось открыть файл!\n"; return; }
    for (Node* p = front; p != nullptr; p = p->next)
        fout << p->key << "\n";
    fout.close();
    cout << "Очередь записана в " << filename << endl;
}
// ВОССТАНОВЛЕНИЕ ИЗ ФАЙЛА
void Queue::load(string filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Не удалось открыть файл!\n"; return; }
    destroy();

    string key;
    while (getline(fin, key)) {
        if (!key.empty()) enqueue(key);
    }
    fin.close();

    cout << "Очередь восстановлена из " << filename << endl;
}
int main() {
    SetConsoleOutputCP(CP_UTF8);
    Queue q;

    // 1. создание очереди 
    int n;
    cout << "Сколько элементов в очереди? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        string key;
        cout << "Элемент


" << i + 1 << ": ";
        cin >> key;
        q.enqueue(key);
    }
    cout << "Исходная очередь: ";
    q.coutt();

    //  2. добавление в начало / конец 
    string key, target;
    cout << "\npushFront (в начало), значение: ";
    cin >> key;
    q.pushFront(key);
    cout << "pushFront(" << key << "): ";
    q.coutt();

    cout << "pushBack (в конец), значение: ";
    cin >> key;
    q.pushBack(key);
    cout << "pushBack(" << key << "): ";
    q.coutt();

    //  3. вставка перед / после 
    cout << "insertBefore, заданный элемент и новый: ";
    cin >> target >> key;
    q.insertBefore(target, key);
    cout << "insertBefore(" << target << ", " << key << "): ";
    q.coutt();

    cout << "insertAfter, заданный элемент и новый: ";
    cin >> target >> key;
    q.insertAfter(target, key);
    cout << "insertAfter(" << target << ", " << key << "): ";
    q.coutt();

    //  4. insertKAt / removeKAt 
    int idx, k;
    cout << "insertKAt, индекс и K: ";
    cin >> idx >> k;
    q.insertKAt(idx, k);
    cout << "insertKAt(" << idx << ", " << k << "): ";
    q.coutt();

    cout << "removeKAt, индекс и K: ";
    cin >> idx >> k;
    q.removeKAt(idx, k);
    cout << "removeKAt(" << idx << ", " << k << "): ";
    q.coutt();

    //  5. вариант 16: удалить все с заданным значением 
    cout << "\nВариант 16: значение для удаления: ";
    cin >> target;
    q.deleteByKey(target);
    cout << "После удаления значения '" << target << "': ";
    q.coutt();

    //  6. вариант 16: добавить K в конец 
    cout << "Сколько элементов добавить в конец? ";
    cin >> k;
    q.addK(k);
    cout << "После addK(" << k << "): ";
    q.coutt();

    //  7. сортировка с визуализацией 
    q.sortAscending();
    cout << "По возрастанию: ";
    q.coutt();

    q.sortDescending();
    cout << "По убыванию: ";
    q.coutt();

    // 8. запись в файл 
    q.save("queue.txt");

    //  9. уничтожение + печать 
    q.destroy();
    cout << "После уничтожения: ";
    q.coutt();

    //  10. восстановление из файла 
    q.load("queue.txt");
    cout << "После восстановления: ";
    q.coutt();

    //  11.  уничтожение
    q.destroy();
    cout << "Программа завершена.\n";

    return 0;
}