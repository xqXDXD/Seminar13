#include <iostream>
#include <vector>
#include <string>
#include <utility>
using namespace std;

struct Letter {
    char key;
    int position;
};

void selection(vector<Letter>& a, int& count) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) {
            count++;
            if (a[j].key < a[m].key) m = j;
        }
        if (m != i) swap(a[i], a[m]);
    }
}

void bubble(vector<Letter>& a, int& count) {
    for (int end = int(a.size()) - 1; end > 0; end--) {
        bool changed = false;
        for (int i = 0; i < end; i++) {
            count++;
            if (a[i].key > a[i + 1].key) {
                swap(a[i], a[i + 1]);
                changed = true;
            }
        }
        if (!changed) break;
    }
}

void mergeSort(vector<Letter>& a, int l, int r, int& count) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(a, l, mid, count);
    mergeSort(a, mid + 1, r, count);
    vector<Letter> temp;
    int i = l, j = mid + 1;
    while (i <= mid && j <= r) {
        count++;
        if (a[i].key <= a[j].key) temp.push_back(a[i++]);
        else temp.push_back(a[j++]);
    }
    while (i <= mid) temp.push_back(a[i++]);
    while (j <= r) temp.push_back(a[j++]);
    for (int k = l; k <= r; k++) a[k] = temp[k - l];
}

void quickSort(vector<Letter>& a, int l, int r, int& count) {
    if (l >= r) return;
    char pivot = a[r].key;
    int i = l;
    for (int j = l; j < r; j++) {
        count++;
        if (a[j].key < pivot) {
            swap(a[i], a[j]);
            i++;
        }
    }
    swap(a[i], a[r]);
    quickSort(a, l, i - 1, count);
    quickSort(a, i + 1, r, count);
}

void printResult(string name, const vector<Letter>& a, int count) {
    cout << name << ": ";
    for (Letter x : a) cout << x.key << x.position << ' ';
    cout << " Сравнений: " << count << '\n';
}

int main() {
    string word = "EXAMPLE";
    vector<Letter> original;
    for (int i = 0; i < int(word.size()); i++)
        original.push_back({word[i], i + 1});
    cout << "Исходное слово EXAMPLE. Цифра означает исходную позицию.\n";
    vector<Letter> a = original;
    int count = 0;
    selection(a, count);
    printResult("Выбором", a, count);
    a = original;
    count = 0;
    bubble(a, count);
    printResult("Пузырьковая", a, count);
    a = original;
    count = 0;
    mergeSort(a, 0, int(a.size()) - 1, count);
    printResult("Слиянием", a, count);
    a = original;
    count = 0;
    quickSort(a, 0, int(a.size()) - 1, count);
    printResult("Быстрая", a, count);
    return 0;
}
