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
        {"3\n", true, 3},      {"  7  \n", true, 7}, {"abc\n", false, 0},
        {"1.5\n", false, 0},   {"3x\n", false, 0},   {"4 3\n", false, 0},
        {"\n", false, 0},      {"99999999999999999999\n", false, 0}, {"", false, 0},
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
    const char* recusados[] = {"0\n4\n42\n", "3\n4\n-1\n", "3\n4\n4294967296\n"};
    long long L = 0;
    long long C = 0;
    unsigned semente = 0;
    digitar("3\n4\n42\n");
    const bool lidos = lerParametros(L, C, semente);
    assert(lidos && L == 3 && C == 4 && semente == 42);
    for (const char* texto : recusados) {
        digitar(texto);
        const bool recusado = !lerParametros(L, C, semente);
        assert(recusado);
    }
}

void testaConfirmar() {
    const Caso casos[] = {{"s\n", true, 0}, {"sim\n", false, 0}, {"n\n", false, 0}};
    for (const Caso& c : casos) {
        digitar(c.texto);
        const bool confirmado = confirmar("");
        assert(confirmado == c.aceita);
    }
}

void testaMenu() {
    digitar("abc\n9\n6\n4\n3\n4\n42\nr\n6\n0\n");
    saida.str("");
    programa();
    const std::string tela = saida.str();
    assert(tela.find("valor inválido") != std::string::npos);
    assert(tela.find("opção inválida") != std::string::npos);
    assert(tela.find("carregue ou gere um labirinto antes") != std::string::npos);
    assert(tela.find("Caminho mais curto E -> S:") != std::string::npos);
}

}

int main() {
    std::streambuf* teclado = std::cin.rdbuf(entrada.rdbuf());
    std::streambuf* tela = std::cout.rdbuf(saida.rdbuf());
    testaNumeros();
    testaLinhaSeguinte();
    testaParametros();
    testaConfirmar();
    testaMenu();
    std::cin.rdbuf(teclado);
    std::cout.rdbuf(tela);
    std::cout << "teste_menu: ok\n";
    return 0;
}
