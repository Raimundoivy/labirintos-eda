#include "linhas.hpp"

#include "erro_arquivo.hpp"

#include <istream>

bool Linhas::proxima() {
    if (!std::getline(arquivo_, texto_)) {
        return false;
    }
    ++numero_;
    return true;
}

void Linhas::conferirFim() {
    while (proxima()) {
        if (!texto_.empty()) {
            throw ErroArquivo(numero_, "texto depois do fim da grade");
        }
    }
}
