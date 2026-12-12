#include "../src/par_mais_proximo.hpp"

#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

void testar(const string& nome, const vector<Point>& pts) {
    int n = static_cast<int>(pts.size());
    double fb = bruteForce(pts, n);
    double dc = closest(pts, n);
    bool ok = abs(dc - fb) < 1e-9;

    cout << nome << ": fb=" << fb << ", dc=" << dc << ", igual=" << (ok ? "sim" : "nao") << "\n";
    assert(ok);
}

int main() {
    testar("n = 2", {{1, 1}, {4, 5}});
    testar("Repetidos", {{2, 3}, {7, 6}, {2, 3}, {5, 2}});

    srand(42);
    int total = 1000, okCount = 0;
    for (int t = 0; t < total; ++t) {
        int n = 2 + (rand() % 25);
        vector<Point> pts(n);
        for (int i = 0; i < n; ++i)
            pts[i] = {(rand() % 20) + (rand() % 10) * 0.1, (rand() % 10) + (rand() % 10) * 0.1};

        double fb = bruteForce(pts, n), dc = closest(pts, n);
        if (abs(dc - fb) < 1e-9) ++okCount;
        assert(abs(dc - fb) < 1e-9);
    }

    cout << "Aleatorio: " << okCount << "/" << total << " iguais\n";
    return 0;
}