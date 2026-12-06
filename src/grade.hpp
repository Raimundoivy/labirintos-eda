#pragma once

constexpr long long MAX_VERTICES = 4'000'000;

bool dimensoesValidas(long long L, long long C);

class Grade {
public:
    Grade(int numLinhas, int numColunas) : linhas_(numLinhas), colunas_(numColunas) {}

    int linhas() const { return linhas_; }
    int colunas() const { return colunas_; }
    int numVertices() const { return linhas_ * colunas_; }

    // Vértice i * C + j, na ordem por linhas:
    // CORMEN, Thomas H.; LEISERSON, Charles E.; RIVEST, Ronald L.; STEIN, Clifford. Introduction to algorithms. 4. ed. Cambridge, MA: The MIT Press, 2022. p. 253.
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
