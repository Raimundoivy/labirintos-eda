#ifndef HEAP_HPP
#define HEAP_HPP

#include <vector>
#include <functional>
#include <stdexcept>

//Template usado para não definir somente int, mas int (e maior, para Comp) são valores padrão
template <typename T, typename Comp = std::greater<T>>

class Heap{
    private:
    std::vector<T> lista;
    Comp comp;

    void trocar(T &x, T &y){
        T temp = x;
        x = y;
        y = temp;
    }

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
            trocar(lista[pos], lista[melhor]);
            corrigeHeapDescendo(melhor, fim);
        }
    }

    void corrigeHeapSubindo(int pos) {
        if (pos > 0) {
            int pai = (pos - 1) / 2;
            if (comp(lista[pos], lista[pai])) {
                trocar(lista[pos], lista[pai]);
                corrigeHeapSubindo(pai);
            }
        }
    }

    public:
    Heap(const std::vector<T> &l) : lista(l) {
        constroiHeap();
    }

    Heap() = default;

    int tamanho() const {
        return static_cast<int>(lista.size());
    }

    void inserir(T x) {
        lista.push_back(x);
        corrigeHeapSubindo(tamanho() - 1);
    }

    void constroiHeap(){
        for (int i = tamanho() / 2 - 1; i >= 0; i--) {
            corrigeHeapDescendo(i, tamanho());
        }
    }

    T extrairTopo(){
        if (vazia()) {
            throw std::out_of_range("Heap vazia");
        }
        T elemento = lista[0];
        trocar(lista[0], lista[tamanho()-1]);
        lista.pop_back();
        if (!vazia()) corrigeHeapDescendo(0, tamanho());
        return elemento;
    }

    void heapSort(){
        constroiHeap();
        for (int i = tamanho() - 1; i > 0 ; i--){
            trocar(lista[0], lista[i]);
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

    const std::vector<T>& dados() const {
        return lista;
    }
};

#endif