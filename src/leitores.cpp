#include "leitores.hpp"

#include <fstream>
#include <sstream>
#include <string>

using namespace std;

bool lerInteiroEstrito(istringstream& iss, int& out) {
    int valor = 0;
    if (static_cast<bool>(iss >> valor) == false) {
        return false;
    }
    string resto;
    if (static_cast<bool>(iss >> resto)) {
        return false;
    }
    out = valor;
    return true;
}

bool proximaLinhaValida(ifstream& arq, string& linha) {
    while (static_cast<bool>(getline(arq, linha))) {
        if (linha.empty() == false && linha.back() == '\r') {
            linha.pop_back();
        }
        bool temCaractereUtil = false;
        for (char ch : linha) {
            if (ch != ' ' && ch != '\t') {
                temCaractereUtil = true;
                break;
            }
        }
        if (temCaractereUtil) {
            return true;
        }
    }
    return false;
}




bool lerArquivoMoedas(const string& caminho, vector<vector<int>>& grade) {
    grade.clear();
    ifstream arq(caminho);
    if (arq.is_open() == false) {
        return false;
    }

    string linha;
    if (proximaLinhaValida(arq, linha) == false) {
        return false;
    }

    istringstream dimStream(linha);
    int linhas = 0;
    int colunas = 0;
    if (static_cast<bool>(dimStream >> linhas >> colunas) == false) {
        return false;
    }
    string extraDim;
    if (static_cast<bool>(dimStream >> extraDim)) {
        return false;
    }
    if (linhas <= 0 || colunas <= 0) {
        return false;
    }

    grade.assign(linhas, vector<int>(colunas, 0));

    // Tempo: O(linhas * colunas) | Espaco: O(linhas * colunas)
    for (int i = 0; i < linhas; ++i) {
        if (proximaLinhaValida(arq, linha) == false) {
            grade.clear();
            return false;
        }
        istringstream rowStream(linha);
        for (int j = 0; j < colunas; ++j) {
            int val = 0;
            if (static_cast<bool>(rowStream >> val) == false || val < 0) {
                grade.clear();
                return false;
            }
            grade[i][j] = val;
        }
        string extraCol;
        if (static_cast<bool>(rowStream >> extraCol)) {
            grade.clear();
            return false;
        }
    }

    if (proximaLinhaValida(arq, linha)) {
        grade.clear();
        return false;
    }

    return true;
}

// Invariante: cada denominacao lida e estritamente positiva e respeita a contagem N.
bool lerArquivoLoja(const string& caminho, vector<int>& moedas) {
    moedas.clear();
    ifstream arq(caminho);
    if (arq.is_open() == false) {
        return false;
    }

    string linha;
    if (proximaLinhaValida(arq, linha) == false) {
        return false;
    }
    istringstream nStream(linha);
    int n = 0;
    if (lerInteiroEstrito(nStream, n) == false || n <= 0) {
        return false;
    }

    if (proximaLinhaValida(arq, linha) == false) {
        return false;
    }
    istringstream valsStream(linha);
    moedas.reserve(n);

    // Tempo: O(n) | Espaco: O(n)
    for (int i = 0; i < n; ++i) {
        int m = 0;
        if (static_cast<bool>(valsStream >> m) == false || m <= 0) {
            moedas.clear();
            return false;
        }
        moedas.push_back(m);
    }

    string extra;
    if (static_cast<bool>(valsStream >> extra) || proximaLinhaValida(arq, linha)) {
        moedas.clear();
        return false;
    }

    return true;
}

// Invariante: cada item possui peso > 0 e valor > 0, respeitando exatamente M itens.
bool lerArquivoItens(const string& caminho, vector<ItemLoja>& itens) {
    itens.clear();
    ifstream arq(caminho);
    if (arq.is_open() == false) {
        return false;
    }

    string linha;
    if (proximaLinhaValida(arq, linha) == false) {
        return false;
    }
    istringstream mStream(linha);
    int m = 0;
    if (lerInteiroEstrito(mStream, m) == false || m <= 0) {
        return false;
    }

    itens.reserve(m);

    // Tempo: O(m) | Espaco: O(m)
    for (int i = 0; i < m; ++i) {
        if (proximaLinhaValida(arq, linha) == false) {
            itens.clear();
            return false;
        }
        istringstream itemStream(linha);
        int peso = 0;
        int valor = 0;
        if (static_cast<bool>(itemStream >> peso >> valor) == false || peso <= 0 || valor <= 0) {
            itens.clear();
            return false;
        }
        string extra;
        if (static_cast<bool>(itemStream >> extra)) {
            itens.clear();
            return false;
        }
        itens.push_back({peso, valor});
    }

    if (proximaLinhaValida(arq, linha)) {
        itens.clear();
        return false;
    }

    return true;
}