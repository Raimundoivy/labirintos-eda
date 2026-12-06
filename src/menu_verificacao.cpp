#include "menu_verificacao.hpp"

#include "terminal.hpp"
#include "verificacao.hpp"

void verificarPerfeito(std::optional<Labirinto>& lab) {
    const Verificacao r = verificar(*lab);
    if (r.perfeito()) {
        std::cout << "> o labirinto é perfeito\n";
        return;
    }
    if (!r.ciclo.empty()) {
        std::cout << "> ciclo:";
        for (int v : r.ciclo) {
            mostrarCelula(lab->grafo, v);
        }
        std::cout << '\n';
    }
    if (r.inalcancavel != -1) {
        std::cout << "> célula inalcançável:";
        mostrarCelula(lab->grafo, r.inalcancavel);
        std::cout << '\n';
    }
}
