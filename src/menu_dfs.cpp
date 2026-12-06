#include "menu_dfs.hpp"

#include "geracao_dfs.hpp"
#include "terminal.hpp"

namespace {

bool aceitarIterativa() {
    std::cout << "a DFS recursiva aceita até " << LIMITE_DFS_RECURSIVA << " células\n";
    return confirmar("usar a iterativa? (s/n) ");
}

}

void gerarPorDfs(std::optional<Labirinto>& lab) {
    long long L = 0;
    long long C = 0;
    unsigned semente = 0;
    char versao = 0;
    if (!lerParametros(L, C, semente) || !ler("versão (r recursiva, i iterativa): ", versao)) {
        return;
    }
    switch (versao) {
    case 'i':
        lab = gerarDfsIterativa(L, C, semente);
        break;
    case 'r':
        if (L * C <= LIMITE_DFS_RECURSIVA) {
            lab = gerarDfsRecursiva(L, C, semente);
        } else if (aceitarIterativa()) {
            lab = gerarDfsIterativa(L, C, semente);
        }
        break;
    default:
        std::cout << "versão inválida\n";
    }
}
