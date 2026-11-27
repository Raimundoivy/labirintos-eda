#ifndef TESTES_HPP
#define TESTES_HPP

#include <iostream>
#include <string>

using namespace std;

class Testes {
private:
    int total = 0;
    int falhas = 0;

public:
    void verificar(bool correto, const string& nome) {
        ++total;
        if (correto) {
            cout << "OK:    " << nome << '\n';
        } else {
            ++falhas;
            cout << "FALHA: " << nome << '\n';
        }
    }

    void mostrar_resumo() const {
        cout << "\nPassaram " << (total - falhas) << " de " << total << " testes.\n";
    }
};

#endif