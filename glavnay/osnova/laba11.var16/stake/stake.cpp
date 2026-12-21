#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <clocale>
#include <windows.h>



using namespace std;
struct Node {
    string key;
    Node* next;
    Node(string k) { key = k; next = nullptr; }
};

struct Stack {
    Node* top;
    int size;
    Stack() { top = nullptr; size = 0; }

    void push(string key);
    string pop();
    string peek();
    bool isEmpty();

    void pushBack(string key);                       // добавить в конец (дно)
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

void Stack::push(string key) {
    Node* temp = new Node(key);
    temp->next = top;
    top = temp;
    size++;
}

string Stack::pop() {
    if (top == nullptr) return "";
    Node* temp = top;
    string key = temp->key;
    top = top->next;
    delete temp;
    size--;
    return key;
}

string Stack::peek() {
    if (top == nullptr) return "";
    return top->key;
}

bool Stack::isEmpty() {
    return top == nullptr;
}

// ДОБАВЛЕНИЕ В КОНЕЦ (В ДНО)
void Stack::pushBack(string key) {
    vector<string> v;
    while (!isEmpty()) v.push_back(pop());
    v.push_back(key);
    for (int i = v.size() - 1; i >= 0; i--) push(v[i]);
}

// ВСТАВКА ПЕРЕД ЗАДАННЫМ ЭЛЕМЕНТОМ
void Stack::insertBefore(string target, string key) {
    vector<string> v;
    while (!isEmpty()) v.push_back(pop());

    int found = -1;
    for (int i = 0; i < (int)v.size(); i++) {
        if (v[i] == target) { found = i; break; }
    }

    if (found == -1) {
        cout << "Элемент не найден!\n";
        for (int i = v.size() - 1; i >= 0; i--) push(v[i]);
        return;
    }

    v.insert(v.begin() + found, key);

    for (int i = v.size() - 1; i >= 0; i--) push(v[i]);
}

// ВСТАВКА ПОСЛЕ ЗАДАННОГО ЭЛЕМЕНТА

void Stack::insertAfter(string target, string key) {
    vector<string> v;
    while (!isEmpty()) v.push_back(pop());

    int found = -1;
    for (int i = 0; i < (int)v.size(); i++) {
        if (v[i] == target) { found = i; break; }
    }

    if (found == -1) {
        cout << "Элемент не найден!\n";
        for (int i = v.size() - 1; i >= 0; i--) push(v[i]);
        return;
    }

    v.insert(v.begin() + found + 1, key);

    for (int i = v.size() - 1; i >= 0; i--) push(v[i]);
}

// ВСТАВКА K ЭЛЕМЕНТОВ С ИНДЕКСА

void Stack::insertKAt(int index, int K) {
    if (index < 0 || index > size || K < 0) {
        cout << "Ошибка!\n"; return;
    }
    if (K == 0) return;

    vector<string> v;
    while (!isEmpty()) v.push_back(pop());

    vector<string> newVals;
    for (int i = 0; i < K; i++) {
        string key;
        cout << "Элемент " << i + 1 << " из " << K << ": ";
        cin >> key;
        newVals.push_back(key);
    }

    v.insert(v.begin() + index, newVals.begin(), newVals.end());

    for (int i = v.size() - 1; i >= 0; i--) push(v[i]);
}

// УДАЛЕНИЕ K ЭЛЕМЕНТОВ С ИНДЕКСА
void Stack::removeKAt(int index, int K) {
    if (index < 0 || index >= size || K < 0) {
        cout << "Ошибка!\n"; return;
    }
    if (K == 0) return;

    vector<string> v;
    while (!isEmpty()) v.push_back(pop());

    for (int i = 0; i < K && index < (int)v.size(); i++) {


v.erase(v.begin() + index);
    }

    for (int i = v.size() - 1; i >= 0; i--) push(v[i]);
}

// ВАРИАНТ 16: УДАЛИТЬ ВСЕ С ЗАДАННЫМ ЗНАЧЕНИЕМ
void Stack::deleteByKey(string target) {
    if (isEmpty()) { cout << "Стек пуст!\n"; return; }

    vector<string> v;
    while (!isEmpty()) v.push_back(pop());

    int removed = 0;
    vector<string> result;
    for (string& s : v) {
        if (s == target) removed++;
        else result.push_back(s);
    }

    for (int i = result.size() - 1; i >= 0; i--) push(result[i]);

    if (removed == 0) cout << "Элемент '" << target << "' не найден.\n";
    else cout << "Удалено элементов со значением '" << target << "': " << removed << "\n";
}

// ВАРИАНТ 16: ДОБАВИТЬ K ЭЛЕМЕНТОВ В КОНЕЦ (ДНО)
void Stack::addK(int K) {
    for (int i = 0; i < K; i++) {
        string key;
        cout << "Элемент " << i + 1 << " из " << K << ": ";
        cin >> key;
        pushBack(key);
    }
}

// ПЕЧАТЬ
void Stack::coutt() {
    if (top == nullptr) { cout << "Стек пустой\n"; return; }
    for (Node* p = top; p != nullptr; p = p->next) cout << p->key << " ";
    cout << endl;
}

// СОРТИРОВКА ВСТАВКОЙ С ВИЗУАЛИЗАЦИЕЙ
void Stack::printSort(vector<string>& sorted, vector<string>& current) {
    cout << "Отсортировано: ";
    for (string& s : sorted) cout << s << " ";
    cout << "| Осталось: ";
    for (string& s : current) cout << s << " ";
    cout << endl;
}

void Stack::sortAscending() {
    if (size < 2) { cout << "Мало элементов!\n"; return; }

    vector<string> v;
    while (!isEmpty()) v.push_back(pop());

    cout << "\nСортировка по возрастанию:\n";

    vector<string> sorted;
    vector<string> remaining = v;

    while (!remaining.empty()) {
        string key = remaining.back();
        remaining.pop_back();

        auto it = sorted.begin();
        while (it != sorted.end() && *it <= key) it++;
        sorted.insert(it, key);

        printSort(sorted, remaining);
    }

    for (int i = sorted.size() - 1; i >= 0; i--) push(sorted[i]);
}

void Stack::sortDescending() {
    if (size < 2) { cout << "Мало элементов!\n"; return; }

    vector<string> v;
    while (!isEmpty()) v.push_back(pop());

    cout << "\nСортировка по убыванию:\n";

    vector<string> sorted;
    vector<string> remaining = v;

    while (!remaining.empty()) {
        string key = remaining.back();
        remaining.pop_back();

        auto it = sorted.begin();
        while (it != sorted.end() && *it >= key) it++;
        sorted.insert(it, key);

        printSort(sorted, remaining);
    }

    for (int i = sorted.size() - 1; i >= 0; i--) push(sorted[i]);
}

// УНИЧТОЖЕНИЕ

void Stack::destroy() {
    while (top != nullptr) {
        Node* temp = top;
        top = top->next;
        delete temp;
    }
    size = 0;
}

// ЗАПИСЬ В ФАЙЛ
void Stack::save(string filename) {
    ofstream fout(filename);
    if (!fout.is_open()) { cout << "Не удалось открыть файл!\n"; return; }
    for (Node* p = top; p != nullptr; p = p->next)
        fout << p->key << "\n";
    fout.close();
    cout << "Стек записан в " << filename << endl;
}

// ВОССТАНОВЛЕНИЕ ИЗ ФАЙЛА
void Stack::load(string filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cout << "Не удалось открыть файл!\n"; return; }
    destroy();

    vector<string> v;
    string key;
    while (getline(fin, key)) {
        if (!key.empty()) v.push_back(key);
    }
    fin.close();
    for (int i = v.size() - 1; i >= 0; i--) push(v[i]);

    cout << "Стек восстановлен из " << filename << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Stack st;

    //  1. создание стека 
    int n;
    cout << "Сколько элементов в стеке? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        string key;
        cout << "Элемент " << i + 1 << ": ";
        cin >> key;
        st.push(key);
    }
    cout << "Исходный стек: ";
    st.coutt();

    // 2. добавление в начало (вершину) / конец (дно) 
    string key, target;
    cout << "\npush (в вершину), значение: ";
    cin >> key;
    st.push(key);
    cout << "push(" << key << "): ";
    st.coutt();


cout << "pushBack (в дно), значение: ";
    cin >> key;
    st.pushBack(key);
    cout << "pushBack(" << key << "): ";
    st.coutt();

    //  3. вставка перед / после 
    cout << "insertBefore, заданный элемент и новый: ";
    cin >> target >> key;
    st.insertBefore(target, key);
    cout << "insertBefore(" << target << ", " << key << "): ";
    st.coutt();

    cout << "insertAfter, заданный элемент и новый: ";
    cin >> target >> key;
    st.insertAfter(target, key);
    cout << "insertAfter(" << target << ", " << key << "): ";
    st.coutt();

    //  4. insertKAt / removeKAt
    int idx, k;
    cout << "insertKAt, индекс и K: ";
    cin >> idx >> k;
    st.insertKAt(idx, k);
    cout << "insertKAt(" << idx << ", " << k << "): ";
    st.coutt();

    cout << "removeKAt, индекс и K: ";
    cin >> idx >> k;
    st.removeKAt(idx, k);
    cout << "removeKAt(" << idx << ", " << k << "): ";
    st.coutt();

    //  5. вариант 16: удалить все с заданным значением 
    cout << "\nВариант 16: значение для удаления: ";
    cin >> target;
    st.deleteByKey(target);
    cout << "После удаления значения '" << target << "': ";
    st.coutt();

    //  6. вариант 16: добавить K в конец (дно) 
    cout << "Сколько элементов добавить в конец? ";
    cin >> k;
    st.addK(k);
    cout << "После addK(" << k << "): ";
    st.coutt();

    //  7. сортировка с визуализацией 
    st.sortAscending();
    cout << "По возрастанию: ";
    st.coutt();

    st.sortDescending();
    cout << "По убыванию: ";
    st.coutt();

    //  8. запись в файл 
    st.save("stack.txt");

    // ===== 9. уничтожение + печать 
    st.destroy();
    cout << "После уничтожения: ";
    st.coutt();

    //  10. восстановление из файла
    st.load("stack.txt");
    cout << "После восстановления: ";
    st.coutt();

    //  11.уничтожение 
    st.destroy();
    cout << "Программа завершена.\n";

    return 0;
}