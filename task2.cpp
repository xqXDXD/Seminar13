#include <iostream>
#include <utility>
using namespace std;

struct Node {
    int value;
    Node* next;
};

long long selectionSort(Node* head) {
    long long count = 0;
    for (Node* i = head; i != nullptr; i = i->next) {
        Node* minimum = i;
        for (Node* j = i->next; j != nullptr; j = j->next) {
            count++;
            if (j->value < minimum->value) minimum = j;
        }
        if (minimum != i) swap(i->value, minimum->value);
    }
    return count;
}

void clearList(Node* head) {
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    int n;
    cout << "Введите длину списка и его элементы:\n";
    if (!(cin >> n) || n < 0) return 1;
    Node* head = nullptr;
    Node* tail = nullptr;
    for (int i = 0; i < n; i++) {
        int x;
        if (!(cin >> x)) {
            clearList(head);
            return 1;
        }
        Node* node = new Node{x, nullptr};
        if (tail) tail->next = node;
        else head = node;
        tail = node;
    }
    long long count = selectionSort(head);
    cout << "После сортировки: ";
    for (Node* p = head; p; p = p->next) cout << p->value << ' ';
    cout << "\nСравнений: " << count << '\n';
    clearList(head);
    return 0;
}
