// CSA06 CO1 - ShopSphere Scalability Audit (works in Dev-C++)
#include <iostream>
#include <iomanip>
#include <vector>
#include <set>
#include <cmath>
using namespace std;

double lg(double n) { return log(n) / log(2.0); }

// ---------- M1: Duplicate-Listing Detector ----------
void m1() {
    cout << "\n=== M1: Duplicate Detector ===\n";
    cout << setw(8) << "n" << setw(16) << "comparisons" << setw(16) << "n(n-1)/2"
         << setw(8) << "dup" << setw(10) << "set dup" << "\n";
    for (int n = 500; n <= 8000; n *= 2) {
        vector<int> p(n);
        for (int i = 0; i < n; i++) p[i] = i;
        for (int i = 9; i < n; i += 10) p[i] = p[i - 1];   // make duplicates

        long long comps = 0;
        vector<bool> mark(n, false);
        for (int i = 0; i <= n - 2; i++)
            for (int j = i + 1; j <= n - 1; j++) {
                comps++;                                    // basic operation
                if (p[i] == p[j]) mark[j] = true;
            }
        int dup = 0;
        for (int i = 0; i < n; i++) if (mark[i]) dup++;

        set<int> seen;                                      // redesign: O(n log n)
        int dup2 = 0;
        for (int i = 0; i < n; i++)
            if (!seen.insert(p[i]).second) dup2++;

        cout << setw(8) << n << setw(16) << comps << setw(16)
             << (long long)n * (n - 1) / 2 << setw(8) << dup << setw(10) << dup2 << "\n";
    }
}

// ---------- M2: API Rate Limiter ----------
long long audit(long long n) {
    long long count = 0;
    for (long long i = 1; i < n; i *= 2)
        for (long long j = 0; j < i; j++) count++;          // basic operation
    return count;
}
void m2() {
    cout << "\n=== M2: Rate Limiter ===\n";
    int sizes[] = {1000, 1024, 1025, 100000, 1000000};
    cout << setw(10) << "n" << setw(12) << "Audit" << setw(12) << "Audit/n" << "\n";
    for (int k = 0; k < 5; k++) {
        long long c = audit(sizes[k]);
        cout << setw(10) << sizes[k] << setw(12) << c << setw(12)
             << fixed << setprecision(3) << (double)c / sizes[k] << "\n";
    }
}

// ---------- M3: Product Search ----------
int s1(const vector<int>& a, int key) {
    int c = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        c++;
        if (a[i] == key) break;
    }
    return c;
}
int s2(const vector<int>& a, int key) {
    int low = 0, high = (int)a.size() - 1, c = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        c++;
        if (a[mid] == key) break;
        if (a[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return c;
}
void m3() {
    cout << "\n=== M3: Product Search (n = 1000000) ===\n";
    int n = 1000000;
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = 2 * i;
    cout << "S1 best  : " << s1(a, a[0]) << "\n";
    cout << "S1 worst : " << s1(a, -1) << "\n";
    cout << "S2 best  : " << s2(a, a[(n - 1) / 2]) << "\n";
    cout << "S2 worst : " << s2(a, 2 * n + 1) << "\n";
    double total = 0;
    for (int i = 0; i < n; i++) total += s2(a, a[i]);
    cout << "S2 average : " << fixed << setprecision(2) << total / n << "\n";
    double p = 0.5;
    cout << "S1 average (p = 0.5) : " << p * (n + 1) / 2 + (1 - p) * n << "\n";
}

// ---------- M4 and M5: Recurrences (n = power of 2) ----------
long long cur(long long n) { return n == 1 ? 1 : 4 * cur(n / 2) + n; }
long long red(long long n) { return n == 1 ? 1 : 2 * red(n / 2) + n; }
long long m5T(long long n, int k) { return n == 1 ? 1 : 2 * m5T(n / 2, k - 1) + n * k; }
void m4m5() {
    cout << "\n=== M4: 4T(n/2)+n  and  2T(n/2)+n ===\n";
    cout << setw(9) << "n" << setw(18) << "current" << setw(14) << "redesign" << "\n";
    for (int k = 10; k <= 20; k += 2) {
        long long n = 1LL << k;
        cout << setw(9) << n << setw(18) << cur(n) << setw(14) << red(n) << "\n";
    }
    cout << "\n=== M5: 2T(n/2) + n log n ===\n";
    cout << setw(9) << "n" << setw(14) << "T(n)" << setw(16) << "T/(n lg^2 n)" << "\n";
    for (int k = 4; k <= 20; k += 4) {
        long long n = 1LL << k, t = m5T(n, k);
        cout << setw(9) << n << setw(14) << t << setw(16)
             << fixed << setprecision(3) << (double)t / (n * k * k) << "\n";
    }
}

// ---------- (f): 3n^2 <= f(n) <= 4n^2 for n >= 60 ----------
double f(double n) { return 3 * n * n + 10 * n * lg(n) + 50; }
void partF() {
    cout << "\n=== (f): Bound check ===\n";
    int sizes[] = {59, 60, 100, 1000, 1000000};
    for (int k = 0; k < 5; k++) {
        double n = sizes[k];
        bool ok = (3 * n * n <= f(n)) && (f(n) <= 4 * n * n);
        cout << "n = " << setw(8) << sizes[k] << "   f(n)/n^2 = " << fixed
             << setprecision(4) << f(n) / (n * n) << "   " << (ok ? "True" : "False") << "\n";
    }
}

// ---------- (g): Scalability ----------
void row(const char* name, double ops) {
    double sec = ops / 1e8;
    cout << left << setw(20) << name << right << fixed << setprecision(0) << setw(18) << ops
         << setprecision(7) << setw(16) << sec << "  " << (sec <= 600 ? "PASS" : "FAIL") << "\n";
}
void partG() {
    int sizes[] = {100000, 1000000};
    for (int k = 0; k < 2; k++) {
        double n = sizes[k], L = lg(n);
        cout << "\n=== (g): n = " << sizes[k] << " ===\n";
        cout << left << setw(20) << "module" << right << setw(18) << "operations"
             << setw(16) << "seconds" << "\n";
        row("M1", n * (n - 1) / 2);
        row("M2", (double)audit(sizes[k]));
        row("S2", floor(L) + 1);
        row("M4 current", 2 * n * n - n);
        row("M4 redesign", n * L + n);
        row("M5", n + n * L * (L + 1) / 2);
        row("Report generator", 3 * n * n + 10 * n * L + 50);
    }
}

int main() {
    m1(); m2(); m3(); m4m5(); partF(); partG();
    cout << "\nPress Enter to exit...";
    cin.get();
    return 0;
}