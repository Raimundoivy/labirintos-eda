#include "benchmark.hpp"
#include "moedas.hpp"
#include "par_mais_proximo.hpp"

#include <chrono>
#include <cmath>
#include <iomanip>
#include <random>

namespace {

using Grade = std::vector<std::vector<int>>;

constexpr int EXECUCOES = 5;

const int LADOS_INGENUA[] = {2, 3, 4, 6, 8, 11, 16};
const int LADOS_PD[] = {16, 32, 64, 128, 256, 512, 1024, 2048};
const int ITENS_FORCA_BRUTA[] = {500, 1000, 2000, 4000, 8000, 16000};
const int ITENS_DIVISAO[] = {500, 1000, 2000, 4000, 8000, 16000, 32000, 64000, 128000, 256000, 512000, 1024000};

Grade gradeAleatoria(int lado, unsigned semente) {
    std::mt19937 gerador(semente);
    std::uniform_int_distribution<int> moeda(0, 9);
    Grade grade(lado, std::vector<int>(lado));
    for (std::vector<int>& linha : grade) {
        for (int& valor : linha) {
            valor = moeda(gerador);
        }
    }
    return grade;
}

std::vector<Item> itensAleatorios(int n, unsigned semente) {
    std::mt19937 gerador(semente);
    std::uniform_real_distribution<double> coordenada(0.0, 1e6);
    std::vector<Item> itens(n);
    for (Item& item : itens) {
        item = {coordenada(gerador), coordenada(gerador)};
    }
    return itens;
}

int tamanho(const Grade& grade) {
    return grade.size() * grade[0].size();
}

int tamanho(const std::vector<Item>& itens) {
    return itens.size();
}

void rodarIngenua(const Grade& grade) {
    rotaMoedasIngenua(grade);
}

void rodarPD(const Grade& grade) {
    std::vector<Posicao> rota;
    rotaMoedasPD(grade, rota);
}

void rodarForcaBruta(const std::vector<Item>& itens) {
    parForcaBruta(itens);
}

void rodarDivisao(const std::vector<Item>& itens) {
    parMaisProximo(itens);
}

template <typename Instancia>
double cronometrar(const Instancia& instancia, void (*rodar)(const Instancia&)) {
    const auto inicio = std::chrono::steady_clock::now();
    rodar(instancia);
    const auto fim = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(fim - inicio).count();
}

struct Serie {
    const char* experimento;
    const char* algoritmo;
};

// Invariante do laço: tempos guarda o tempo de cada execução já feita, cada uma com a sua semente.
// Complexidade: Θ(EXECUCOES) chamadas de gerar e de rodar.
template <typename Instancia>
Medida medir(const Serie& serie, int t, Instancia (*gerar)(int, unsigned), void (*rodar)(const Instancia&)) {
    std::vector<double> tempos;
    tempos.reserve(EXECUCOES);
    int n = 0;
    for (unsigned semente = 0; semente < EXECUCOES; ++semente) {
        const Instancia instancia = gerar(t, semente);
        n = tamanho(instancia);
        tempos.push_back(cronometrar(instancia, rodar));
    }
    const Resumo r = resumir(tempos);
    return {serie.experimento, serie.algoritmo, n, r.media, r.desvio};
}

class Experimentos {
public:
    Experimentos(std::ostream& andamento, std::vector<Medida>& medidas) : andamento_(andamento), medidas_(medidas) {}

    template <typename Instancia, std::size_t K>
    void rodar(const Serie& serie, const int (&tamanhos)[K], Instancia (*gerar)(int, unsigned), void (*algoritmo)(const Instancia&));

private:
    std::ostream& andamento_;
    std::vector<Medida>& medidas_;
};

// Invariante do laço: medidas_ tem um ponto para cada tamanho já medido, na ordem de tamanhos.
template <typename Instancia, std::size_t K>
void Experimentos::rodar(const Serie& serie, const int (&tamanhos)[K], Instancia (*gerar)(int, unsigned), void (*algoritmo)(const Instancia&)) {
    for (int t : tamanhos) {
        const Medida m = medir(serie, t, gerar, algoritmo);
        andamento_ << "> " << m.experimento << ", " << m.algoritmo << ", n = " << m.n << ": " << m.mediaMs << " ms, desvio de "
                   << m.desvioMs << " ms\n";
        medidas_.push_back(m);
    }
}

}

Resumo resumir(const std::vector<double>& tempos) {
    const double k = tempos.size();
    double soma = 0.0;
    for (double t : tempos) {
        soma += t;
    }
    const double media = soma / k;
    double quadrados = 0.0;
    for (double t : tempos) {
        quadrados += (t - media) * (t - media);
    }
    return {media, std::sqrt(quadrados / (k - 1))};
}

std::vector<Medida> rodarExperimentos(std::ostream& andamento) {
    std::vector<Medida> medidas;
    Experimentos e(andamento, medidas);
    e.rodar({"E3", "moedas ingenua"}, LADOS_INGENUA, gradeAleatoria, rodarIngenua);
    e.rodar({"E3", "moedas PD"}, LADOS_PD, gradeAleatoria, rodarPD);
    e.rodar({"E4", "par forca bruta"}, ITENS_FORCA_BRUTA, itensAleatorios, rodarForcaBruta);
    e.rodar({"E4", "par divisao e conquista"}, ITENS_DIVISAO, itensAleatorios, rodarDivisao);
    return medidas;
}

void gravarCsv(std::ostream& saida, const std::vector<Medida>& medidas) {
    saida << "experimento,algoritmo,n,media_ms,desvio_ms\n" << std::fixed << std::setprecision(6);
    for (const Medida& m : medidas) {
        saida << m.experimento << ',' << m.algoritmo << ',' << m.n << ',' << m.mediaMs << ',' << m.desvioMs << '\n';
    }
}
