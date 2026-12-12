#include "../src/leitores.hpp"

#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {

void escreverTexto(const string& caminho, const string& conteudo) {
    ofstream out(caminho);
    out << conteudo;
}

} // namespace

int main() {
    const string dir = "testes/dados_temp_leitores/";

    // 1. Casos validos
    escreverTexto(dir + "moedas_ok.txt", "2 3\n1 2 3\n4 5 6\n");
    vector<vector<int>> grade;
    assert(lerArquivoMoedas(dir + "moedas_ok.txt", grade) == true);
    assert(grade.size() == 2 && grade[1][2] == 6);

    escreverTexto(dir + "loja_ok.txt", "4\n1 5 10 25\n");
    vector<int> moedas;
    assert(lerArquivoLoja(dir + "loja_ok.txt", moedas) == true);
    assert(moedas.size() == 4 && moedas[3] == 25);

    escreverTexto(dir + "itens_ok.txt", "2\n3 10\n5 20\n");
    vector<ItemLoja> itens;
    assert(lerArquivoItens(dir + "itens_ok.txt", itens) == true);
    assert(itens.size() == 2 && itens[1].peso == 5 && itens[1].valor == 20);

    // 2. Pelo menos 3 malformados para cada leitor
    escreverTexto(dir + "moedas_mal1.txt", "2 2\n1 2\n3\n");
    escreverTexto(dir + "moedas_mal2.txt", "2 2\n1 -2\n3 4\n");
    escreverTexto(dir + "moedas_mal3.txt", "0 2\n");
    assert(lerArquivoMoedas(dir + "moedas_mal1.txt", grade) == false);
    assert(lerArquivoMoedas(dir + "moedas_mal2.txt", grade) == false);
    assert(lerArquivoMoedas(dir + "moedas_mal3.txt", grade) == false);

    escreverTexto(dir + "loja_mal1.txt", "3\n1 5\n");
    escreverTexto(dir + "loja_mal2.txt", "3\n1 0 5\n");
    escreverTexto(dir + "loja_mal3.txt", "abc\n1 5 10\n");
    assert(lerArquivoLoja(dir + "loja_mal1.txt", moedas) == false);
    assert(lerArquivoLoja(dir + "loja_mal2.txt", moedas) == false);
    assert(lerArquivoLoja(dir + "loja_mal3.txt", moedas) == false);

    escreverTexto(dir + "itens_mal1.txt", "2\n3 10\n");
    escreverTexto(dir + "itens_mal2.txt", "2\n-1 10\n5 20\n");
    escreverTexto(dir + "itens_mal3.txt", "2\n3 dez\n5 20\n");
    assert(lerArquivoItens(dir + "itens_mal1.txt", itens) == false);
    assert(lerArquivoItens(dir + "itens_mal2.txt", itens) == false);
    assert(lerArquivoItens(dir + "itens_mal3.txt", itens) == false);

    cout << "Leitores validados: casos validos e 3 malformados por leitor recusados.\n";
    return 0;
}