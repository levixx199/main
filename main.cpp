#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <fstream>

using namespace std;

vector<int> generateSortedVector(int n) {
    vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = i + 1;
    return v;
}

int linearSearch(const vector<int>& arr, int key, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < arr.size(); ++i) {
        comparisons++;
        if (arr[i] == key) return i;
    }
    return -1;
}

int binarySearch(const vector<int>& arr, int key, int& comparisons) {
    comparisons = 0;
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        comparisons++;
        int mid = left + (right - left) / 2;
        if (arr[mid] == key) return mid;
        if (arr[mid] < key) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    srand(time(nullptr));
    ofstream out("results.txt");

    const int sizes[] = { 10000, 20000, 30000, 40000, 50000, 60000, 70000, 80000, 90000, 100000 };
    const int numSizes = 10;

    out << "LINEAR SEARCH\nSize";
    for (int i = 1; i <= 7; ++i) out << "\tR" << i;
    out << "\tAverage\n";

    for (int s = 0; s < numSizes; ++s) {
        int n = sizes[s];
        auto arr = generateSortedVector(n);
        int comps[7] = { 0 };
        double avg = 0;

        out << n;
        for (int i = 0; i < 7; ++i) {
            int key = 1 + rand() % n;
            linearSearch(arr, key, comps[i]);
            out << "\t" << comps[i];
            avg += comps[i];
        }
        avg /= 7.0;
        out << "\t" << fixed << setprecision(2) << avg << "\n";
    }

    out << "\nBINARY SEARCH\nSize";
    for (int i = 1; i <= 7; ++i) out << "\tR" << i;
    out << "\tAverage\n";

    for (int s = 0; s < numSizes; ++s) {
        int n = sizes[s];
        auto arr = generateSortedVector(n);
        int comps[