#include "erro_arquivo.hpp"
#include "labirinto.hpp"

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {

const std::string EXEMPLO = "dados/exemplo_3x3.txt";

std::string lerTexto(const std::string& caminho) {
    std::ifstream arquivo(caminho);
    std::ostringstream texto;
    texto << arquivo.rdbuf();
    return texto.str();
}

void testaSalvaSemDiferenca() {
    const std::string copia = "build/testes/copia_3x3.txt";
    salvarLabirinto(copia, carregarLabirinto(EXEMPLO));
    assert(lerTexto(copia) == lerTexto(EXEMPLO));
}

std::string erroDe(const std::string& caminho) {
    try {
        carregarLabirinto(caminho);
    } catch (const ErroArquivo& e) {
        return e.what();
    }
    return "";
}

// Casos especiais e limites:
// GOODRICH, Michael T.; TAMASSIA, Roberto; MOUNT, David M. Data structures and algorithms in C++. 2. ed. Hoboken: John Wiley & Sons, 2011. p. 58.
void testaMalformados() {
    assert(erroDe("dados/malformados/sem_entrada.txt") == "falta a entrada E");
    assert(erroDe("dados/malformados/entrada_repetida.txt") == "linha 5: segunda entrada E na coluna 2");
    assert(erroDe("dados/malformados/caractere_invalido.txt") == "linha 3: caractere inválido 'X' na coluna 3");
    assert(erroDe("dados/malformados/dimensoes_diferentes.txt") == "linha 2: a linha tem 7 caracteres, e o cabeçalho pede 9");
    assert(erroDe("dados/malformados/canto_sem_parede.txt") == "linha 4: canto entre células sem '#' na coluna 3");
}

}

int main() {
    testaSalvaSemDiferenca();
    testaMalformados();
    std::cout << "teste_labirinto: ok\n";
    return 0;
}
