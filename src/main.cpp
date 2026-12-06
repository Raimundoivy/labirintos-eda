#include "menu.hpp"
#include "terminal.hpp"

int main() {
    std::optional<Labirinto> lab;
    int opcao = 0;
    while (!std::cin.eof()) {
        mostrarMenu();
        if (!ler("> ", opcao)) {
            continue;
        }
        if (opcao == 0) {
            break;
        }
        executar(opcao, lab);
    }
    return 0;
}
