#include "menu.hpp"

#include "menu_arquivo.hpp"
#include "menu_bfs.hpp"
#include "menu_dfs.hpp"
#include "menu_verificacao.hpp"

#include <iostream>

namespace {

struct Opcao {
    const char* nome;
    bool precisaLabirinto;
    void (*executar)(std::optional<Labirinto>& lab);
};

const Opcao OPCOES[] = {
    {"Carregar labirinto", false, carregar},
    {"Salvar labirinto", true, salvar},
    {"Desenhar labirinto", true, desenharNaTela},
    {"Gerar labirinto por DFS", false, gerarPorDfs},
    {"Verificar labirinto perfeito", true, verificarPerfeito},
    {"Caminho mais curto de E até S", true, caminhoMaisCurto},
    {"Pôr a saída na célula mais distante de E", true, saidaMaisDistante},
};

const int NUM_OPCOES = sizeof(OPCOES) / sizeof(OPCOES[0]);

}

void mostrarMenu() {
    std::cout << '\n';
    for (int i = 0; i < NUM_OPCOES; ++i) {
        std::cout << i + 1 << ". " << OPCOES[i].nome << '\n';
    }
    std::cout << "0. Sair\n";
}

void executar(int opcao, std::optional<Labirinto>& lab) {
    if (opcao < 1 || opcao > NUM_OPCOES) {
        std::cout << "opção inválida\n";
        return;
    }
    const Opcao& escolhida = OPCOES[opcao - 1];
    if (escolhida.precisaLabirinto && !lab) {
        std::cout << "carregue ou gere um labirinto antes\n";
        return;
    }
    escolhida.executar(lab);
}
