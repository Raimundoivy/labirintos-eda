#pragma once

#include <stdexcept>
#include <string>

// Classe de exceção com mensagem:
// GOODRICH, Michael T.; TAMASSIA, Roberto; MOUNT, David M. Data structures and algorithms in C++. 2. ed. Hoboken: John Wiley & Sons, 2011. p. 93.
class ErroArquivo : public std::runtime_error {
public:
    ErroArquivo(int linha, const std::string& motivo);
};
