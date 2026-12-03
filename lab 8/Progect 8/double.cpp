#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

const double EPS = 1e-9;

// Сравнение двух double с погрешностью
int compareDouble(double a, double b, double eps = EPS) {
    if (fabs(a - b) < eps) return 0;   // равны
    return (a < b) ? -1 : 1;           // -1: a < b, 1: a > b
}

// Итеративный бинарный поиск с погрешностью
int binarySearchDouble(const vector<double>& arr, double target, double eps = EPS) {
    int left = 0, right = (int)arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = compareDouble(arr[mid], target, eps);
        if (cmp == 0) return mid;          // нашли (в пределах eps)
        if (cmp < 0) left = mid + 1;       // arr[mid] < target
        else         right = mid - 1;      // arr[mid] > target
    }
    return -1;
}

// Рекурсивная версия (бонус)
int binarySearchDoubleRec(const vector<double>& arr, int left, int right,
    double target, double eps = EPS) {
    if (left > right) return -1;
    int mid = left + (right - left) / 2;
    int cmp = compareDouble(arr[mid], target, eps);
    if (cmp == 0) return mid;
    if (cmp < 0)  return binarySearchDoubleRec(arr, mid + 1, right, target, eps);
    return binarySearchDoubleRec(arr, left, mid - 1, target, eps);
}

int main() {
    vector<double> arr = { 0.1, 0.3, 0.5, 0.7, 0.9, 1.1, 1.3, 1.5 };
    // сортировка гарантирована, но на всякий случай
    sort(arr.begin(), arr.end());

    double targets[] = { 0.7, 1.3, 0.5000000001, 0.7000000005, 2.0 };
    for (double t : targets) {
        int it = binarySearchDouble(arr, t);
        int rec = binarySearchDoubleRec(arr, 0, (int)arr.size() - 1, t);
        cout << "target=" << t
            << "  iter=" << it
            << "  rec=" << rec << endl;
    }
    return 0;
}