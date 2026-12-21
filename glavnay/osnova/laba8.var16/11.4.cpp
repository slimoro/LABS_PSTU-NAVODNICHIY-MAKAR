#include <iostream>
#include <cstring>
#include <windows.h>
using namespace std;

//структура узла двусвязного списка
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


Node* pushStack(Node* top, const char* s) {
    Node* p = makeNode(s);
    p->next = top;
    if (top != NULL) top->prev = p;
    p->prev = NULL;
    return p;
}


Node* popStack(Node* top, char* out) {
    if (top == NULL) {
        cout << "Стек пуст, pop невозможен" << endl;
        out[0] = '\0';
        return NULL;
    }
    strcpy(out, top->key);
    Node* newTop = top->next;
    if (newTop != NULL) newTop->prev = NULL;
    delete[] top->key;
    delete top;
    return newTop;
}


void printStack(Node* top) {
    if (top == NULL) {
        cout << "Стек пуст" << endl;
        return;
    }
    cout << "Стек (вершина -> низ): ";
    for (Node* p = top; p != NULL; p = p->next)
        cout << p->key << " ";
    cout << endl;
}


Node* thirdToTop(Node* top) {
    int count = 0;
    for (Node* p = top; p != NULL; p = p->next) count++;
    if (count < 3) {
        cout << "В стеке меньше 3 элементов" << endl;
        return top;
    }


    char a[100], b[100], c[100];


    top = popStack(top, a); // 1-й от вершины
    top = popStack(top, b); // 2-й от вершины
    top = popStack(top, c); // 3-й от вершины


    top = pushStack(top, b);
    top = pushStack(top, a);
    top = pushStack(top, c); // 3-й становится вершиной


    return top;
}


Node* destroyList(Node* head) {
    while (head != NULL) {
        Node* q = head->next;
        delete[] head->key;
        delete head;
        head = q;
    }
    return NULL;
}


int main() {
    SetConsoleOutputCP(CP_UTF8);


    int n;
    cout << "Сколько элементов добавить в стек? ";
    cin >> n;
    cout << endl;


    Node* stack = NULL;
    for (int i = 0; i < n; i++) {
        char buf[100];
        cout << "Введите элемент " << i + 1 << ": ";
        cin >> buf;
        cout << endl; // чтобы каждый ввод был с новой строки
        stack = pushStack(stack, buf);
    }


    cout << "\n До: ";
    printStack(stack);


    stack = thirdToTop(stack);


    cout << "После: ";
    printStack(stack);


    stack = destroyList(stack);
    return 0;
}

