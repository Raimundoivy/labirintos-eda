#define main programa
#include "main.cpp"
#undef main

#include <cassert>

namespace {

std::istringstream entrada;
std::ostringstream saida;

void digitar(const std::string& texto) {
    std::cin.clear();
    entrada.str(texto);
}

struct Caso {
    const char* texto;
    bool aceita;
    int valor;
};

void testaNumeros() {
    const Caso casos[] = {
        {"3\n", true, 3}, {"  7  \n", true, 7}, {"abc\n", false, 0},
        {"\n", false, 0}, {"99999999999999999999\n", false, 0}, {"", false, 0},
    };
    for (const Caso& c : casos) {
        int n = 0;
        digitar(c.texto);
        const bool lido = ler("", n);
        assert(lido == c.aceita);
        assert(!lido || n == c.valor);
    }
}

void testaLinhaSeguinte() {
    int n = 0;
    digitar("abc\n5\n");
    const bool primeira = ler("", n);
    const bool segunda = ler("", n);
    assert(!primeira && segunda && n == 5);
}

void testaParametros() {
    long long L = 0;
    long long C = 0;
    unsigned semente = 0;
    digitar("3\n4\n42\n");
    const bool lidos = lerParametros(L, C, semente);
    assert(lidos && L == 3 && C == 4 && semente == 42);
    digitar("0\n4\n42\n");
    const bool recusado = !lerParametros(L, C, semente);
    assert(recusado);
}

void testaMenu() {
    digitar("abc\n99\n6\n4\n3\n4\n42\nr\n6\n0\n");
    saida.str("");
    programa();
    const std::string tela = saida.str();
    assert(tela.find("valor inválido") != std::string::npos);
    assert(tela.find("opção inválida") != std::string::npos);
    assert(tela.find("carregue ou gere um labirinto antes") != std::string::npos);
    assert(tela.find("Caminho mais curto E -> S:") != std::string::npos);
}

void testaArquivosDoRf6eDoRf7() {
    digitar("8\ndados/moedas.txt\n9\ndados/loja.txt\n9\ndados/limites/troco_impossivel.txt\n10\ndados/itens.txt\n8\nfalta.txt\n0\n");
    saida.str("");
    programa();
    const std::string tela = saida.str();
    assert(tela.find("> rota de moedas pela PD: 15\n> (0, 0) (1, 0) (1, 1) (2, 1) (2, 2)") != std::string::npos);
    assert(tela.find("> rota de moedas pela recursiva ingênua: 15") != std::string::npos);
    assert(tela.find("> troco de 6: PD 2 moedas, guloso 3 moedas") != std::string::npos);
    assert(tela.find("> troco de 5: PD impossível, guloso impossível") != std::string::npos);
    assert(tela.find("> item 2 (5, 4) e item 5 (5.5, 3)") != std::string::npos);
    assert(tela.find("arquivo recusado: não foi possível abrir o arquivo") != std::string::npos);
}

std::string desenhoDoKruskal(unsigned semente) {
    digitar("12\n6\n7\n" + std::to_string(semente) + "\n3\n0\n");
    saida.str("");
    programa();
    return saida.str();
}

void testaKruskalNoMenu() {
    const std::string primeira = desenhoDoKruskal(42);
    const std::string repetida = desenhoDoKruskal(42);
    const std::string outra = desenhoDoKruskal(43);
    assert(primeira == repetida);
    assert(primeira != outra);
}

void testaComparacao() {
    digitar("13\n10\n10\n5\n13\n10\n10\n0\n0\n");
    saida.str("");
    programa();
    const std::string tela = saida.str();
    assert(tela.find("> Kruskal: caminho médio E -> S de ") != std::string::npos);
    assert(tela.find("> DFS: caminho médio E -> S de ") != std::string::npos);
    const std::string recusa = "L e C precisam ser maiores que zero, com até " + std::to_string(MAX_VERTICES) +
                               " células, e as sementes, pelo menos 1";
    assert(tela.find(recusa) != std::string::npos);
}

void testaOrdenacaoNoMenu() {
    digitar("14\ndados/limites/itens_repetidos.txt\n0\n");
    saida.str("");
    programa();
    const std::string tela = saida.str();
    assert(tela.find("> itens em ordem crescente de x: item 1 (1, 1) item 3 (1, 1) item 2 (3, 2) item 4 (7, 5)") !=
           std::string::npos);
}

void testaMoedasEItensNoDesenho() {
    digitar("1\ndados/exemplo_3x3.txt\n15\ndados/moedas.txt\ndados/limites/itens_repetidos.txt\n12\n6\n7\n42\n15\ndados/moedas.txt\n0\n");
    saida.str("");
    programa();
    const std::string tela = saida.str();
    assert(tela.find("#######\n#E $  #\n##### #\n#$ *#$#\n# ### #\n#  $ S#\n#######\n") != std::string::npos);
    assert(tela.find("o moedas.txt precisa ter o mesmo L e o mesmo C do labirinto") != std::string::npos);
}

void testaRankingNoMenu() {
    digitar("16\ndados/jogadores.txt\n4\n3\n3\n400\n3\n9\n1\n2\n2\n5\n0\n16\ndados/malformados/jogadores_pontuacao.txt\n0\n");
    saida.str("");
    programa();
    const std::string tela = saida.str();
    assert(tela.find("> 1. Beto 320 (id 1)\n> 2. Ana 150 (id 0)\n> 3. Carla 150 (id 2)\n> 4. Diego 90 (id 3)\n") !=
           std::string::npos);
    assert(tela.find("> não há jogador com o id 9 no ranking") != std::string::npos);
    assert(tela.find("> saiu Diego 400 (id 3)") != std::string::npos);
    assert(tela.find("> saiu Beto 320 (id 1)") != std::string::npos);
    assert(tela.find("> 1. Ana 150 (id 0)\n> 2. Carla 150 (id 2)\n") != std::string::npos);
    assert(tela.find("arquivo recusado: Linha 3 malformada: esperado 'nome pontuacao'.") != std::string::npos);
}

void testaPartidaNoMenu() {
    digitar("17\n1\ndados/exemplo_3x3.txt\n17\ndados/eventos.txt\n17\ndados/malformados/eventos_campos.txt\n0\n");
    saida.str("");
    programa();
    const std::string tela = saida.str();
    assert(tela.find("carregue ou gere um labirinto antes") != std::string::npos);
    assert(tela.find("> chegou na saída em 4 turnos, com 3 eventos no mapa: 1 armadilhas, 1 melhoras e 0 dicas") !=
           std::string::npos);
    assert(tela.find("arquivo recusado: linha mal formatada no arquivo de eventos") != std::string::npos);
}

}

int main() {
    std::streambuf* teclado = std::cin.rdbuf(entrada.rdbuf());
    std::streambuf* tela = std::cout.rdbuf(saida.rdbuf());
    testaNumeros();
    testaLinhaSeguinte();
    testaParametros();
    testaMenu();
    testaArquivosDoRf6eDoRf7();
    testaKruskalNoMenu();
    testaComparacao();
    testaOrdenacaoNoMenu();
    testaMoedasEItensNoDesenho();
    testaRankingNoMenu();
    testaPartidaNoMenu();
    std::cin.rdbuf(teclado);
    std::cout.rdbuf(tela);
    std::cout << "teste_menu: ok\n";
    return 0;
}
