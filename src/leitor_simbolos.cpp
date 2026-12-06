#include "leitor_simbolos.hpp"

#include "erro_arquivo.hpp"
#include "labirinto.hpp"
#include "regras_da_grade.hpp"

void LeitorDeSimbolos::ler(int r, int c, char ch, int numLinha) {
    const Posicao p = posicaoNaGrade(r, c, altura(), largura());
    if (!aceita(p, ch)) {
        throw ErroArquivo(numLinha, motivo(p, ch) + naColuna(c));
    }
    if (p == NA_CELULA) {
        marcas_.marcar(ch, g_.vertice(r / 2, c / 2), numLinha, c);
    }
    if (p == NA_PASSAGEM && ch == simbolo::PASSAGEM) {
        const int u = r % 2 == 0 ? g_.vertice(r / 2 - 1, c / 2) : g_.vertice(r / 2, c / 2 - 1);
        // Passagem como aresta:
        // SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011. p. 530.
        g_.inserirAresta(u, g_.vertice(r / 2, c / 2));
    }
}
