#include "menu_arquivo.hpp"

#include "desenho.hpp"
#include "erro_arquivo.hpp"
#include "terminal.hpp"

void carregar(std::optional<Labirinto>& lab) {
    std::string caminho;
    if (!ler("arquivo: ", caminho)) {
        return;
    }
    try {
        lab = carregarLabirinto(caminho);
    } catch (const ErroArquivo& e) {
        std::cout << "arquivo recusado: " << e.what() << '\n';
    }
}

void salvar(std::optional<Labirinto>& lab) {
    std::string caminho;
    if (!ler("arquivo: ", caminho)) {
        return;
    }
    try {
        salvarLabirinto(caminho, *lab);
    } catch (const ErroArquivo& e) {
        std::cout << "arquivo recusado: " << e.what() << '\n';
    }
}

void desenharNaTela(std::optional<Labirinto>& lab) {
    imprimir(std::cout, desenhar(*lab));
}
