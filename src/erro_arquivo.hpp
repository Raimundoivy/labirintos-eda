#pragma once

#include <stdexcept>
#include <string>

class ErroArquivo : public std::runtime_error {
public:
    ErroArquivo(int linha, const std::string& motivo);
};

std::string naColuna(int c);
