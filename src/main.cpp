#include "desenho.hpp"
#include "erro_arquivo.hpp"
#include "labirinto.hpp"

#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "uso: ./labirinto ARQUIVO\n";
        return 1;
    }
    try {
        imprimir(std::cout, desenhar(carregarLabirinto(argv[1])));
    } catch (const ErroArquivo& e) {
        std::cerr << "arquivo recusado: " << argv[1] << ": " << e.what() << '\n';
        return 1;
    }
    return 0;
}
