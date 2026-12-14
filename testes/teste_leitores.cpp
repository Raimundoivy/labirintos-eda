#include "leitores.hpp"
#include "labirinto.hpp"

#include <cassert>
#include <iostream>

namespace {

template <typename Leitor>
std::string erroDe(Leitor ler, const std::string& caminho) {
    try {
        ler(caminho);
    } catch (const ErroArquivo& e) {
        return e.what();
    }
    return "";
}

void testaMoedas() {
    const std::vector<std::vector<int>> grade = lerMoedas("dados/moedas.txt");
    assert(grade.size() == 3 && grade[0].size() == 3);
    assert(grade[1][1] == 4 && grade[2][2] == 5);
    assert(erroDe(lerMoedas, "dados/malformados/moedas_cabecalho.txt") ==
           "linha 1: o cabeçalho precisa ser L C, com L e C maiores que zero");
    assert(erroDe(lerMoedas, "dados/malformados/moedas_linha_curta.txt") == "linha 3: a linha tem 2 valores, e o cabeçalho pede 3");
    assert(erroDe(lerMoedas, "dados/malformados/moedas_negativa.txt") == "linha 2: o valor de uma moeda não pode ser negativo");
    assert(erroDe(lerMoedas, "dados/malformados/moedas_faltam_linhas.txt") == "linha 4: falta uma linha da grade");
    assert(erroDe(lerMoedas, "dados/nao_existe.txt") == "não foi possível abrir o arquivo");
    assert(erroDe(lerMoedas, "dados/malformados/moedas_soma_estoura.txt") == "linha 2: o valor de uma moeda não pode passar de 1073741823 nesta grade");
    assert((lerMoedas("dados/limites/moedas_valor_maximo.txt")[0] == std::vector<int>{1073741823, 1073741823}));
}

void testaLoja() {
    const Loja loja = lerLoja("dados/loja.txt");
    assert((loja.moedas == std::vector<int>{1, 3, 4}));
    assert((loja.valores == std::vector<int>{6, 5}));
    assert(erroDe(lerLoja, "dados/malformados/loja_moeda_zero.txt") == "linha 1: as moedas precisam ser inteiros maiores que zero");
    assert(erroDe(lerLoja, "dados/malformados/loja_sem_valores.txt") == "linha 2: falta a linha com os valores de troco");
    assert(erroDe(lerLoja, "dados/malformados/loja_troco_enorme.txt") == "linha 2: os valores de troco precisam ser inteiros entre 0 e 1000000");
    assert((lerLoja("dados/limites/loja_troco_maximo.txt").valores == std::vector<int>{LIMITE_TROCO}));
}

void testaItens() {
    const std::vector<Item> itens = lerItens("dados/itens.txt");
    assert(itens.size() == 6);
    assert(itens[2].x == 2 && itens[2].y == 7.5);
    assert(erroDe(lerItens, "dados/malformados/itens_faltam_itens.txt") == "linha 4: falta a linha x y de um item");
    assert(erroDe(lerItens, "dados/malformados/itens_coordenada.txt") == "linha 3: número inválido: 1,5");
    assert(erroDe(lerItens, "dados/malformados/itens_linha_a_mais.txt") == "linha 4: texto depois do fim do arquivo");
}

}

int main() {
    testaMoedas();
    testaLoja();
    testaItens();
    std::cout << "teste_leitores: ok\n";
    return 0;
}
