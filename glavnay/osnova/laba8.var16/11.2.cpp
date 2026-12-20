#include <iostream>
#include <cstring>
#include <windows.h>
using namespace std;


struct Node {
    char *key;
    Node *next;
    Node *prev;
};


Node* makeNode(const char* s) {
    Node* p = new Node;
    p->key = new char[strlen(s) + 1];
    strcpy(p->key, s);
    p->next = NULL;
    p->prev = NULL;
    return p;
}


void addToEnd(Node*& head, const char* s) {
    Node* p = makeNode(s);
    if (head == NULL) {
        head = p;
    } else {
        Node* q = head;
        while (q->next != NULL) q = q->next;
        q->next = p;
        p->prev = q;
    }
}


void printList(Node* head) {
    if (head == NULL) { cout << "Список пустой" << endl; return; }
    cout << "Список: ";
    for (Node* p = head; p != NULL; p = p->next)
        cout << p->key << " ";
    cout << endl;
}


Node* deleteByKey(Node* head, const char* key) {
    Node* p = head;


    // Поиск элемента по ключу
    while (p != NULL && strcmp(p->key, key) != 0)
        p = p->next;


    if (p == NULL) {
        cout << "Элемент с ключом \"" << key << "\" не найден" << endl;
        return head;
    }


    // Если элемент единственный
    if (p->prev == NULL && p->next == NULL) {
        head = NULL;
    } else {
        if (p->prev != NULL) p->prev->next = p->next;
        else head = p->next;


        if (p->next != NULL) p->next->prev = p->prev;
    }


    delete[] p->key;
    delete p;
    cout << "Элемент \"" << key << "\" удалён" << endl;
    return head;
}


int main() {
    SetConsoleOutputCP(CP_UTF8);


    Node* head = NULL;
    addToEnd(head, "1");
    addToEnd(head, "2");
    addToEnd(head, "3");
    printList(head);


    char key[100];
    cout << "Введите ключ для удаления: ";
    cin >> key;


    head = deleteByKey(head, key);
    printList(head);


    return 0;
}
