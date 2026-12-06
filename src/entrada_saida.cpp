#include "entrada_saida.hpp"

#include "erro_arquivo.hpp"
#include "labirinto.hpp"

namespace {

void guardar(int& destino, int v, int numLinha, int c, const char* motivo) {
    if (destino != -1) {
        throw ErroArquivo(numLinha, motivo + naColuna(c));
    }
    destino = v;
}

}

void EntradaESaida::marcar(char ch, int v, int numLinha, int c) {
    if (ch == simbolo::ENTRADA || ch == simbolo::ENTRADA_E_SAIDA) {
        guardar(entrada, v, numLinha, c, "segunda entrada E");
    }
    if (ch == simbolo::SAIDA || ch == simbolo::ENTRADA_E_SAIDA) {
        guardar(saida, v, numLinha, c, "segunda saída S");
    }
}
