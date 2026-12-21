#include <iostream>
#include <fstream>
#include <windows.h>
#include <cstring>
using namespace std;

//структура узла двусвязного списка
struct Node {
    char *key;
    Node *next;
    Node *prev;
};

//функция создания узла
Node* makeNode(const char* s) {
    Node* p = new Node;
    p->key = new char[strlen(s) + 1];
    strcpy(p->key, s);
    p->next = NULL;
    p->prev = NULL;
    return p;
}
 
//добавление к элементов в конец списка
Node* addToEnd(Node* head, int K) {
    for (int i = 0; i < K; i++) {
        char buf[100];
        cout << "Введите ключ " << i + 1 << "-го элемента: ";
        cin >> buf;


        Node* p = makeNode(buf);
        if (head == NULL) {
            head = p;
        } else {
            Node* q = head;
            while (q->next != NULL) q = q->next;
            q->next = p;
            p->prev = q;
        }
    }
    return head;
}

//функция печати всего списка
void printList(Node* head) {
    if (head == NULL) {
        cout << "Список пустой" << endl;
        return;
    }
    cout << "Список: ";
    for (Node* p = head; p != NULL; p = p->next)
        cout << p->key << " ";
    cout << endl;
}

//запись списка файла
void saveToFile(Node* head, const char* filename) {
    ofstream f(filename);
    if (!f.is_open()) {
        cout << "Ошибка открытия файла для записи" << endl;
        return;
    }
    for (Node* p = head; p != NULL; p = p->next)
        f << p->key << endl;
    f.close();
    cout << "Список записан в файл " << filename << endl;
}


Node* destroyList(Node* head) {
    Node* p = head;
    while (p != NULL) {
        Node* q = p->next;
        delete[] p->key;
        delete p;
        p = q;
    }
    return NULL;
}


Node* loadFromFile(const char* filename) {
    ifstream f(filename);
    if (!f.is_open()) {
        cout << "Ошибка открытия файла для чтения" << endl;
        return NULL;
    }
    Node* head = NULL;
    Node* tail = NULL;
    char buf[100];


    while (f >> buf) {
        Node* p = makeNode(buf);
        if (head == NULL) {
            head = tail = p;
        } else {
            tail->next = p;
            p->prev = tail;
            tail = p;
        }
    }
    f.close();
    cout << "Список восстановлен из файла " << filename << endl;
    return head;
}


int main() {
    SetConsoleOutputCP(CP_UTF8);


    int n;
    cout << "Сколько элементов добавить в список? ";
    cin >> n;


    Node* head = NULL;
    head = addToEnd(head, n);
    printList(head);


    saveToFile(head, "list.txt");


    head = destroyList(head);
    printList(head);


    head = loadFromFile("list.txt");
    printList(head);


    head = destroyList(head);
    return 0;
}
