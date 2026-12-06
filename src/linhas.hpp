#pragma once

#include <iosfwd>
#include <string>

class Linhas {
public:
    explicit Linhas(std::istream& arquivo) : arquivo_(arquivo) {}

    bool proxima();
    const std::string& texto() const { return texto_; }
    int numero() const { return numero_; }
    void conferirFim();

private:
    std::istream& arquivo_;
    std::string texto_;
    int numero_ = 0;
};
