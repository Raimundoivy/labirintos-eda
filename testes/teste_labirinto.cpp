#include "labirinto.hpp"

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {

const std::string EXEMPLO = "dados/exemplo_3x3.txt";

std::string lerTexto(const std::string& caminho) {
    std::ifstream arquivo(caminho);
    std::ostringstream texto;
    texto << arquivo.rdbuf();
    return texto.str();
}

void testaSalvaSemDiferenca(const std::string& original, const std::string& copia) {
    salvarLabirinto(copia, carregarLabirinto(original));
    assert(lerTexto(copia) == lerTexto(original));
}

void testaVariante(const std::string& nome, const std::string& texto) {
    const std::string caminho = "build/testes/" + nome;
    std::ofstream(caminho) << texto;
    const Labirinto lab = carregarLabirinto(caminho);
    const Labirinto exemplo = carregarLabirinto(EXEMPLO);
    assert(lab.grafo.numArestas() == exemplo.grafo.numArestas());
    assert(lab.entrada == exemplo.entrada && lab.saida == exemplo.saida);
}

std::string trocar(std::string texto, const std::string& de, const std::string& para) {
    for (std::size_t i = texto.find(de); i != std::string::npos; i = texto.find(de, i + para.size())) {
        texto.replace(i, de.size(), para);
    }
    return texto;
}

void testaFinsDeLinha() {
    const std::string texto = lerTexto(EXEMPLO);
    testaVariante("crlf_3x3.txt", trocar(texto, "\n", "\r\n"));
    testaVariante("espacos_3x3.txt", trocar(texto, "\n", "  \n"));
    testaVariante("bom_3x3.txt", "\xEF\xBB\xBF" + texto);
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
    assert(erroDe("dados/malformados/arroba.txt") == "linha 7: caractere inválido '@' na coluna 5");
    assert(erroDe("dados/malformados/borda_sem_parede.txt") == "linha 5: borda sem '#' na coluna 1");
}

}

int main() {
    testaSalvaSemDiferenca(EXEMPLO, "build/testes/copia_3x3.txt");
    testaSalvaSemDiferenca("dados/limites/1x1.txt", "build/testes/copia_1x1.txt");
    testaMalformados();
    testaFinsDeLinha();
    std::cout << "teste_labirinto: ok\n";
    return 0;
}
