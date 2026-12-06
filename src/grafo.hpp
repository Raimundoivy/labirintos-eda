#pragma once

#include "grade.hpp"

#include <vector>

class Grafo : public Grade {
public:
    struct Vizinhos {
        const int* inicio;
        const int* fim;
        const int* begin() const { return inicio; }
        const int* end() const { return fim; }
    };

    // Construtor sem arestas e inserirAresta:
    // SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 522.
    Grafo(int numLinhas, int numColunas);

    int numArestas() const { return arestas_; }

    bool temAresta(int u, int v) const;
    void inserirAresta(int u, int v);
    void removerAresta(int u, int v);
    int grau(int v) const { return grau_[v]; }
    Vizinhos vizinhos(int v) const;

private:
    static constexpr int GRAU_MAXIMO = 4;

    int arestas_ = 0;
    // Lista de adjacência numa tabela:
    // DROZDEK, Adam. Data structures and algorithms in C++. 4. ed. Boston: Cengage Learning, 2013. p. 393.
    std::vector<int> adj_;
    std::vector<unsigned char> grau_;

    static int bloco(int v) { return v * GRAU_MAXIMO; }
    int posicao(int u, int v) const;
    void retirarDoBloco(int u, int v);
};
