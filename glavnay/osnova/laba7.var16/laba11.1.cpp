#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    char key[50];
    Node* next;
    Node* prev;
};

Node* first = NULL;
Node* last = NULL;

void add(char* s) {
    Node* p = new Node;
    strcpy(p->key, s);
    p->next = NULL;
    p->prev = last;
    if (last == NULL) first = p;
    else last->next = p;
    last = p;
}

void create(int n) {
    char s[50];
    for (int i = 0; i < n; i++) {
        cout << "Ключ " << i + 1 << ": ";
        cin >> s;
        add(s);
    }
}

int main() {
    int n;
    cout << "Сколько элементов: ";
    cin >> n;
    create(n);
    for (Node* p = first; p != NULL; p = p->next)
        cout << p->key << " ";
    cout << endl;
}