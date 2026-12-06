#include "menu_bfs.hpp"

#include "caminho.hpp"
#include "desenho.hpp"
#include "terminal.hpp"

void caminhoMaisCurto(std::optional<Labirinto>& lab) {
    Marcas marcas;
    marcas.caminho = caminhoAte(bfs(*lab), lab->saida);
    if (marcas.caminho.empty()) {
        std::cout << "> sem caminho\n";
        return;
    }
    std::cout << "> Caminho mais curto E -> S: " << marcas.caminho.size() - 1 << " passos\n";
    imprimir(std::cout, desenhar(*lab, marcas));
}

void saidaMaisDistante(std::optional<Labirinto>& lab) {
    const Bfs b = bfs(*lab);
    lab->saida = maisDistante(b);
    std::cout << "> S foi para";
    mostrarCelula(lab->grafo, lab->saida);
    std::cout << ", a " << b.dist[lab->saida] << " passos de E\n";
}
