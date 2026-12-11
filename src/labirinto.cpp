#include "labirinto.hpp"
#include "desenho.hpp"

#include <string_view>
#include <fstream>

namespace {

std::string montarMensagem(int linha, const std::string& motivo) {
    if (linha > 0) {
        return "linha " + std::to_string(linha) + ": " + motivo;
    }
    return motivo;
}

}

ErroArquivo::ErroArquivo(int linha, const std::string& motivo) : std::runtime_error(montarMensagem(linha, motivo)) {}

namespace {

class Linhas {
public:
    explicit Linhas(std::istream& arquivo) : arquivo_(arquivo) {}

    bool proxima();
    const std::string& texto() const { return texto_; }
    int numero() const { return numero_; }
    void conferirFim();

private:
    std::istream& arquivo_;
    std::string texto_;
    int numero_ = 0;
};

struct EntradaESaida {
    int entrada = -1;
    int saida = -1;

    void marcar(char ch, int v, int numLinha, int c);
};

enum Posicao : unsigned char { NA_BORDA, NO_CANTO, NA_CELULA, NA_PASSAGEM };

class LeitorDeSimbolos {
public:
    explicit LeitorDeSimbolos(Grafo& g) : g_(g) {}

    int altura() const { return 2 * g_.linhas() + 1; }
    int largura() const { return 2 * g_.colunas() + 1; }
    const EntradaESaida& marcas() const { return marcas_; }
    void ler(int r, int c, char ch, int numLinha);

private:
    void abrirPassagem(int r, int c);

    Grafo& g_;
    EntradaESaida marcas_;
};

std::string naColuna(int c) {
    return " na coluna " + std::to_string(c + 1);
}

void tirarFimDoWindows(std::string& texto) {
    if (!texto.empty() && texto.back() == '\r') {
        texto.pop_back();
    }
}

bool Linhas::proxima() {
    if (!std::getline(arquivo_, texto_)) {
        return false;
    }
    tirarFimDoWindows(texto_);
    ++numero_;
    return true;
}

void Linhas::conferirFim() {
    if (proxima()) {
        throw ErroArquivo(numero_, "texto depois do fim da grade");
    }
}

void guardar(int& destino, int v, int numLinha, int c, const char* motivo) {
    if (destino != -1) {
        throw ErroArquivo(numLinha, motivo + naColuna(c));
    }
    destino = v;
}

void EntradaESaida::marcar(char ch, int v, int numLinha, int c) {
    if (ch == simbolo::ENTRADA) {
        guardar(entrada, v, numLinha, c, "segunda entrada E");
    }
    if (ch == simbolo::SAIDA) {
        guardar(saida, v, numLinha, c, "segunda saída S");
    }
}

const Posicao POSICOES[2][2] = {{NO_CANTO, NA_PASSAGEM}, {NA_PASSAGEM, NA_CELULA}};

const char PAREDES[] = {simbolo::PAREDE, '\0'};
const char CELULAS[] = {simbolo::PASSAGEM, simbolo::ENTRADA, simbolo::SAIDA, '\0'};
const char PASSAGENS[] = {simbolo::PAREDE, simbolo::PASSAGEM, '\0'};
const char* const PERMITIDOS[] = {PAREDES, PASSAGENS, CELULAS, PASSAGENS};

bool simboloDaGrade(char c) {
    return c == simbolo::PAREDE || c == simbolo::PASSAGEM || c == simbolo::ENTRADA || c == simbolo::SAIDA;
}

Posicao posicaoNaGrade(int r, int c, int altura, int largura) {
    const bool borda = r == 0 || r == altura - 1 || c == 0 || c == largura - 1;
    if (borda) {
        return NA_BORDA;
    }
    return POSICOES[r % 2][c % 2];
}

bool aceita(Posicao p, char ch) {
    return std::string_view(PERMITIDOS[p]).find(ch) != std::string_view::npos;
}

std::string motivo(Posicao p, char ch) {
    if (!simboloDaGrade(ch)) {
        return std::string("caractere inválido '") + ch + "'";
    }
    if (p == NA_BORDA) {
        return "borda sem '#'";
    }
    if (p == NA_CELULA) {
        return "célula com '#'";
    }
    return std::string("marca '") + ch + "' fora de uma célula";
}

void LeitorDeSimbolos::ler(int r, int c, char ch, int numLinha) {
    const Posicao p = posicaoNaGrade(r, c, altura(), largura());
    if (!aceita(p, ch)) {
        throw ErroArquivo(numLinha, motivo(p, ch) + naColuna(c));
    }
    if (p == NA_CELULA) {
        marcas_.marcar(ch, g_.vertice(r / 2, c / 2), numLinha, c);
    }
    if (p == NA_PASSAGEM && ch == simbolo::PASSAGEM) {
        abrirPassagem(r, c);
    }
}

void LeitorDeSimbolos::abrirPassagem(int r, int c) {
    const int u = r % 2 == 0 ? g_.vertice(r / 2 - 1, c / 2) : g_.vertice(r / 2, c / 2 - 1);
    // Passagem como aresta:
    // SEDGEWICK, Robert; WAYNE, Kevin. Algorithms. 4. ed. Upper Saddle River: Addison-Wesley, 2011.
    g_.inserirAresta(u, g_.vertice(r / 2, c / 2));
}

void conferirDimensoes(long long L, long long C) {
    if (!dimensoesValidas(L, C)) {
        throw ErroArquivo(1, "L e C precisam ser maiores que zero, com até " + std::to_string(MAX_VERTICES) + " células");
    }
}

const std::string& lerLinhaDaGrade(Linhas& linhas, int r, int altura, int largura) {
    if (!linhas.proxima()) {
        throw ErroArquivo(linhas.numero() + 1, "a grade tem " + std::to_string(r) + " linhas, e o cabeçalho pede " +
                                                   std::to_string(altura));
    }
    const std::string& texto = linhas.texto();
    if (static_cast<int>(texto.size()) != largura) {
        throw ErroArquivo(linhas.numero(), "a linha tem " + std::to_string(texto.size()) +
                                               " caracteres, e o cabeçalho pede " + std::to_string(largura));
    }
    return texto;
}

bool soDigitos(const std::string& campo) {
    return !campo.empty() && campo.find_first_not_of("0123456789") == std::string::npos;
}

long long dimensao(const std::string& campo) {
    return campo.size() > 9 ? -1 : std::stoll(campo);
}

Labirinto lerCabecalho(Linhas& linhas) {
    if (!linhas.proxima()) {
        throw ErroArquivo(0, "o arquivo está vazio");
    }
    const std::string& texto = linhas.texto();
    const std::size_t espaco = texto.find(' ');
    if (espaco == std::string::npos || !soDigitos(texto.substr(0, espaco)) || !soDigitos(texto.substr(espaco + 1))) {
        throw ErroArquivo(1, "o cabeçalho precisa ser L C, dois inteiros separados por um espaço");
    }
    const long long L = dimensao(texto.substr(0, espaco));
    const long long C = dimensao(texto.substr(espaco + 1));
    conferirDimensoes(L, C);
    return Labirinto(L, C);
}

// Invariante do laço da grade: as linhas 0 a r-1 estão validadas,
// e as passagens dessas linhas já são arestas do grafo.
// Complexidade: O(L * C) de tempo.
void lerGrade(Linhas& linhas, LeitorDeSimbolos& simbolos) {
    const int altura = simbolos.altura();
    const int largura = simbolos.largura();
    for (int r = 0; r < altura; ++r) {
        const std::string& texto = lerLinhaDaGrade(linhas, r, altura, largura);
        for (int c = 0; c < largura; ++c) {
            simbolos.ler(r, c, texto[c], linhas.numero());
        }
    }
}

void completarCelulaUnica(EntradaESaida& marcas, int numVertices) {
    if (numVertices != 1) {
        return;
    }
    if (marcas.entrada == -1) {
        marcas.entrada = marcas.saida;
    }
    if (marcas.saida == -1) {
        marcas.saida = marcas.entrada;
    }
}

// Complexidade: O(L * C) de tempo.
Labirinto lerLabirinto(std::istream& arquivo) {
    Linhas linhas(arquivo);
    Labirinto lab = lerCabecalho(linhas);
    LeitorDeSimbolos simbolos(lab.grafo);
    lerGrade(linhas, simbolos);
    linhas.conferirFim();
    EntradaESaida marcas = simbolos.marcas();
    completarCelulaUnica(marcas, lab.grafo.numVertices());
    if (marcas.entrada == -1) {
        throw ErroArquivo(0, "falta a entrada E");
    }
    if (marcas.saida == -1) {
        throw ErroArquivo(0, "falta a saída S");
    }
    lab.entrada = marcas.entrada;
    lab.saida = marcas.saida;
    return lab;
}

}

// Entrada no canto superior esquerdo e saída no inferior direito:
// WEISS, Mark Allen. Data structures and algorithm analysis in C++. 4. ed. Boston: Pearson, 2014.
Labirinto::Labirinto(int linhas, int colunas)
    : grafo(linhas, colunas), entrada(0), saida(linhas * colunas - 1) {}

// Complexidade: O(L * C) de tempo e de espaço.
Labirinto carregarLabirinto(const std::string& caminho) {
    std::ifstream arquivo(caminho);
    if (!arquivo) {
        throw ErroArquivo(0, "não foi possível abrir o arquivo");
    }
    return lerLabirinto(arquivo);
}

// Complexidade: Θ(L * C) de tempo e de espaço.
void salvarLabirinto(const std::string& caminho, const Labirinto& lab) {
    std::ofstream arquivo(caminho);
    if (!arquivo) {
        throw ErroArquivo(0, "não foi possível criar o arquivo");
    }
    arquivo << lab.grafo.linhas() << ' ' << lab.grafo.colunas() << '\n';
    imprimir(arquivo, desenhar(lab));
}
