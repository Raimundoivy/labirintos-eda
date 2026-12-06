#pragma once

#include "grafo.hpp"

#include <stdexcept>
#include <string>

class ErroArquivo : public std::runtime_error {
public:
    ErroArquivo(int linha, const std::string& motivo);
};

namespace simbolo {
constexpr char PAREDE = '#';
constexpr char PASSAGEM = ' ';
constexpr char ENTRADA = 'E';
constexpr char SAIDA = 'S';
constexpr char ENTRADA_E_SAIDA = '@';
constexpr char CAMINHO = '.';
constexpr char MOEDA = '$';
constexpr char ITEM = '*';
}

struct Labirinto {
    Grafo grafo;
    int entrada;
    int saida;

    Labirinto(int linhas, int colunas);
};

Labirinto carregarLabirinto(const std::string& caminho);
void salvarLabirinto(const std::string& caminho, const Labirinto& lab);
