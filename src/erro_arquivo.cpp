#include "erro_arquivo.hpp"

namespace {

std::string montarMensagem(int linha, const std::string& motivo) {
    if (linha > 0) {
        return "linha " + std::to_string(linha) + ": " + motivo;
    }
    return motivo;
}

}

ErroArquivo::ErroArquivo(int linha, const std::string& motivo) : std::runtime_error(montarMensagem(linha, motivo)) {}
