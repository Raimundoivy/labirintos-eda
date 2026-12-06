#pragma once

#include "grafo.hpp"

#include <iostream>
#include <limits>

template <typename T>
bool ler(const char* pergunta, T& valor) {
    std::cout << pergunta;
    if (std::cin >> valor) {
        return true;
    }
    if (!std::cin.eof()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "valor inválido\n";
    }
    return false;
}

bool confirmar(const char* pergunta);
bool lerParametros(long long& L, long long& C, unsigned& semente);
void mostrarCelula(const Grafo& g, int v);
