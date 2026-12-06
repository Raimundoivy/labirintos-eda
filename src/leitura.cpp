#include "leitura.hpp"

#include "cabecalho.hpp"
#include "erro_arquivo.hpp"
#include "leitura_da_grade.hpp"

// Complexidade: O(L * C) de tempo.
Labirinto lerLabirinto(std::istream& arquivo) {
    Linhas linhas(arquivo);
    Labirinto lab = lerCabecalho(linhas);
    LeitorDeSimbolos simbolos(lab.grafo);
    lerGrade(linhas, simbolos);
    linhas.conferirFim();
    const EntradaESaida& marcas = simbolos.marcas();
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
