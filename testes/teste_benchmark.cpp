#include "benchmark.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>

namespace {

void testaResumo() {
    const Resumo r = resumir({1.0, 2.0, 3.0, 4.0, 5.0});
    const double erro = std::abs(r.desvio - std::sqrt(2.5));
    assert(r.media == 3.0 && erro < 1e-12);
    const Resumo iguais = resumir({7.0, 7.0, 7.0});
    assert(iguais.media == 7.0 && iguais.desvio == 0.0);
}

void testaCsv() {
    std::ostringstream csv;
    gravarCsv(csv, {{"E4", "par forca bruta", 1000, 5.5, 0.25}});
    assert(csv.str() == "experimento,algoritmo,n,media_ms,desvio_ms\nE4,par forca bruta,1000,5.500000,0.250000\n");
}

}

int main() {
    testaResumo();
    testaCsv();
    std::cout << "teste_benchmark: ok\n";
    return 0;
}
