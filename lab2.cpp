#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

void printArray(const vector<int>& a) {
    for (int value : a) {
        cout << value << ' ';
    }
    cout << '\n';
}

void fillRandom(vector<int>& a) {
    srand(static_cast<unsigned>(time(nullptr)));
    for (int& value : a) {
        value = rand() % 100 + 1;
    }
}

void fillManual(vector<int>& a) {
    cout << "Введите " << a.size() << " элементов массива:\n";
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        cin >> a[i];
    }
}

void bubbleSort(vector<int>& a, int& swaps) {
    swaps = 0;
    for (size_t i = 0; i < a.size() - 1; ++i) {
        for (size_t j = 0; j < a.size() - i - 1; ++j) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                ++swaps;
            }
        }
    }
}

void shakerSort(vector<int>& a, int& swaps) {
    swaps = 0;
    int left = 0;
    int right = static_cast<int>(a.size()) - 1;

    while (left < right) {
        bool changed = false;

        for (int i = left; i < right; ++i) {
            if (a[i] > a[i + 1]) {
                swap(a[i], a[i + 1]);
                ++swaps;
                changed = true;
            }
        }

        if (!changed) {
            break;
        }

        --right;
        changed = false;

        for (int i = right; i > left; --i) {
            if (a[i - 1] > a[i]) {
                swap(a[i - 1], a[i]);
                ++swaps;
                changed = true;
            }
        }

        if (!changed) {
            break;
        }

        ++left;
    }
}

void oddEvenSort(vector<int>& a, int& swaps) {
    swaps = 0;
    bool sorted = false;

    while (!sorted) {
        sorted = true;

        for (size_t i = 1; i + 1 < a.size(); i += 2) {
            if (a[i] > a[i + 1]) {
                swap(a[i], a[i + 1]);
                ++swaps;
                sorted = false;
            }
        }

        for (size_t i = 0; i + 1 < a.size(); i += 2) {
            if (a[i] > a[i + 1]) {
                swap(a[i], a[i + 1]);
                ++swaps;
                sorted = false;
            }
        }
    }
}

void combSort(vector<int>& a, int& swaps) {
    swaps = 0;
    int gap = static_cast<int>(a.size());
    bool swapped = true;

    while (gap > 1 || swapped) {
        if (gap > 1) {
            gap = static_cast<int>(gap / 1.3f);
            if (gap < 1) {
                gap = 1;
            }
        }

        swapped = false;
        for (int i = 0; i + gap < static_cast<int>(a.size()); ++i) {
            if (a[i] > a[i + gap]) {
                swap(a[i], a[i + gap]);
                ++swaps;
                swapped = true;
            }
        }
    }
}

int main() {
    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    if (n <= 0) {
        cout << "Размер массива должен быть положительным!\n";
        return 1;
    }

    vector<int> a(n);

    int choice;
    cout << "Выберите способ заполнения массива:\n";
    cout << "1 - вручную\n";
    cout << "2 - случайно\n";
    cin >> choice;

    if (choice == 1) {
        fillManual(a);
    } else if (choice == 2) {
        fillRandom(a);
    } else {
        cout << "Некорректный выбор.\n";
        return 1;
    }

    cout << "Исходный массив: ";
    printArray(a);

    vector<int> bubble = a;
    vector<int> shaker = a;
    vector<int> oddEven = a;
    vector<int> comb = a;

    int swaps = 0;

    bubbleSort(bubble, swaps);
    cout << "После сортировки пузырьком: ";
    printArray(bubble);
    cout << "Количество перестановок: " << swaps << '\n' << '\n';

    shakerSort(shaker, swaps);
    cout << "После шейкерной сортировки: ";
    printArray(shaker);
    cout << "Количество перестановок: " << swaps << '\n' << '\n';

    oddEvenSort(oddEven, swaps);
    cout << "После сортировки парное-непарное: ";
    printArray(oddEven);
    cout << "Количество перестановок: " << swaps << '\n' << '\n';

    combSort(comb, swaps);
    cout << "После сортировки гребёнкой: ";
    printArray(comb);
    cout << "Количество перестановок: " << swaps << '\n';

    return 0;
}