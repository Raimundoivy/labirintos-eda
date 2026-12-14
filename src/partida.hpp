#ifndef PARTIDA_HPP
#define PARTIDA_HPP

#include "labirinto.hpp"
#include <ostream>
#include <string>
#include <vector>

struct Evento {
    int turno;
    std::string tipo;
    int linha;
    int coluna;
    int ordem = 0; // desempate deterministico para eventos no mesmo turno
};

struct CompEvento {
    bool operator()(const Evento& a, const Evento& b) const {
        if (a.turno != b.turno) {
            return a.turno < b.turno; // menor turno tem maior prioridade (Min-Heap)
        }
        return a.ordem < b.ordem;
    }
};

struct ResumoPartida {
    bool chegouNaSaida = false;
    int turnos = 0;
    int eventosAtivadosNoMapa = 0;
    int armadilhasAcionadas = 0;
    int melhorasAcionadas = 0;
    int dicasAcionadas = 0;
};

bool carregarEventos(const std::string& caminho, std::vector<Evento>& eventos, std::string& erro);

ResumoPartida simularPartida(const Labirinto& lab, const std::vector<Evento>& eventos, std::ostream& saida, int turnosMelhora = 3, int passosDica = 3);

#endif