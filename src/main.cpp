#include "desenho.hpp"
#include "geracao_dfs.hpp"
#include "verificacao.hpp"
#include "bfs.hpp"

#include <iostream>
#include <limits>
#include <optional>
#include <sstream>

namespace {

template <typename T>
bool ler(const char* pergunta, T& valor) {
    std::cout << pergunta;
    std::string linha;
    if (!std::getline(std::cin, linha)) {
        return false;
    }
    std::istringstream campos(linha);
    if (campos >> valor && (campos >> std::ws).eof()) {
        return true;
    }
    std::cout << "valor inválido\n";
    return false;
}

bool confirmar(const char* pergunta) {
    char resposta = 0;
    return ler(pergunta, resposta) && resposta == 's';
}

constexpr unsigned MAIOR_SEMENTE = std::numeric_limits<unsigned>::max();

bool lerSemente(unsigned& semente) {
    long long lida = 0;
    if (!ler("semente: ", lida)) {
        return false;
    }
    if (lida < 0 || lida > MAIOR_SEMENTE) {
        std::cout << "a semente vai de 0 a " << MAIOR_SEMENTE << '\n';
        return false;
    }
    semente = lida;
    return true;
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

void salvar(std::optional<Labirinto>& lab) {
    std::string caminho;
    if (!ler("arquivo: ", caminho)) {
        return;
    }
    try {
        salvarLabirinto(caminho, *lab);
    } catch (const ErroArquivo& e) {
        std::cout << "arquivo recusado: " << e.what() << '\n';
    }
}

void desenharNaTela(std::optional<Labirinto>& lab) {
    imprimir(std::cout, desenhar(*lab));
}

bool aceitarIterativa() {
    std::cout << "a DFS recursiva aceita até " << LIMITE_DFS_RECURSIVA << " células\n";
    return confirmar("usar a iterativa? (s/n) ");
}

void gerarRecursiva(std::optional<Labirinto>& lab, long long L, long long C, unsigned semente) {
    if (L * C <= LIMITE_DFS_RECURSIVA) {
        lab = gerarDfsRecursiva(L, C, semente);
    } else if (aceitarIterativa()) {
        lab = gerarDfsIterativa(L, C, semente);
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
        gerarRecursiva(lab, L, C, semente);
        break;
    default:
        std::cout << "versão inválida\n";
    }
}

void verificarPerfeito(std::optional<Labirinto>& lab) {
    const Verificacao r = verificar(*lab);
    if (r.perfeito()) {
        std::cout << "> o labirinto é perfeito\n";
        return;
    }
    if (!r.ciclo.empty()) {
        std::cout << "> ciclo:";
        for (int v : r.ciclo) {
            mostrarCelula(lab->grafo, v);
        }
        std::cout << '\n';
    }
    if (r.inalcancavel != -1) {
        std::cout << "> célula inalcançável:";
        mostrarCelula(lab->grafo, r.inalcancavel);
        std::cout << '\n';
    }
}

void caminhoMaisCurto(std::optional<Labirinto>& lab) {
    Marcas marcas;
    marcas.caminho = caminhoAte(bfs(*lab), lab->saida);
    if (marcas.caminho.empty()) {
        std::cout << "> sem caminho\n";
        return;
    }
    std::cout << "> Caminho mais curto E -> S: " << marcas.caminho.size() - 1 << " passos\n";
    imprimir(std::cout, desenhar(*lab, marcas));
}

void saidaMaisDistante(std::optional<Labirinto>& lab) {
    const Bfs b = bfs(*lab);
    const int destino = maisDistante(b);
    if (destino == lab->entrada) {
        std::cout << "> nenhuma célula além de E é alcançável\n";
        return;
    }
    lab->saida = destino;
    std::cout << "> S foi para";
    mostrarCelula(lab->grafo, lab->saida);
    std::cout << ", a " << b.dist[lab->saida] << " passos de E\n";
}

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

}

int main() {
    std::optional<Labirinto> lab;
    int opcao = 0;
    while (!std::cin.eof()) {
        mostrarMenu();
        if (!ler("> ", opcao)) {
            continue;
        }
        if (opcao == 0) {
            break;
        }
        executar(opcao, lab);
    }
    return 0;
}
