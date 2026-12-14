#include "leitores.hpp"
#include "labirinto.hpp"

#include <charconv>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <limits>

namespace {

template <typename T>
bool converter(const std::string& texto, T& valor) {
    const char* fim = texto.data() + texto.size();
    const std::from_chars_result r = std::from_chars(texto.data(), fim, valor);
    return r.ec == std::errc() && r.ptr == fim && std::isfinite(static_cast<double>(valor));
}

class Arquivo {
public:
    explicit Arquivo(const std::string& caminho);

    template <typename T>
    std::vector<T> linha(const char* oQue);
    void recusar(const std::string& motivo) const { throw ErroArquivo(numero_, motivo); }
    void conferirFim();

private:
    template <typename T>
    T numero(const std::string& campo) const;

    std::ifstream arquivo_;
    int numero_ = 0;
};

Arquivo::Arquivo(const std::string& caminho) : arquivo_(caminho) {
    if (!arquivo_) {
        throw ErroArquivo(0, "não foi possível abrir o arquivo");
    }
}

template <typename T>
T Arquivo::numero(const std::string& campo) const {
    T valor{};
    if (!converter(campo, valor)) {
        recusar("número inválido: " + campo);
    }
    return valor;
}

// Invariante do laço: campos guarda, em ordem, os campos não vazios de texto[0..inicio), separados por espaços.
// Complexidade: Θ(k) de tempo, com k caracteres na linha.
std::vector<std::string> separar(std::string texto) {
    if (!texto.empty() && texto.back() == '\r') {
        texto.pop_back();
    }
    std::vector<std::string> campos;
    std::size_t inicio = 0;
    while (inicio < texto.size()) {
        const std::size_t fim = std::min(texto.find(' ', inicio), texto.size());
        if (fim > inicio) {
            campos.push_back(texto.substr(inicio, fim - inicio));
        }
        inicio = fim + 1;
    }
    return campos;
}

template <typename T>
std::vector<T> Arquivo::linha(const char* oQue) {
    std::string texto;
    if (!std::getline(arquivo_, texto)) {
        throw ErroArquivo(numero_ + 1, std::string("falta ") + oQue);
    }
    ++numero_;
    const std::vector<std::string> campos = separar(texto);
    std::vector<T> numeros;
    numeros.reserve(campos.size());
    for (const std::string& campo : campos) {
        numeros.push_back(numero<T>(campo));
    }
    return numeros;
}

void Arquivo::conferirFim() {
    std::string texto;
    if (std::getline(arquivo_, texto)) {
        throw ErroArquivo(numero_ + 1, "texto depois do fim do arquivo");
    }
}

bool temMenorQue(const std::vector<int>& valores, int minimo) {
    for (int v : valores) {
        if (v < minimo) {
            return true;
        }
    }
    return false;
}

bool temMaiorQue(const std::vector<int>& valores, int maximo) {
    for (int v : valores) {
        if (v > maximo) {
            return true;
        }
    }
    return false;
}

std::vector<int> linhaDaGrade(Arquivo& arquivo, int C, int maximo) {
    std::vector<int> linha = arquivo.linha<int>("uma linha da grade");
    if (static_cast<int>(linha.size()) != C) {
        arquivo.recusar("a linha tem " + std::to_string(linha.size()) + " valores, e o cabeçalho pede " + std::to_string(C));
    }
    if (temMenorQue(linha, 0)) {
        arquivo.recusar("o valor de uma moeda não pode ser negativo");
    }
    if (temMaiorQue(linha, maximo)) {
        arquivo.recusar("o valor de uma moeda não pode passar de " + std::to_string(maximo) + " nesta grade");
    }
    return linha;
}

Item linhaDoItem(Arquivo& arquivo) {
    const std::vector<double> xy = arquivo.linha<double>("a linha x y de um item");
    if (xy.size() != 2) {
        arquivo.recusar("a linha de um item precisa ser x y");
    }
    return {xy[0], xy[1]};
}

}

// Complexidade: Θ(L * C) de tempo e de espaço.
std::vector<std::vector<int>> lerMoedas(const std::string& caminho) {
    Arquivo arquivo(caminho);
    const std::vector<int> cabecalho = arquivo.linha<int>("o cabeçalho L C");
    if (cabecalho.size() != 2 || temMenorQue(cabecalho, 1)) {
        arquivo.recusar("o cabeçalho precisa ser L C, com L e C maiores que zero");
    }
    const long long celulasDaRota = static_cast<long long>(cabecalho[0]) + cabecalho[1] - 1;
    const int maximo = static_cast<int>(std::numeric_limits<int>::max() / celulasDaRota);
    std::vector<std::vector<int>> grade;
    while (static_cast<int>(grade.size()) < cabecalho[0]) {
        grade.push_back(linhaDaGrade(arquivo, cabecalho[1], maximo));
    }
    arquivo.conferirFim();
    return grade;
}

// Complexidade: Θ(m + k) de tempo e de espaço, com m moedas e k valores de troco.
Loja lerLoja(const std::string& caminho) {
    Arquivo arquivo(caminho);
    Loja loja;
    loja.moedas = arquivo.linha<int>("a linha com os valores das moedas");
    if (loja.moedas.empty() || temMenorQue(loja.moedas, 1)) {
        arquivo.recusar("as moedas precisam ser inteiros maiores que zero");
    }
    loja.valores = arquivo.linha<int>("a linha com os valores de troco");
    if (loja.valores.empty() || temMenorQue(loja.valores, 0) || temMaiorQue(loja.valores, LIMITE_TROCO)) {
        arquivo.recusar("os valores de troco precisam ser inteiros entre 0 e " + std::to_string(LIMITE_TROCO));
    }
    arquivo.conferirFim();
    return loja;
}

// Complexidade: Θ(n) de tempo e de espaço.
std::vector<Item> lerItens(const std::string& caminho) {
    Arquivo arquivo(caminho);
    const std::vector<int> cabecalho = arquivo.linha<int>("a linha com n");
    if (cabecalho.size() != 1 || cabecalho[0] < 0) {
        arquivo.recusar("a primeira linha precisa ser n, com n maior ou igual a zero");
    }
    std::vector<Item> itens;
    while (static_cast<int>(itens.size()) < cabecalho[0]) {
        itens.push_back(linhaDoItem(arquivo));
    }
    arquivo.conferirFim();
    return itens;
}
