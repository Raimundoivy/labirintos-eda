#pragma once

#include <vector>

class Grafo {
public:
    static constexpr long long MAX_VERTICES = 4'000'000;

    struct Vizinhos {
        const int* inicio;
        const int* fim;
        const int* begin() const { return inicio; }
        const int* end() const { return fim; }
    };

    // Construtor sem arestas e inserirAresta:
    // SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 522.
    Grafo(int numLinhas, int numColunas);

    int linhas() const { return linhas_; }
    int colunas() const { return colunas_; }
    int numVertices() const { return linhas_ * colunas_; }
    int numArestas() const { return arestas_; }

    // Vértice i * C + j, na ordem por linhas:
    // CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022. p. 253.
    int vertice(int i, int j) const { return i * colunas_ + j; }
    int linha(int v) const { return v / colunas_; }
    int coluna(int v) const { return v % colunas_; }

    bool temAresta(int u, int v) const;
    void inserirAresta(int u, int v);
    void removerAresta(int u, int v);
    int grau(int v) const { return grau_[v]; }
    Vizinhos vizinhos(int v) const;

private:
    static constexpr int GRAU_MAXIMO = 4;

    int linhas_;
    int colunas_;
    int arestas_ = 0;
    // Lista de adjacência numa tabela:
    // DROZDEK, Adam. Data structures and algorithms in C++. 4. ed. Boston: Cengage Learning, 2013. p. 393.
    std::vector<int> adj_;
    std::vector<unsigned char> grau_;

    bool valido(int v) const { return v >= 0 && v < numVertices(); }
    bool adjacentesNaGrade(int u, int v) const;
    static int bloco(int v) { return v * GRAU_MAXIMO; }
    bool retirarDoBloco(int u, int v);
};
