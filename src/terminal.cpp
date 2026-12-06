#include "terminal.hpp"

#include "semente.hpp"

bool confirmar(const char* pergunta) {
    char resposta = 0;
    return ler(pergunta, resposta) && resposta == 's';
}

bool lerParametros(long long& L, long long& C, unsigned& semente) {
    if (!ler("L: ", L) || !ler("C: ", C)) {
        return false;
    }
    if (!dimensoesValidas(L, C)) {
        std::cout << "L e C precisam ser maiores que zero, com até " << MAX_VERTICES << " células\n";
        return false;
    }
    return lerSemente(semente);
}

void mostrarCelula(const Grafo& g, int v) {
    std::cout << " (" << g.linha(v) << ", " << g.coluna(v) << ")";
}
