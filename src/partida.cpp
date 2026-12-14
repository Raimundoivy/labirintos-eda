#include "partida.hpp"
#include "bfs.hpp"
#include "heap.hpp"
#include <fstream>
#include <sstream>
#include <utility>

// Invariante do laço: eventos guarda os i eventos das linhas 2 a i + 1, na ordem do arquivo.
// Complexidade: Θ(k) de tempo e de espaço, para k eventos.
bool carregarEventos(const std::string& caminho, std::vector<Evento>& eventos, std::string& erro) {
    eventos.clear();
    erro.clear();

    std::ifstream arq(caminho);
    if (!arq.is_open()) {
        erro = "nao foi possivel abrir o arquivo de eventos";
        return false;
    }

    std::string linha;
    if (!std::getline(arq, linha)) {
        erro = "arquivo de eventos vazio";
        return false;
    }

    int qtd = 0;
    std::string sobra;
    std::istringstream issQtd(linha);
    if (!(issQtd >> qtd) || (issQtd >> sobra) || qtd < 0) {
        erro = "cabecalho invalido no arquivo de eventos";
        return false;
    }

    for (int i = 0; i < qtd; ++i) {
        if (!std::getline(arq, linha)) {
            erro = "faltam linhas no arquivo de eventos";
            return false;
        }

        Evento ev;
        ev.ordem = i;
        std::istringstream iss(linha);
        if (!(iss >> ev.turno >> ev.tipo >> ev.linha >> ev.coluna) || (iss >> sobra)) {
            erro = "linha mal formatada no arquivo de eventos";
            return false;
        }
        if (ev.turno < 1) {
            erro = "turno invalido no arquivo de eventos";
            return false;
        }
        if (ev.tipo != "ARMADILHA" && ev.tipo != "MELHORA" && ev.tipo != "DICA") {
            erro = "tipo de evento desconhecido: " + ev.tipo;
            return false;
        }
        eventos.push_back(std::move(ev));
    }

    if (std::getline(arq, linha)) {
        erro = "texto extra apos o fim do arquivo de eventos";
        return false;
    }

    return true;
}

// Invariante do laço: caminho[idx] é a célula do jogador, e todo evento com turno até resumo.turnos
// já saiu da min-heap para mapaEventos.
// Complexidade: O(L * C + k lg k + (a + 1) * p) de tempo, para k eventos, a armadilhas acionadas
// e p células no caminho.
ResumoPartida simularPartida(const Labirinto& lab, const std::vector<Evento>& eventos, std::ostream& saida, int turnosMelhora, int passosDica) {
    ResumoPartida resumo;
    const Grafo& g = lab.grafo;

    const Bfs busca = bfs(lab);
    const std::vector<int> caminho = caminhoAte(busca, lab.saida);
    if (caminho.empty()) {
        return resumo;
    }

    // Constroi a Min-Heap em O(k) a partir do vetor de eventos
    Heap<Evento, CompEvento> fila(eventos);

    // Guarda os eventos ja liberados no mapa (invisiveis ate o jogador pisar)
    std::vector<std::string> mapaEventos(static_cast<size_t>(g.numVertices()));

    size_t idx = 0; // jogador comeca em caminho[0] == lab.entrada
    int turnosPassosDuplos = 0;

    while (caminho[idx] != lab.saida) {
        ++resumo.turnos;

        // 1. Drena da Min-Heap todos os eventos agendados ate o turno atual
        while (!fila.vazia() && fila.topo().turno <= resumo.turnos) {
            Evento ev = fila.extrairTopo();
            if (ev.linha >= 0 && ev.linha < g.linhas() &&
                ev.coluna >= 0 && ev.coluna < g.colunas()) {
                const int v = g.vertice(ev.linha, ev.coluna);
                mapaEventos[static_cast<size_t>(v)] = std::move(ev.tipo);
                ++resumo.eventosAtivadosNoMapa;
            }
        }

        // 2. Define quantos passos o jogador da neste turno
        int passosNoTurno = 1;
        if (turnosPassosDuplos > 0) {
            passosNoTurno = 2;
            --turnosPassosDuplos;
        }

        // 3. Move passo a passo e verifica se pisou em algum evento invisivel
        for (int p = 0; p < passosNoTurno && caminho[idx] != lab.saida; ++p) {
            ++idx;
            const int pos = caminho[idx];
            std::string& celulaEvento = mapaEventos[static_cast<size_t>(pos)];

            if (celulaEvento.empty()) {
                continue;
            }

            // Consome o evento ao pisar para evitar loop infinito com armadilhas
            const std::string tipo = std::move(celulaEvento);
            celulaEvento.clear();

            if (tipo == "ARMADILHA") {
                ++resumo.armadilhasAcionadas;
                saida << "[Turno " << resumo.turnos << "] Você caiu numa armadilha!\n";
                idx = 0; // volta para lab.entrada
                break;   // encerra o movimento restante deste turno
            } else if (tipo == "MELHORA") {
                ++resumo.melhorasAcionadas;
                turnosPassosDuplos += turnosMelhora;
                saida << "[Turno " << resumo.turnos << "] Você obteve passos duplos por "
                      << turnosMelhora << " turnos!\n";
            } else if (tipo == "DICA") {
                ++resumo.dicasAcionadas;
                saida << "[Turno " << resumo.turnos << "] Você obteve dicas do caminho!";
                for (int d = 1; d <= passosDica && idx + static_cast<size_t>(d) < caminho.size(); ++d) {
                    const int prox = caminho[idx + static_cast<size_t>(d)];
                    saida << " (" << g.linha(prox) << "," << g.coluna(prox) << ")";
                }
                saida << '\n';
            }
        }
    }

    resumo.chegouNaSaida = true;
    return resumo;
}