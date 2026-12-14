#include "bfs.hpp"
#include "geracao_dfs.hpp"
#include "partida.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>

int main() {
    Labirinto lab = gerarDfsIterativa(5, 5, 42);
    Bfs busca = bfs(lab);
    std::vector<int> caminho = caminhoAte(busca, lab.saida);
    assert(caminho.size() >= 6);

    // Grava um arquivo temporario de eventos em cima da rota para testar tudo junto
    const std::string arq = "tmp_eventos_teste.txt";
    {
        std::ofstream out(arq);
        out << "3\n";
        out << "1 DICA "      << lab.grafo.linha(caminho[1]) << ' ' << lab.grafo.coluna(caminho[1]) << '\n';
        out << "1 MELHORA "   << lab.grafo.linha(caminho[2]) << ' ' << lab.grafo.coluna(caminho[2]) << '\n';
        out << "2 ARMADILHA " << lab.grafo.linha(caminho[4]) << ' ' << lab.grafo.coluna(caminho[4]) << '\n';
    }

    std::vector<Evento> eventos;
    std::string erro;
    assert(carregarEventos(arq, eventos, erro));
    std::remove(arq.c_str());

    // Passando std::cout, os avisos aparecem ao vivo no terminal
    ResumoPartida r = simularPartida(lab, eventos, std::cout);

    assert(r.chegouNaSaida);
    assert(r.dicasAcionadas == 1);
    assert(r.melhorasAcionadas == 1);
    assert(r.armadilhasAcionadas == 1);

    // std::cout << "\nResumo -> turnos: " << r.turnos
    //           << " | dicas: " << r.dicasAcionadas
    //           << " | melhoras: " << r.melhorasAcionadas
    //           << " | armadilhas: " << r.armadilhasAcionadas << '\n';
    std::cout << "teste_partida: ok\n";

    return 0;
}