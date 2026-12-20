#include <iostream>
#include <cstring>
#include <windows.h>
using namespace std;


struct Node {
    char *key;      
    Node *next;      
    Node *prev;      
};


// 1. Создание пустого списка
Node* createList() {
    return NULL;
}


// Создание одного узла
Node* makeNode(const char* s) {
    Node* p = new Node;
    p->key = new char[strlen(s) + 1];
    strcpy(p->key, s);
    p->next = NULL;
    p->prev = NULL;
    return p;
}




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
            while (q->next != NULL)    
                q = q->next;
            q->next = p;              
            p->prev = q;              
        }
    }
    return head;
}


int main() {
     SetConsoleOutputCP(CP_UTF8);


    Node* head = createList();
    printList(head);                  


    int K;
    cout << "Сколько элементов добавить в конец? ";
    cin >> K;


    head = addToEnd(head, K);
    printList(head);


    return 0;
}
