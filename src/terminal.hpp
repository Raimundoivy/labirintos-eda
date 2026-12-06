#pragma once

#include "grafo.hpp"

#include <iostream>
#include <sstream>
#include <string>

template <typename T>
bool ler(const char* pergunta, T& valor) {
    std::cout << pergunta;
    std::string linha;
    if (!std::getline(std::cin, linha)) {
        return false;
    }
    std::istringstream campos(linha);
    if (campos >> valor && (campos >> std::ws).eof()) {
        return true;
    }
    std::cout << "valor inválido\n";
    return false;
}

bool confirmar(const char* pergunta);
bool lerParametros(long long& L, long long& C, unsigned& semente);
void mostrarCelula(const Grafo& g, int v);
