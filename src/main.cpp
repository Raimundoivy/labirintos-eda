#include "desenho.hpp"
#include "geracao_dfs.hpp"
#include "verificacao.hpp"
#include "bfs.hpp"
#include "leitores.hpp"
#include "moedas.hpp"
#include "benchmark.hpp"
#include "kruskal.hpp"
#include "comparacao.hpp"
#include "ranking.hpp"
#include "partida.hpp"

#include <cmath>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

template <typename T>
bool ler(const char* pergunta, T& valor) {
    std::cout << pergunta;
    std::string linha;
    if (!std::getline(std::cin, linha)) {
        return false;
    }
    std::istringstream campos(linha);
    if (campos >> valor) {
        return true;
    }
    std::cout << "valor inválido\n";
    return false;
}

bool lerParametros(long long& L, long long& C, unsigned& semente) {
    if (!ler("L: ", L) || !ler("C: ", C)) {
        return false;
    }
    if (!dimensoesValidas(L, C)) {
        std::cout << "L e C precisam ser maiores que zero, com até " << MAX_VERTICES << " células\n";
        return false;
    }
    return ler("semente: ", semente);
}

void mostrarCelula(const Grafo& g, int v) {
    std::cout << " (" << g.linha(v) << ", " << g.coluna(v) << ")";
}

template <typename Acao>
void comArquivo(Acao acao) {
    std::string caminho;
    if (!ler("arquivo: ", caminho)) {
        return;
    }
    try {
        acao(caminho);
    } catch (const ErroArquivo& e) {
        std::cout << "arquivo recusado: " << e.what() << '\n';
    }
}

void carregar(std::optional<Labirinto>& lab) {
    comArquivo([&lab](const std::string& caminho) { lab = carregarLabirinto(caminho); });
}

void salvar(std::optional<Labirinto>& lab) {
    comArquivo([&lab](const std::string& caminho) { salvarLabirinto(caminho, *lab); });
}

void desenharNaTela(std::optional<Labirinto>& lab) {
    imprimir(std::cout, desenhar(*lab));
}

void gerarRecursiva(std::optional<Labirinto>& lab, long long L, long long C, unsigned semente) {
    if (L * C > LIMITE_DFS_RECURSIVA) {
        std::cout << "a DFS recursiva aceita até " << LIMITE_DFS_RECURSIVA << " células; use a iterativa\n";
        return;
    }
    lab = gerarDfsRecursiva(L, C, semente);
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

// Invariante do laço: as células de r.ciclo antes de v já estão na tela.
// Complexidade: Θ(L * C) de tempo e de espaço, pela verificação.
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

constexpr int LIMITE_INGENUA = 24;

// Invariante do laço: as posições da rota antes de p já estão na tela.
// Complexidade: O(L * C) de tempo pela PD, e O(2^(L + C)) pela ingênua quando L + C ≤ 24.
void mostrarRota(const std::vector<std::vector<int>>& grade) {
    std::vector<Posicao> rota;
    std::cout << "> rota de moedas pela PD: " << rotaMoedasPD(grade, rota) << "\n>";
    for (const Posicao& p : rota) {
        std::cout << " (" << p.linha << ", " << p.coluna << ")";
    }
    std::cout << '\n';
    if (grade.size() + grade[0].size() > LIMITE_INGENUA) {
        std::cout << "> a recursiva ingênua só roda com L + C até " << LIMITE_INGENUA << '\n';
        return;
    }
    std::cout << "> rota de moedas pela recursiva ingênua: " << rotaMoedasIngenua(grade) << '\n';
}

void rotaDeMoedas(std::optional<Labirinto>&) {
    comArquivo([](const std::string& caminho) { mostrarRota(lerMoedas(caminho)); });
}

std::string quantasMoedas(int quantidade) {
    return quantidade < 0 ? "impossível" : std::to_string(quantidade) + " moedas";
}

// Invariante do laço: os valores da loja antes de valor já têm o troco na tela.
// Complexidade: O(k * (v * n + n lg n)) de tempo, para k valores, o maior valor v e n moedas.
void mostrarTroco(const Loja& loja) {
    for (int valor : loja.valores) {
        std::cout << "> troco de " << valor << ": PD " << quantasMoedas(trocoPD(loja.moedas, valor)) << ", guloso "
                  << quantasMoedas(trocoGuloso(loja.moedas, valor)) << '\n';
    }
}

void trocoMinimo(std::optional<Labirinto>&) {
    comArquivo([](const std::string& caminho) { mostrarTroco(lerLoja(caminho)); });
}

constexpr std::size_t LIMITE_FORCA_BRUTA = 20000;

void mostrarItem(const std::vector<Item>& itens, int i) {
    std::cout << " item " << i + 1 << " (" << itens[i].x << ", " << itens[i].y << ")";
}

void mostrarPar(const std::vector<Item>& itens) {
    if (itens.size() < 2) {
        std::cout << "> o par mais próximo precisa de pelo menos 2 itens\n";
        return;
    }
    const Par par = parMaisProximo(itens);
    std::cout << ">";
    mostrarItem(itens, std::min(par.a, par.b));
    std::cout << " e";
    mostrarItem(itens, std::max(par.a, par.b));
    std::cout << ", à distância " << par.distancia << '\n';
    if (itens.size() <= LIMITE_FORCA_BRUTA) {
        std::cout << "> a força bruta acha a distância " << parForcaBruta(itens).distancia << '\n';
    }
}

void parDeItens(std::optional<Labirinto>&) {
    comArquivo([](const std::string& caminho) { mostrarPar(lerItens(caminho)); });
}

// Invariante do laço: ordem[0..i-1] são os índices de 0 a i - 1, na ordem do arquivo.
// Complexidade: Θ(n lg n) de tempo e Θ(n) de espaço, pelo mergesort.
std::vector<int> ordemPorX(const std::vector<Item>& itens) {
    std::vector<int> ordem(itens.size());
    for (std::size_t i = 0; i < ordem.size(); ++i) {
        ordem[i] = i;
    }
    mergesort(ordem, [&itens](int a, int b) { return itens[a].x < itens[b].x; });
    return ordem;
}

// Invariante do laço: os itens antes de i na ordem já estão na tela.
// Complexidade: Θ(n lg n) de tempo e Θ(n) de espaço.
void mostrarOrdenados(const std::vector<Item>& itens) {
    std::cout << "> itens em ordem crescente de x:";
    for (int i : ordemPorX(itens)) {
        mostrarItem(itens, i);
    }
    std::cout << '\n';
}

void ordenarItens(std::optional<Labirinto>&) {
    comArquivo([](const std::string& caminho) { mostrarOrdenados(lerItens(caminho)); });
}

// Invariante do laço: celulas tem as células das linhas 0 a i - 1 com moeda.
// Complexidade: Θ(L * C) de tempo.
std::vector<int> celulasComMoeda(const Grafo& g, const std::vector<std::vector<int>>& grade) {
    std::vector<int> celulas;
    for (int i = 0; i < g.linhas(); ++i) {
        for (int j = 0; j < g.colunas(); ++j) {
            if (grade[i][j] > 0) {
                celulas.push_back(g.vertice(i, j));
            }
        }
    }
    return celulas;
}

// Invariante do laço: celulas tem as células dos itens já vistos que caem dentro da grade.
// Complexidade: Θ(n) de tempo, para n itens.
std::vector<int> celulasComItem(const Grafo& g, const std::vector<Item>& itens) {
    std::vector<int> celulas;
    for (const Item& item : itens) {
        const double i = std::floor(item.y);
        const double j = std::floor(item.x);
        if (i >= 0 && i < g.linhas() && j >= 0 && j < g.colunas()) {
            celulas.push_back(g.vertice(static_cast<int>(i), static_cast<int>(j)));
        }
    }
    return celulas;
}

void desenharMapa(const Labirinto& lab, const std::vector<std::vector<int>>& grade) {
    const Grafo& g = lab.grafo;
    if (static_cast<int>(grade.size()) != g.linhas() || static_cast<int>(grade[0].size()) != g.colunas()) {
        std::cout << "o moedas.txt precisa ter o mesmo L e o mesmo C do labirinto\n";
        return;
    }
    comArquivo([&lab, &grade](const std::string& caminho) {
        Marcas marcas;
        marcas.moedas = celulasComMoeda(lab.grafo, grade);
        marcas.itens = celulasComItem(lab.grafo, lerItens(caminho));
        imprimir(std::cout, desenhar(lab, marcas));
    });
}

void desenharComMoedasEItens(std::optional<Labirinto>& lab) {
    comArquivo([&lab](const std::string& caminho) { desenharMapa(*lab, lerMoedas(caminho)); });
}

void benchmark(std::optional<Labirinto>&) {
    comArquivo([](const std::string& caminho) {
        std::ofstream csv(caminho);
        if (!csv) {
            throw ErroArquivo(0, "não foi possível criar o arquivo");
        }
        gravarCsv(csv, rodarExperimentos());
        std::cout << "> tempos gravados em " << caminho << '\n';
    });
}

// Complexidade: O(L * C * lg(L * C)) de tempo e O(L * C) de espaço, pela ordenação das paredes.
Labirinto gerarLabirintoKruskal(int linhas, int colunas, unsigned semente) {
    Labirinto lab(linhas, colunas);
    lab.grafo = gerarKruskal<UnionFindOtimizado>(linhas, colunas, semente);
    return lab;
}

void gerarPorKruskal(std::optional<Labirinto>& lab) {
    long long L = 0;
    long long C = 0;
    unsigned semente = 0;
    if (lerParametros(L, C, semente)) {
        lab = gerarLabirintoKruskal(L, C, semente);
    }
}

void mostrarMedidas(const char* nome, const Medidas& m) {
    std::cout << "> " << nome << ": caminho médio E -> S de " << m.caminhoMedio << " passos, " << m.becosMedios
              << " becos sem saída em média\n";
}

void compararGeradores(std::optional<Labirinto>&) {
    long long L = 0;
    long long C = 0;
    int sementes = 0;
    if (!ler("L: ", L) || !ler("C: ", C) || !ler("sementes: ", sementes)) {
        return;
    }
    if (!dimensoesValidas(L, C) || sementes < 1) {
        std::cout << "L e C precisam ser maiores que zero, com até " << MAX_VERTICES
                  << " células, e as sementes, pelo menos 1\n";
        return;
    }
    mostrarMedidas("Kruskal", medir(gerarLabirintoKruskal, L, C, sementes));
    mostrarMedidas("DFS", medir(gerarDfsIterativa, L, C, sementes));
}

void recusar(const std::string& erro) {
    std::cout << "arquivo recusado: " << erro << '\n';
}

// Invariante do laço: os jogadores antes de i já estão na tela.
// Complexidade: Θ(n) de tempo, para n jogadores.
void mostrarJogadores(const std::vector<Jogador>& jogadores) {
    for (std::size_t i = 0; i < jogadores.size(); ++i) {
        std::cout << "> " << i + 1 << ". " << jogadores[i].nome << ' ' << jogadores[i].pontuacao << " (id "
                  << jogadores[i].id << ")\n";
    }
}

void inserirJogador(Ranking& r) {
    std::string nome;
    int pontuacao = 0;
    if (ler("nome: ", nome) && ler("pontuação: ", pontuacao)) {
        std::cout << "> " << nome << " entrou com o id " << r.inserir(nome, pontuacao) << '\n';
    }
}

void extrairMaximo(Ranking& r) {
    if (r.vazio()) {
        std::cout << "> o ranking está vazio\n";
        return;
    }
    const Jogador j = r.extrairMaximo();
    std::cout << "> saiu " << j.nome << ' ' << j.pontuacao << " (id " << j.id << ")\n";
}

void alterarPontuacao(Ranking& r) {
    int id = 0;
    int pontuacao = 0;
    if (!ler("id: ", id) || !ler("nova pontuação: ", pontuacao)) {
        return;
    }
    try {
        r.alterarPontuacao(id, pontuacao);
    } catch (const std::out_of_range&) {
        std::cout << "> não há jogador com o id " << id << " no ranking\n";
    }
}

void mostrarTop10(Ranking& r) {
    mostrarJogadores(r.top10());
}

void mostrarRankingCompleto(Ranking& r) {
    mostrarJogadores(r.rankingCompleto());
}

struct OpcaoDoRanking {
    const char* nome;
    void (*executar)(Ranking& r);
};

const OpcaoDoRanking OPCOES_DO_RANKING[] = {
    {"Inserir jogador", inserirJogador},
    {"Extrair o máximo", extrairMaximo},
    {"Alterar a pontuação de um jogador", alterarPontuacao},
    {"Top 10", mostrarTop10},
    {"Ranking completo pelo heapsort", mostrarRankingCompleto},
};

const int NUM_OPCOES_DO_RANKING = sizeof(OPCOES_DO_RANKING) / sizeof(OPCOES_DO_RANKING[0]);

// Invariante do laço: as opções 1 a i do ranking já estão na tela.
// Complexidade: Θ(m) de tempo, para m opções.
void mostrarMenuDoRanking() {
    std::cout << '\n';
    for (int i = 0; i < NUM_OPCOES_DO_RANKING; ++i) {
        std::cout << i + 1 << ". " << OPCOES_DO_RANKING[i].nome << '\n';
    }
    std::cout << "0. Voltar\n";
}

void executarNoRanking(int opcao, Ranking& r) {
    if (opcao < 1 || opcao > NUM_OPCOES_DO_RANKING) {
        std::cout << "opção inválida\n";
        return;
    }
    OPCOES_DO_RANKING[opcao - 1].executar(r);
}

// Invariante do laço: r guarda os jogadores do arquivo com as mudanças das opções já escolhidas.
// Complexidade: Θ(m) de tempo por volta, para m opções, mais o custo da opção escolhida.
void menuDoRanking(Ranking& r) {
    int opcao = 0;
    while (!std::cin.eof()) {
        mostrarMenuDoRanking();
        if (!ler("ranking> ", opcao)) {
            continue;
        }
        if (opcao == 0) {
            return;
        }
        executarNoRanking(opcao, r);
    }
}

void rankingDeJogadores(std::optional<Labirinto>&) {
    comArquivo([](const std::string& caminho) {
        Ranking r;
        std::string erro;
        if (!r.carregarArquivo(caminho, erro)) {
            recusar(erro);
            return;
        }
        menuDoRanking(r);
    });
}

void partidaSimulada(std::optional<Labirinto>& lab) {
    comArquivo([&lab](const std::string& caminho) {
        std::vector<Evento> eventos;
        std::string erro;
        if (!carregarEventos(caminho, eventos, erro)) {
            recusar(erro);
            return;
        }
        const ResumoPartida p = simularPartida(*lab, eventos, std::cout);
        if (!p.chegouNaSaida) {
            std::cout << "> não há caminho de E até S\n";
            return;
        }
        std::cout << "> chegou na saída em " << p.turnos << " turnos, com " << p.eventosAtivadosNoMapa
                  << " eventos no mapa: " << p.armadilhasAcionadas << " armadilhas, " << p.melhorasAcionadas
                  << " melhoras e " << p.dicasAcionadas << " dicas\n";
    });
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
    {"Rota de moedas (moedas.txt)", false, rotaDeMoedas},
    {"Troco mínimo na loja (loja.txt)", false, trocoMinimo},
    {"Par de itens mais próximos (itens.txt)", false, parDeItens},
    {"Benchmark, com os tempos num CSV", false, benchmark},
    {"Gerar labirinto por Kruskal", false, gerarPorKruskal},
    {"Comparar Kruskal e DFS", false, compararGeradores},
    {"Ordenar itens pelo mergesort (itens.txt)", false, ordenarItens},
    {"Desenhar com moedas e itens (moedas.txt e itens.txt)", true, desenharComMoedasEItens},
    {"Ranking de jogadores (jogadores.txt)", false, rankingDeJogadores},
    {"Partida simulada com os eventos (eventos.txt)", true, partidaSimulada},
};

const int NUM_OPCOES = sizeof(OPCOES) / sizeof(OPCOES[0]);

// Invariante do laço: as opções 1 a i já estão na tela.
// Complexidade: Θ(n) de tempo, para n opções.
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

// Invariante do laço: lab está vazio ou guarda o labirinto da última opção que o carregou, gerou ou mudou.
// Complexidade: Θ(n) de tempo por volta, para n opções, mais o custo da opção escolhida.
int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif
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
