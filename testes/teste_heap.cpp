#include "heap.hpp"
#include <cassert>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T, typename Comp>
bool ehHeapValida(const std::vector<T>& dados, Comp comp) {
    int n = static_cast<int>(dados.size());
    for (int i = 0; i < n; i++) {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        if (esq < n && comp(dados[esq], dados[i])) {
            return false;
        }
        if (dir < n && comp(dados[dir], dados[i])) {
            return false;
        }
    }
    return true;
}

void testarMaxHeap() {
    Heap<int> h;
    assert(h.vazia());
    assert(h.tamanho() == 0);

    std::vector<int> valores = {15, 3, 27, 8, 42, 1, 27, 19, 0, -5};
    for (int v : valores) {
        h.inserir(v);
        assert(ehHeapValida(h.dados(), std::greater<int>{}));
    }

    assert(!h.vazia());
    assert(h.tamanho() == static_cast<int>(valores.size()));
    assert(h.topo() == 42);

    std::vector<int> esperado = {42, 27, 27, 19, 15, 8, 3, 1, 0, -5};
    for (int exp : esperado) {
        assert(h.topo() == exp);
        int extraido = h.extrairTopo();
        assert(extraido == exp);
        assert(ehHeapValida(h.dados(), std::greater<int>{}));
    }

    assert(h.vazia());
    assert(h.tamanho() == 0);
}

void testarMinHeap() {
    Heap<int, std::less<int>> h;
    std::vector<int> valores = {15, 3, 27, 8, 42, 1, 27, -5};

    for (int v : valores) {
        h.inserir(v);
        assert(ehHeapValida(h.dados(), std::less<int>{}));
    }

    assert(h.topo() == -5);

    std::vector<int> esperado = {-5, 1, 3, 8, 15, 27, 27, 42};
    for (int exp : esperado) {
        int extraido = h.extrairTopo();
        assert(extraido == exp);
        assert(ehHeapValida(h.dados(), std::less<int>{}));
    }

    assert(h.vazia());
}

void testarConstroiHeap() {
    std::vector<int> base = {4, 10, 3, 5, 1, 9, 2, 8, 7, 6};

    Heap<int> maxH(base);
    assert(ehHeapValida(maxH.dados(), std::greater<int>{}));
    assert(maxH.topo() == 10);

    Heap<int, std::less<int>> minH(base);
    assert(ehHeapValida(minH.dados(), std::less<int>{}));
    assert(minH.topo() == 1);
}

void testarHeapSort() {
    // Max-heap gera ordem crescente
    std::vector<int> v1 = {9, 4, 7, 1, 3, 9, 2, -1, 5};
    Heap<int> h1(v1);
    h1.heapSort();
    std::vector<int> esperadoCrescente = {-1, 1, 2, 3, 4, 5, 7, 9, 9};
    assert(h1.dados() == esperadoCrescente);

    // Min-heap gera ordem decrescente
    Heap<int, std::less<int>> h2(v1);
    h2.heapSort();
    std::vector<int> esperadoDecrescente = {9, 9, 7, 5, 4, 3, 2, 1, -1};
    assert(h2.dados() == esperadoDecrescente);

    // Casos-limite: vazio e 1 elemento
    Heap<int> vazio;
    vazio.heapSort();
    assert(vazio.vazia());

    Heap<int> unico(std::vector<int>{77});
    unico.heapSort();
    assert(unico.tamanho() == 1 && unico.dados()[0] == 77);
}

void testarExcecoes() {
    Heap<int> h;

    bool lancouTopo = false;
    try {
        (void)h.topo();
    } catch (const std::out_of_range&) {
        lancouTopo = true;
    }
    assert(lancouTopo);

    bool lancouExtrair = false;
    try {
        (void)h.extrairTopo();
    } catch (const std::out_of_range&) {
        lancouExtrair = true;
    }
    assert(lancouExtrair);
}

struct EventoTeste {
    int turno;
    std::string nome;
};

struct ComparaEventoMin {
    bool operator()(const EventoTeste& a, const EventoTeste& b) const {
        return a.turno < b.turno;
    }
};

void testarStructCustomizada() {
    Heap<EventoTeste, ComparaEventoMin> eventos;
    eventos.inserir({12, "porta abre"});
    eventos.inserir({3, "moeda aparece"});
    eventos.inserir({7, "armadilha"});

    assert(eventos.extrairTopo().turno == 3);
    assert(eventos.extrairTopo().turno == 7);
    assert(eventos.extrairTopo().turno == 12);
    assert(eventos.vazia());
}

int main() {
    testarMaxHeap();
    testarMinHeap();
    testarConstroiHeap();
    testarHeapSort();
    testarExcecoes();
    testarStructCustomizada();

    std::cout << "heap_teste: ok\n";
    return 0;
}