#ifndef HEAP_HPP
#define HEAP_HPP

#include <vector>
#include <functional>
#include <stdexcept>

//Template usado para não definir somente int, mas int (e maior, para Comp) são valores padrão
template <typename T, typename Comp = std::greater<T>>

class Heap{
    public:
    using Observador = std::function<void(const T&, int)>;

    private:
    std::vector<T> lista;
    Comp comp;
    Observador aoMover;

    void notificar(int pos) {
        if (aoMover) {
            aoMover(lista[pos], pos);
        }
    }

    void trocar(int i, int j) {
        T temp = std::move(lista[i]);
        lista[i] = std::move(lista[j]);
        lista[j] = std::move(temp);
        notificar(i);
        notificar(j);
    }

    // Invariante da recursão: os dois filhos de pos são raízes de heaps válidos em lista[0..fim-1].
    // Complexidade: O(lg n) de tempo, para n = fim.
    void corrigeHeapDescendo(int pos, int fim) {
        int melhor = pos;
        int esq = 2*pos + 1;
        int dir = 2*pos + 2;
        
        if (esq < fim && comp(lista[esq], lista[melhor])){
            melhor = esq;
        }
        if (dir < fim && comp(lista[dir], lista[melhor])){
            melhor = dir;
        }

        if (melhor != pos) {
            trocar(pos, melhor);
            corrigeHeapDescendo(melhor, fim);
        }
    }

    // Invariante da recursão: lista é um heap, exceto talvez entre pos e o pai de pos.
    // Complexidade: O(lg n) de tempo, para n elementos.
    void corrigeHeapSubindo(int pos) {
        if (pos > 0) {
            int pai = (pos - 1) / 2;
            if (comp(lista[pos], lista[pai])) {
                trocar(pos, pai);
                corrigeHeapSubindo(pai);
            }
        }
    }

    public:
    Heap(Observador obs = nullptr) : aoMover(std::move(obs)) {}

    Heap(const std::vector<T>& l, Observador obs = nullptr) : lista(l), aoMover(std::move(obs)) {
        constroiHeap();
    }
    
    int tamanho() const {
        return static_cast<int>(lista.size());
    }

    // Complexidade: O(lg n) de tempo, para n elementos.
    void inserir(T x) {
        lista.push_back(x);
        notificar(tamanho() - 1);
        corrigeHeapSubindo(tamanho() - 1);
    }

    // Invariante do laço: no início de cada volta, todo nó j > i é raiz de um heap.
    // Complexidade: Θ(n) de tempo, para n elementos.
    void constroiHeap(){
        for (int i = 0; i < tamanho(); ++i) {
            notificar(i);
        }
        for (int i = tamanho() / 2 - 1; i >= 0; i--) {
            corrigeHeapDescendo(i, tamanho());
        }
    }

    // Complexidade: O(lg n) de tempo, para n elementos.
    T extrairTopo(){
        if (vazia()) {
            throw std::out_of_range("Heap vazia");
        }
        T elemento = std::move(lista[0]);
        if (tamanho() > 1) {
            lista[0] = std::move(lista.back());
            lista.pop_back();
            notificar(0);
            corrigeHeapDescendo(0, tamanho());
        } else {
            lista.pop_back();
        }
        return elemento;
    }

    // Complexidade: O(lg n) de tempo, para n elementos.
    void atualizar(int pos, const T& novoValor) {
        if (pos < 0 || pos >= tamanho()) {
            throw std::out_of_range("Indice invalido na heap");
        }
        lista[pos] = novoValor;
        notificar(pos);
        corrigeHeapSubindo(pos);
        corrigeHeapDescendo(pos, tamanho());
    }

    // Invariante do laço: lista[0..i] é um heap com os elementos que ainda não saíram do topo,
    // e lista[i+1..n-1] guarda os que saíram, em ordem.
    // Complexidade: Θ(n lg n) de tempo, para n elementos.
    void heapSort(){
        constroiHeap();
        for (int i = tamanho() - 1; i > 0 ; i--){
            trocar(0, i);
            corrigeHeapDescendo(0, i);
        }
    }

    bool vazia() const {
        return lista.empty();
    }

    const T& topo() const {
        if (vazia()) {
            throw std::out_of_range("Heap vazia");
        }
        return lista[0];
    }

    const T& em(int pos) const {
        if (pos < 0 || pos >= tamanho()) {
            throw std::out_of_range("Indice invalido na heap");
        }
        return lista[pos];
    }

    const std::vector<T>& dados() const {
        return lista;
    }
};

#endif