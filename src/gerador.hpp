#ifndef GERADOR_HPP
#define GERADOR_HPP

#include <string>

namespace gerador {

bool gerarJogadores(const std::string& caminho, int qtd, unsigned semente);
bool gerarEventos(const std::string& caminho, int qtd, int linhas, int colunas, unsigned semente, int turnoMax = 100);
bool gerarMoedas(const std::string& caminho, int linhas, int colunas, unsigned semente, int valorMax = 9);
bool gerarItens(const std::string& caminho, int qtd, double limiteCoord, unsigned semente);
bool gerarLoja(const std::string& caminho, int qtdMoedas, int qtdValores, unsigned semente, int moedaMax = 50, int valorMax = 200);

} // namespace gerador

#endif