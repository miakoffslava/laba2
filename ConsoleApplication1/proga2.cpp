#define NOMINMAX
#include <iostream>
#include <iomanip>
#include <random>
#include <chrono>
#include <cmath>
#include <climits>
#include <limits>
#include <string>
#include <cstdlib>
#include <vector>
using namespace std;
using namespace chrono;

const int N = 100;
const int MIN_VAL = -99;
const int MAX_VAL = 99;
const int REP_SORT = 1000;
const int REP_SCAN = 100000;
const int REP_FAST = 1000000;
const int REP_SWAP = 100000;

typedef void (*SortFunc)(int*, int);

int readInt(const string& prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) return v;
        if (cin.eof()) {
            cout << "\nВвод завершён.\n";
            exit(0);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Нужно целое число от " << lo << " до " << hi << ". Попробуйте ещё раз.\n";
    }
}

void printArray(const int* arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << setw(5) << arr[i];
        if ((i + 1) % 10 == 0) cout << "\n";
    }
    if (n % 10 != 0) cout << "\n";
}

void copyArray(const int* src, int* dst, int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

bool isSorted(const int* arr, int n) {
    for (int i = 1; i < n; i++)
        if (arr[i - 1] > arr[i]) return false;
    return true;
}

template <typename F>
double avgNs(int reps, F f) {
    auto t1 = steady_clock::now();
    for (int r = 0; r < reps; r++) f();
    auto t2 = steady_clock::now();
    return duration_cast<nanoseconds>(t2 - t1).count() / (double)reps;
}

void gnomeSort(int* arr, int n) {
    int g = 0;
    while (g < n) {
        if (g == 0 || arr[g] >= arr[g - 1]) {
            g++;
        }
        else {
            swap(arr[g], arr[g - 1]);
            g--;
        }
    }
}

void insertionSort(int* arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[minIdx]) minIdx = j;
        if (minIdx != i) swap(arr[i], arr[minIdx]);
    }
}

void cocktailSort(int* arr, int n) {
    int left = 0, right = n - 1;
    bool swapped = true;
    while (swapped&& left < right) {
        swapped = false;
        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                swap(arr[i], arr[i + 1]);
                swapped = true;
            }
        }
        right--;
        for (int i = right; i > left; i--) {
            if (arr[i - 1] > arr[i]) {
                swap(arr[i - 1], arr[i]);
                swapped = true;
            }
        }
        left++;
    }
}

void mergeRange(int* arr, int* tmp, int l, int m, int r) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        if (arr[i] <= arr[j]) tmp[k++] = arr[i++];
        else tmp[k++] = arr[j++];
    }
    while (i <= m) tmp[k++] = arr[i++];
    while (j <= r) tmp[k++] = arr[j++];
    for (k = l; k <= r; k++) arr[k] = tmp[k];
}

void mergeSortRec(int* arr, int* tmp, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSortRec(arr, tmp, l, m);
    mergeSortRec(arr, tmp, m + 1, r);
    mergeRange(arr, tmp, l, m, r);
}

void mergeSort(int* arr, int n) {
    int tmp[N];
    mergeSortRec(arr, tmp, 0, n - 1);
}

void findMinMax(const int* arr, int n, int& mn, int& mx) {
    mn = mx = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > mx) mx = arr[i];
        if (arr[i] < mn) mn = arr[i];
    }
}

int findAll(const int* arr, int n, int x, int* idx) {
    int c = 0;
    for (int i = 0; i < n; i++)
        if (arr[i] == x) idx[c++] = i;
    return c;
}

int lowerBound(const int* arr, int n, int x) {
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (arr[m] < x) l = m + 1;
        else r = m;
    }
    return l;
}

int upperBound(const int* arr, int n, int x) {
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (arr[m] <= x) l = m + 1;
        else r = m;
    }
    return l;
}

int binarySearch(const int* arr, int n, int x) {
    int l = 0, h = n - 1;
    while (l <= h) {
        int mid = l + (h - l) / 2;
        if (arr[mid] == x) return mid;
        if (arr[mid] < x) l = mid + 1;
        else h = mid - 1;
    }
    return -1;
}

int linearSearch(const int* arr, int n, int x) {
    for (int i = 0; i < n; i++)
        if (arr[i] == x) return i;
    return -1;
}

int countLess(const int* arr, int n, int x) {
    int c = 0;
    for (int i = 0; i < n; i++)
        if (arr[i] < x) c++;
    return c;
}

int countGreater(const int* arr, int n, int x) {
    int c = 0;
    for (int i = 0; i < n; i++)
        if (arr[i] > x) c++;
    return c;
}

void printIndices(const int* idx, int cnt) {
    if (cnt == 0) {
        cout << "таких элементов нет";
        return;
    }
    for (int i = 0; i < cnt; i++) cout << idx[i] << " ";
}

void createArray(int* a, mt19937& gen) {
    cout << "1 СОЗДАНИЕ МАССИВА" << endl;
    int mode = readInt("Если 1 - будет случайно, если 2 - вручную напишите: ", 1, 2);
    if (mode == 1) {
        uniform_int_distribution<int> d(MIN_VAL, MAX_VAL);
        for (int i = 0; i < N; i++) a[i] = d(gen);
        cout << "Массив успешно сгенерирован" << endl;
    }
    else {
        cout << "Введите " << N << " целых чисел от " << MIN_VAL << " до " << MAX_VAL
            << " (через пробел или по одному):" << endl;
        for (int i = 0; i < N; i++) a[i] = readInt("", MIN_VAL, MAX_VAL);
    }
    cout << endl;
}

void rebuildSorted(const int* a, int* s) {
    copyArray(a, s, N);
    mergeSort(s, N);
}

void runSorts(const int* a) {
    cout << "3 СОРТИРОВКИ: ЗАМЕР ВРЕМЕНИ" << endl;
    struct Item {
        const char* name;
        SortFunc f;
    };
    const Item items[] = {
        { "Вставками        O(n^2)    ", insertionSort },
        { "Выбором          O(n^2)    ", selectionSort },
        { "Шейкерная        O(n^2)    ", cocktailSort },
        { "Гномья           O(n^2)    ", gnomeSort },
        { "Слиянием         O(n log n)", mergeSort }
    };
    int t[N];
    volatile int sink = 0;

    cout << "Время усреднено по " << REP_SORT << " запускам." << endl;
    cout << "Копирование 100 чисел входит в замер." << endl << endl;

    for (const Item& it : items) {
        double ns = avgNs(REP_SORT, [&]() {
            copyArray(a, t, N);
            it.f(t, N);
            sink = t[0];
            });
        cout << it.name << ": " << ns << " нс (" << ns / 1000.0 << " мкс), "
            << (isSorted(t, N) ? "порядок верный" : "ОШИБКА СОРТИРОВКИ") << endl;
    }
    cout << endl;
}

void taskMinMax(const int* a, const int* s) {
    cout << "4 МАКСИМУМ И МИНИМУМ" << endl;
    volatile int sink = 0;
    int mn, mx;

    findMinMax(a, N, mn, mx);
    double tU = avgNs(REP_SCAN, [&]() {
        int lo, hi;
        findMinMax(a, N, lo, hi);
        sink = lo + hi;
        });
    cout << "Неотсортированный массив: минимум = " << mn << ", максимум = " << mx << endl;
    cout << "Время поиска: " << tU << " нс" << endl;

    const volatile int* vs = s;
    double tS = avgNs(REP_FAST, [&]() { sink = vs[0] + vs[N - 1]; });
    cout << "Отсортированный массив:   минимум = " << s[0] << ", максимум = " << s[N - 1] << endl;
    cout << "Время поиска (крайние элементы): " << tS << " нс" << endl << endl;
}

void taskAverage(const int* a, const int* s) {
    cout << "5 СРЕДНЕЕ МАКСИМУМА И МИНИМУМА, ПОИСК СОВПАДЕНИЙ" << endl;
    volatile int sink = 0;
    int avg = (int)round((s[0] + s[N - 1]) / 2.0);
    cout << "Минимум = " << s[0] << ", максимум = " << s[N - 1] << endl;
    cout << "Среднее (округлённое) = " << avg << endl << endl;

    int idx[N];
    int cnt = findAll(a, N, avg, idx);
    double tU = avgNs(REP_SCAN, [&]() { sink = findAll(a, N, avg, idx); });

    cout << "Неотсортированный массив" << endl;
    cout << "  Индексы: ";
    printIndices(idx, cnt);
    cout << endl << "  Количество: " << cnt << endl;
    cout << "  Время поиска: " << tU << " нс" << endl << endl;

    int lo = lowerBound(s, N, avg);
    int hi = upperBound(s, N, avg);
    int cntS = hi - lo;
    for (int i = 0; i < cntS; i++) idx[i] = lo + i;
    double tS = avgNs(REP_FAST, [&]() { sink = upperBound(s, N, avg) - lowerBound(s, N, avg); });

    cout << "Отсортированный массив" << endl;
    cout << "  Индексы: ";
    printIndices(idx, cntS);
    cout << endl << "  Количество: " << cntS << endl;
    cout << "  Время поиска: " << tS << " нс" << endl << endl;
}

void taskLessGreater(const int* a, const int* s) {
    cout << "6 КОЛИЧЕСТВО ЭЛЕМЕНТОВ МЕНЬШЕ A И БОЛЬШЕ B" << endl;
    volatile int sink = 0;
    int a_val = readInt("Введите число a: ", INT_MIN, INT_MAX);
    int b_val = readInt("Введите число b: ", INT_MIN, INT_MAX);
    cout << endl;

    int lessBin = lowerBound(s, N, a_val);
    int lessLin = countLess(a, N, a_val);
    double tLessBin = avgNs(REP_FAST, [&]() { sink = lowerBound(s, N, a_val); });
    double tLessLin = avgNs(REP_SCAN, [&]() { sink = countLess(a, N, a_val); });

    int greBin = N - upperBound(s, N, b_val);
    int greLin = countGreater(a, N, b_val);
    double tGreBin = avgNs(REP_FAST, [&]() { sink = N - upperBound(s, N, b_val); });
    double tGreLin = avgNs(REP_SCAN, [&]() { sink = countGreater(a, N, b_val); });

    cout << "Элементов, меньших " << a_val << ": " << lessBin << endl;
    if (lessBin != lessLin) cout << "  ОШИБКА: подсчёты не совпали" << endl;
    cout << "  Бинарный (отсорт.): " << tLessBin << " нс" << endl;
    cout << "  Линейный (неотсорт.): " << tLessLin << " нс" << endl << endl;

    cout << "Элементов, больших " << b_val << ": " << greBin << endl;
    if (greBin != greLin) cout << "  ОШИБКА: подсчёты не совпали" << endl;
    cout << "  Бинарный (отсорт.): " << tGreBin << " нс" << endl;
    cout << "  Линейный (неотсорт.): " << tGreLin << " нс" << endl << endl;
}

void taskSearch(const int* a, const int* s) {
    cout << "7 БИНАРНЫЙ ПОИСК И ЛИНЕЙНЫЙ ПЕРЕБОР" << endl;
    volatile int sink = 0;
    int x = readInt("Введите число для поиска: ", INT_MIN, INT_MAX);
    cout << endl;

    int ib = binarySearch(s, N, x);
    int il = linearSearch(a, N, x);
    double tB = avgNs(REP_FAST, [&]() { sink = binarySearch(s, N, x); });
    double tL = avgNs(REP_FAST, [&]() { sink = linearSearch(a, N, x); });

    cout << "Бинарный поиск (на отсорт.): ";
    if (ib == -1) cout << "числа нет в массиве";
    else cout << "число найдено, индекс " << ib;
    cout << endl << "  Время: " << tB << " нс" << endl;

    cout << "Линейный поиск (на неотсорт.): ";
    if (il == -1) cout << "числа нет в массиве";
    else cout << "число найдено, индекс " << il;
    cout << endl << "  Время: " << tL << " нс" << endl;

    if (tB > 0) cout << "Линейный поиск медленнее бинарного в " << tL / tB << " раз" << endl;
    cout << endl;
}

void taskSwap(int* a) {
    cout << "8 ОБМЕН ДВУХ ЭЛЕМЕНТОВ ПО ИНДЕКСАМ" << endl;
    int i1 = readInt("Введите индекс первого элемента (от 0 до " + to_string(N - 1) + "): ", 0, N - 1);
    int i2 = readInt("Введите индекс второго элемента (от 0 до " + to_string(N - 1) + "): ", 0, N - 1);

    int t[N];
    copyArray(a, t, N);
    volatile int* vt = t;
    double ns = avgNs(REP_SWAP, [&]() {
        swap(vt[i1], vt[i2]);
        });

    swap(a[i1], a[i2]);
    cout << "Время одного обмена: " << ns << " нс (усреднено по " << REP_SWAP << " обменам)" << endl;
    cout << "Массив после обмена:" << endl;
    printArray(a, N);
    cout << endl;
}

vector<int> findModes(const int* arr, int n, int& freq) {
    int cnt[MAX_VAL - MIN_VAL + 1] = { 0 };
    for (int i = 0; i < n; i++) cnt[arr[i] - MIN_VAL]++;

    freq = 0;
    for (int v = 0; v <= MAX_VAL - MIN_VAL; v++)
        if (cnt[v] > freq) freq = cnt[v];

    vector<int> modes;
    for (int v = 0; v <= MAX_VAL - MIN_VAL; v++)
        if (cnt[v] == freq) modes.push_back(v + MIN_VAL);
    return modes;
}

void taskMode(const int* a) {
    cout << "9 ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ НОМЕР 17 " << endl;
    volatile int sink = 0;
    int freq = 0;

    double ns = avgNs(REP_SCAN, [&]() {
        int f = 0;
        sink = (int)findModes(a, N, f).size();
        });

    vector<int> modes = findModes(a, N, freq);

    cout << "Массив:" << endl;
    printArray(a, N);
    cout << endl << "Наибольшая частота: " << freq << " раз(а)" << endl;
    cout << (modes.size() == 1 ? "Мода: " : "Моды (их несколько): ");
    for (int m : modes) cout << m << " ";
    cout << endl << "Время поиска: " << ns << " нс" << endl << endl;
}

void printMenu() {
    cout << "Выберите дейстие" << endl
        << "1) Создать новый массив" << endl
        << "2) Показать массив (исходный и отсортированный)" << endl
        << "3) Сортировки: замер времени" << endl
        << "4) Максимум и минимум" << endl
        << "5) Среднее максимума и минимума, поиск совпадений" << endl
        << "6) Количество элементов меньше a и больше b" << endl
        << "7) Бинарный поиск и линейный перебор" << endl
        << "8) Обмен двух элементов по индексам" << endl
        << "9) Индивидуальное задание: мода массива" << endl
        << "0) Выход" << endl;
}

int main() {
    system("chcp 65001 > nul");

    mt19937 gen(random_device{}());
    cout << fixed << setprecision(1);

    int a[N];
    int s[N];

    createArray(a, gen);
    rebuildSorted(a, s);

    cout << "Исходный массив:" << endl;
    printArray(a, N);
    cout << endl;

    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = readInt("Ваш выбор: ", 0, 9);
        cout << "\n";
        switch (choice) {
        case 1:
            createArray(a, gen);
            rebuildSorted(a, s);
            cout << "Новый массив:" << endl;
            printArray(a, N);
            cout << endl;
            break;
        case 2:
            cout << "Исходный массив:" << endl;
            printArray(a, N);
            cout << "\nОтсортированный массив:" << endl;
            printArray(s, N);
            cout << endl;
            break;
        case 3: runSorts(a); break;
        case 4: taskMinMax(a, s); break;
        case 5: taskAverage(a, s); break;
        case 6: taskLessGreater(a, s); break;
        case 7: taskSearch(a, s); break;
        case 8: taskSwap(a); break;
        case 9: taskMode(a); break;
        case 0: cout << "Удачи" << endl; break;
        }
    }
    return 0;
}