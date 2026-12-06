#pragma once

#include "entrada_saida.hpp"
#include "grafo.hpp"

class LeitorDeSimbolos {
public:
    explicit LeitorDeSimbolos(Grafo& g) : g_(g) {}

    int altura() const { return 2 * g_.linhas() + 1; }
    int largura() const { return 2 * g_.colunas() + 1; }
    const EntradaESaida& marcas() const { return marcas_; }
    void ler(int r, int c, char ch, int numLinha);

private:
    Grafo& g_;
    EntradaESaida marcas_;
};
