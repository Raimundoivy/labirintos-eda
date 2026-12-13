#pragma once

#include <vector>

constexpr long long MAX_VERTICES = 4'000'000;

bool dimensoesValidas(long long L, long long C);

class Grade {
public:
    Grade(int numLinhas, int numColunas) : linhas_(numLinhas), colunas_(numColunas) {}

    int linhas() const { return linhas_; }
    int colunas() const { return colunas_; }
    int numVertices() const { return linhas_ * colunas_; }

    int vertice(int i, int j) const { return i * colunas_ + j; }
    int linha(int v) const { return v / colunas_; }
    int coluna(int v) const { return v % colunas_; }

    int vizinhasNaGrade(int v, int vizinhas[]) const;

protected:
    bool adjacentesNaGrade(int u, int v) const;

private:
    int linhas_;
    int colunas_;

    bool valido(int v) const { return v >= 0 && v < numVertices(); }
};

class Grafo : public Grade {
public:
    struct Vizinhos {
        const int* inicio;
        const int* fim;
        const int* begin() const { return inicio; }
        const int* end() const { return fim; }
    };

    Grafo(int numLinhas, int numColunas);

    void inserirAresta(int u, int v);
    int grau(int v) const { return grau_[v]; }
    Vizinhos vizinhos(int v) const;

private:
    static constexpr int GRAU_MAXIMO = 4;

    std::vector<int> adj_;
    std::vector<unsigned char> grau_;

    static int bloco(int v) { return v * GRAU_MAXIMO; }
};
