#include "../src/benchmark.hpp"

#include <cassert>
#include <cstdlib>
#include <iostream>

using namespace std;

int main() {
    auto r1 = rodarBenchmark("exemplo_a", 100, 5, 10u, [](unsigned int seed) {
        srand(seed);
        volatile long long acc = 0;
        for (int i = 0; i < 1000; ++i) {
            acc += rand() % 10;
        }
        (void)acc;
    });

    auto r2 = rodarBenchmark("exemplo_b", 100, 5, 10u, [](unsigned int seed) {
        srand(seed);
        volatile long long acc = 0;
        for (int i = 0; i < 2000; ++i) {
            acc += rand() % 10;
        }
        (void)acc;
    });

    assert(r1.execucoes == 5 && r1.mediaMs >= 0.0 && r1.desvioMs >= 0.0);
    assert(r2.execucoes == 5 && r2.mediaMs >= 0.0 && r2.desvioMs >= 0.0);

    assert(gravarCsv("bench/teste_simples.csv", r1, false) == true);
    assert(gravarCsv("bench/teste_simples.csv", r2, true) == true);

    cout << r1.algoritmo << ": media=" << r1.mediaMs << "ms, desvio=" << r1.desvioMs << "ms\n";
    cout << r2.algoritmo << ": media=" << r2.mediaMs << "ms, desvio=" << r2.desvioMs << "ms\n";
    return 0;
}