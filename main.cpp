#include "fila.hpp"
#include "mergesort.hpp"
#include "pilha.hpp"
#include "testes.hpp"
#include <vector>
#include <string>

using namespace std;

// Teste se funciona

//verificação se o proximo numero e maior que o anterior
bool ordenado(const vector<int>& v) {
    for (size_t i = 0; i + 1 < v.size(); ++i) {
        if (v[i] > v[i + 1]) {
            return false;
        }
    }
    return true;
}

struct Item {
    int chave;
    string etiqueta;
};

int main() {
    Testes t;

    // Mergesort: verifica a ordem do vetor
    vector<int> v = {5, 2, 8, 1, 4};
    size_t tam_original = v.size();
    mergesort(v);
    t.verificar(ordenado(v) && v.size() == tam_original, "mergesort ordena mantendo o tamanho");

    //Mergesort:  em chaves iguais.
    vector<Item> itens = {{2, "A"}, {1, "B"}, {2, "C"}, {1, "D"}};
    mergesort(itens, [](const Item& a, const Item& b) {
        return a.chave < b.chave;
    });
    bool estavel = (itens[0].etiqueta == "B" && itens[1].etiqueta == "D" && itens[2].etiqueta == "A" && itens[3].etiqueta == "C");
    t.verificar(estavel, "mergesort mantem ordem em chaves iguais");

    // Pilha(LIFO)
    Pilha<int> p;
    p.push(10);
    p.push(20);
    t.verificar(p.top() == 20 && p.size() == 2, "pilha: ultimo entra no topo");
    p.pop();
    p.pop();
    t.verificar(p.empty(), "pilha: esvazia ao remover tudo");

    // Fila(FIFO)
   Fila<int> f;
    f.enqueue(10);
    f.enqueue(20);
    t.verificar(f.front() == 10 && f.size() == 2, "fila: primeiro fica na frente");
    f.dequeue();
    f.dequeue();
    t.verificar(f.empty(), "fila: esvazia ao remover tudo");

    // 10^6 operacoes na pilha
    const int limite = 1000000;
    Pilha<int> p_carga;
    for (int i = 0; i < limite; ++i) {
        p_carga.push(i);
    }
    bool ok_p_carga = (static_cast<int>(p_carga.size()) == limite && p_carga.top() == limite - 1);
    for (int i = 0; i < limite; ++i) {
        p_carga.pop();
    }
    t.verificar(ok_p_carga && p_carga.empty(), "pilha aguenta 10^6 operacoes");

    // 10^6 operacoes na fila
    Fila<int> f_carga;
    for (int i = 0; i < limite; ++i) {
        f_carga.enqueue(i);
    }
    bool ok_f_carga = (static_cast<int>(f_carga.size()) == limite && f_carga.front() == 0);
    for (int i = 0; i < limite; ++i) {
        f_carga.dequeue();
    }
    t.verificar(ok_f_carga && f_carga.empty(), "fila aguenta 10^6 operacoes");

    t.mostrar_resumo();
    return 0;
}