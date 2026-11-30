#include "caminho.hpp"
#include "desenho.hpp"
#include "erro_arquivo.hpp"
#include "geracao_dfs.hpp"
#include "verificacao.hpp"

#include <iostream>
#include <limits>
#include <optional>

namespace {

const char* const MENU =
    "\n1. Carregar labirinto\n"
    "2. Salvar labirinto\n"
    "3. Desenhar labirinto\n"
    "4. Gerar labirinto por DFS\n"
    "5. Verificar labirinto perfeito\n"
    "6. Caminho mais curto de E até S\n"
    "7. Pôr a saída na célula mais distante de E\n"
    "0. Sair\n"
    "> ";

template <typename T>
bool ler(const char* pergunta, T& valor) {
    std::cout << pergunta;
    if (std::cin >> valor) {
        return true;
    }
    if (!std::cin.eof()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "valor inválido\n";
    }
    return false;
}

void mostrarCelula(const Grafo& g, int v) {
    std::cout << " (" << g.linha(v) << ", " << g.coluna(v) << ")";
}

void carregar(std::optional<Labirinto>& lab) {
    std::string caminho;
    if (!ler("arquivo: ", caminho)) {
        return;
    }
    try {
        lab = carregarLabirinto(caminho);
    } catch (const ErroArquivo& e) {
        std::cout << "arquivo recusado: " << e.what() << '\n';
    }
}

void salvar(const Labirinto& lab) {
    std::string caminho;
    if (!ler("arquivo: ", caminho)) {
        return;
    }
    try {
        salvarLabirinto(caminho, lab);
    } catch (const ErroArquivo& e) {
        std::cout << "arquivo recusado: " << e.what() << '\n';
    }
}

void gerarPorDfs(std::optional<Labirinto>& lab) {
    long long L = 0;
    long long C = 0;
    unsigned semente = 0;
    char versao = 0;
    if (!ler("L: ", L) || !ler("C: ", C) || !ler("semente: ", semente) ||
        !ler("versão (r recursiva, i iterativa): ", versao)) {
        return;
    }
    if (L < 1 || C < 1 || L > Grafo::MAX_VERTICES || C > Grafo::MAX_VERTICES || L * C > Grafo::MAX_VERTICES) {
        std::cout << "L e C precisam ser maiores que zero, com até " << Grafo::MAX_VERTICES << " células\n";
        return;
    }
    if (versao != 'r' && versao != 'i') {
        std::cout << "versão inválida\n";
        return;
    }
    if (versao == 'r' && L * C > LIMITE_DFS_RECURSIVA) {
        std::cout << "a DFS recursiva aceita até " << LIMITE_DFS_RECURSIVA << " células\n";
        char resposta = 0;
        if (ler("usar a iterativa? (s/n) ", resposta) && resposta == 's') {
            lab = gerarDfsIterativa(L, C, semente);
        }
        return;
    }
    lab = versao == 'r' ? gerarDfsRecursiva(L, C, semente) : gerarDfsIterativa(L, C, semente);
}

void verificarPerfeito(const Labirinto& lab) {
    const Verificacao r = verificar(lab);
    if (r.perfeito()) {
        std::cout << "> o labirinto é perfeito\n";
        return;
    }
    if (!r.ciclo.empty()) {
        std::cout << "> ciclo:";
        for (int v : r.ciclo) {
            mostrarCelula(lab.grafo, v);
        }
        std::cout << '\n';
    }
    if (r.inalcancavel != -1) {
        std::cout << "> célula inalcançável:";
        mostrarCelula(lab.grafo, r.inalcancavel);
        std::cout << '\n';
    }
}

void caminhoMaisCurto(const Labirinto& lab) {
    Marcas marcas;
    marcas.caminho = caminhoAte(bfs(lab), lab.saida);
    if (marcas.caminho.empty()) {
        std::cout << "> sem caminho\n";
        return;
    }
    std::cout << "> Caminho mais curto E -> S: " << marcas.caminho.size() - 1 << " passos\n";
    imprimir(std::cout, desenhar(lab, marcas));
}

void saidaMaisDistante(Labirinto& lab) {
    const Bfs b = bfs(lab);
    lab.saida = maisDistante(b);
    std::cout << "> S foi para";
    mostrarCelula(lab.grafo, lab.saida);
    std::cout << ", a " << b.dist[lab.saida] << " passos de E\n";
}

}

int main() {
    std::optional<Labirinto> lab;
    int opcao = 0;
    while (!std::cin.eof()) {
        if (!ler(MENU, opcao)) {
            continue;
        }
        if (opcao == 0) {
            break;
        }
        if (opcao == 1) {
            carregar(lab);
        } else if (opcao == 4) {
            gerarPorDfs(lab);
        } else if (opcao < 0 || opcao > 7) {
            std::cout << "opção inválida\n";
        } else if (!lab) {
            std::cout << "carregue ou gere um labirinto antes\n";
        } else if (opcao == 2) {
            salvar(*lab);
        } else if (opcao == 3) {
            imprimir(std::cout, desenhar(*lab));
        } else if (opcao == 5) {
            verificarPerfeito(*lab);
        } else if (opcao == 6) {
            caminhoMaisCurto(*lab);
        } else {
            saidaMaisDistante(*lab);
        }
    }
    return 0;
}
